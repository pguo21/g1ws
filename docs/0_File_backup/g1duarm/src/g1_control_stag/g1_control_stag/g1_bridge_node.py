import rclpy
from rclpy.node import Node
from rclpy.executors import MultiThreadedExecutor
from unitree_hg.msg import LowCmd as RosLowCmd
from unitree_hg.msg import LowState as RosLowState
from unitree_sdk2py.core.channel import ChannelPublisher, ChannelSubscriber, ChannelFactoryInitialize
from unitree_sdk2py.idl.default import unitree_hg_msg_dds__LowCmd_
from unitree_sdk2py.idl.unitree_hg.msg.dds_ import LowCmd_, LowState_
from unitree_sdk2py.utils.crc import CRC
from unitree_sdk2py.g1.loco.g1_loco_client import LocoClient
import sys
import time
import threading

class Ros2ToDDS(Node):
    def __init__(self):
        super().__init__('ros2_to_dds_bridge')
        
        # Declare parameter for network interface
        self.declare_parameter('network_interface', 'eth0')
        self.network_interface = self.get_parameter('network_interface').value
        
        # Initialize SDK (Global initialization)
        # Note: In a real scenario, ensure this is called only once per process
        try:
            ChannelFactoryInitialize(0, self.network_interface)
        except Exception as e:
            self.get_logger().warn(f"ChannelFactoryInitialize might have been called already: {e}")

        # --- DDS Initialization ---
        # 1. Publisher: Send commands to arms (rt/arm_sdk)
        self.dds_pub = ChannelPublisher("rt/arm_sdk", LowCmd_)
        self.dds_pub.Init()
        
        # 2. Subscriber: Get robot state (rt/lowstate)
        self.dds_sub = ChannelSubscriber("rt/lowstate", LowState_)
        self.dds_sub.Init()
        
        self.crc = CRC()

        # --- ROS 2 Initialization ---
        # 1. Subscribe: Listen to dedicated command topic from g1_controlros
        self.ros_sub = self.create_subscription(
            RosLowCmd,
            '/arm_cmd_raw',  # Listening to remapped topic
            self.ros_cmd_callback,
            10
        )
        
        # 2. Publish: Forward robot state back to ROS
        self.ros_pub = self.create_publisher(
            RosLowState,
            '/lowstate',     # Standard state topic
            10
        )
        
        # Timer for DDS -> ROS state forwarding (100Hz)
        self.create_timer(0.01, self.dds_state_callback)
        
        self.get_logger().info(f"Bridge Running on {self.network_interface}: ROS /arm_cmd_raw -> DDS rt/arm_sdk | DDS rt/lowstate -> ROS /lowstate")

        # --- High Level Stabilizer ---
        self.stabilize_thread = threading.Thread(target=self.stabilize_body)
        self.stabilize_thread.daemon = True
        self.stabilize_thread.start()

    def stabilize_body(self):
        """
        Use high-level interface to stabilize the body.
        """
        self.get_logger().info("Initializing Sport Client for Body Stabilization...")
        sport_client = LocoClient()
        sport_client.SetTimeout(10.0)
        sport_client.Init()
        
        self.get_logger().info("Setting robot to Damp mode first...")
        sport_client.Damp()
        time.sleep(1.0)
        
        self.get_logger().info("Setting robot to Balance Stand mode...")
        # BalanceStand is the typical mode for standing while allowing arm control
        sport_client.BalanceStand() 
        self.get_logger().info("Robot body stabilized in BalanceStand mode.")

    def ros_cmd_callback(self, msg):
        """ROS -> DDS: Forward control commands"""
        dds_msg = unitree_hg_msg_dds__LowCmd_()
        dds_msg.mode_pr = msg.mode_pr
        dds_msg.mode_machine = msg.mode_machine
        
        # Copy motor commands
        # Safety: Ensure leg motors are zeroed out to prevent conflicts
        # G1 Arm Joints usually start from index 15 (Left Shoulder Pitch)
        # Indices 0-14 are legs and waist
        
        for i in range(len(msg.motor_cmd)):
            if i >= len(dds_msg.motor_cmd): break
            
            m_ros = msg.motor_cmd[i]
            m_dds = dds_msg.motor_cmd[i]
            
            # Only forward commands for arm joints (Index >= 15)
            # This is a safety measure.
            if i >= 15: 
                m_dds.mode = m_ros.mode
                m_dds.q = m_ros.q
                m_dds.dq = m_ros.dq
                m_dds.tau = m_ros.tau
                m_dds.kp = m_ros.kp
                m_dds.kd = m_ros.kd
                m_dds.reserve = m_ros.reserve
            else:
                # For legs/waist, send 0/Damp or just ignore (mode 0 usually means passive/damp depending on firmware)
                # Setting kp/kd/tau to 0 ensures no torque is applied by this lowcmd
                m_dds.mode = 0
                m_dds.q = 0.0
                m_dds.dq = 0.0
                m_dds.tau = 0.0
                m_dds.kp = 0.0
                m_dds.kd = 0.0
            
        dds_msg.crc = self.crc.Crc(dds_msg)
        self.dds_pub.Write(dds_msg)

    def dds_state_callback(self):
        """DDS -> ROS: Forward robot state"""
        dds_data = self.dds_sub.Read()
        if dds_data is None:
            return
            
        ros_msg = RosLowState()
        ros_msg.mode_pr = dds_data.mode_pr
        ros_msg.mode_machine = dds_data.mode_machine
        
        # Map motor states
        # Assuming the list size matches. 
        # In a robust implementation, check lengths.
        for i in range(len(dds_data.motor_state)):
            if i >= len(ros_msg.motor_state): break
            
            m_dds = dds_data.motor_state[i]
            m_ros = ros_msg.motor_state[i]
            
            m_ros.mode = m_dds.mode
            m_ros.q = m_dds.q
            m_ros.dq = m_dds.dq
            m_ros.ddq = m_dds.ddq
            m_ros.tau_est = m_dds.tau_est
            m_ros.q_raw = m_dds.q_raw
            m_ros.dq_raw = m_dds.dq_raw
            m_ros.ddq_raw = m_dds.ddq_raw
            m_ros.temperature = int(m_dds.temperature)
            m_ros.lost = int(m_dds.lost)
            m_ros.reserve = list(m_dds.reserve)

        # Map IMU state
        ros_msg.imu_state.quaternion = list(dds_data.imu_state.quaternion)
        ros_msg.imu_state.gyroscope = list(dds_data.imu_state.gyroscope)
        ros_msg.imu_state.accelerometer = list(dds_data.imu_state.accelerometer)
        ros_msg.imu_state.rpy = list(dds_data.imu_state.rpy)
        ros_msg.imu_state.temperature = int(dds_data.imu_state.temperature)

        self.ros_pub.publish(ros_msg)

def main(args=None):
    rclpy.init(args=args)
    node = Ros2ToDDS()
    
    try:
        rclpy.spin(node)
    except KeyboardInterrupt:
        pass
    finally:
        node.destroy_node()
        rclpy.shutdown()

if __name__ == '__main__':
    main()
