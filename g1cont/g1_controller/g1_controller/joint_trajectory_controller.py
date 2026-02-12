#!/usr/bin/env python3
"""
G1 Joint Trajectory Controller
接收MoveIt2发布的joint trajectory并通过Unitree SDK控制G1机器人
"""

import rclpy
from rclpy.node import Node
from rclpy.action import ActionServer, CancelResponse, GoalResponse
from control_msgs.action import FollowJointTrajectory
from trajectory_msgs.msg import JointTrajectory, JointTrajectoryPoint
from sensor_msgs.msg import JointState

import time
import numpy as np
import threading
from unitree_sdk2py.core.channel import ChannelFactoryInitialize, ChannelPublisher, ChannelSubscriber
from unitree_sdk2py.idl.unitree_hg.msg.dds_ import LowCmd_ as hg_LowCmd, LowState_ as hg_LowState
from unitree_sdk2py.idl.default import unitree_hg_msg_dds__LowCmd_
from unitree_sdk2py.utils.crc import CRC
from unitree_sdk2py.comm.motion_switcher.motion_switcher_client import MotionSwitcherClient


# --- Constants ---
kTopicLowCommand = "rt/lowcmd"
kTopicLowState = "rt/lowstate"
G1_NUM_MOTOR = 29

# G1 Upper Body Joint Mapping (15-28 for arms + waist)
JOINT_NAME_TO_ID = {
    'waist_yaw_joint': 9,
    'waist_roll_joint': 10, 
    'waist_pitch_joint': 11,
    'left_shoulder_pitch_joint': 15,
    'left_shoulder_roll_joint': 16,
    'left_shoulder_yaw_joint': 17,
    'left_elbow_joint': 18,
    'left_wrist_roll_joint': 19,
    'left_wrist_pitch_joint': 20,
    'left_wrist_yaw_joint': 21,
    'right_shoulder_pitch_joint': 22,
    'right_shoulder_roll_joint': 23,
    'right_shoulder_yaw_joint': 24,
    'right_elbow_joint': 25,
    'right_wrist_roll_joint': 26,
    'right_wrist_pitch_joint': 27,
    'right_wrist_yaw_joint': 28,
}

# PD Gains
Kp = [80]*15 + [60, 40, 40, 40, 40, 40, 40, 60, 40, 40, 40, 40, 40, 40]
Kd = [3]*15 + [1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1]


class DataBuffer:
    """Thread-safe data buffer"""
    def __init__(self):
        self.data = None
        self.lock = threading.Lock()

    def get(self):
        with self.lock:
            return self.data

    def set(self, data):
        with self.lock:
            self.data = data


class G1JointTrajectoryController(Node):
    def __init__(self):
        super().__init__('g1_joint_trajectory_controller')
        
        self.get_logger().info('Initializing G1 Joint Trajectory Controller...')
        
        # Thread-safe state buffer
        self.lowstate_buffer = DataBuffer()
        self.running = True
        
        # Target positions for all motors
        self.target_positions = np.zeros(G1_NUM_MOTOR)
        self.target_lock = threading.Lock()
        
        # Initialize DDS Communication
        self.get_logger().info('Initializing DDS communication...')
        self.lowcmd_publisher = ChannelPublisher(kTopicLowCommand, hg_LowCmd)
        self.lowcmd_publisher.Init()
        self.lowstate_subscriber = ChannelSubscriber(kTopicLowState, hg_LowState)
        self.lowstate_subscriber.Init()
        
        # Start state subscriber thread
        self.subscribe_thread = threading.Thread(target=self._subscribe_motor_state)
        self.subscribe_thread.daemon = True
        self.subscribe_thread.start()
        
        # Wait for initial state
        self.get_logger().info('Waiting for robot state...')
        while self.lowstate_buffer.get() is None and rclpy.ok():
            time.sleep(0.1)
        
        # Initialize target positions from current state
        initial_state = self.lowstate_buffer.get()
        if initial_state:
            self.target_positions = np.array([m.q for m in initial_state.motor_state])
            self.get_logger().info('Robot state received. Initial positions set.')
        
        # CRC calculator
        self.crc_calculator = CRC()
        
        # Take over robot control
        self.get_logger().info('Requesting low-level control...')
        self.msc = MotionSwitcherClient()
        self.msc.Init()
        status, result = self.msc.CheckMode()
        while result['name']:
            self.msc.ReleaseMode()
            status, result = self.msc.CheckMode()
            time.sleep(1)
        self.get_logger().info('Successfully acquired low-level control!')
        
        # Create Action Server for FollowJointTrajectory
        self._action_server = ActionServer(
            self,
            FollowJointTrajectory,
            'g1_upper_body_controller/follow_joint_trajectory',
            execute_callback=self.execute_callback,
            goal_callback=self.goal_callback,
            cancel_callback=self.cancel_callback
        )
        
        # Publisher for joint states
        self.joint_state_pub = self.create_publisher(JointState, 'joint_states', 10)
        
        # Start control loop
        self.control_thread = threading.Thread(target=self._control_loop)
        self.control_thread.daemon = True
        self.control_thread.start()
        
        # Joint state publishing timer
        self.create_timer(0.01, self._publish_joint_states)  # 100Hz
        
        self.get_logger().info('G1 Joint Trajectory Controller ready!')

    def _subscribe_motor_state(self):
        """Continuously reads motor states"""
        while self.running and rclpy.ok():
            msg = self.lowstate_subscriber.Read()
            if msg is not None:
                self.lowstate_buffer.set(msg)
            time.sleep(0.002)  # ~500Hz

    def _publish_joint_states(self):
        """Publish current joint states"""
        state = self.lowstate_buffer.get()
        if state is None:
            return
        
        joint_state = JointState()
        joint_state.header.stamp = self.get_clock().now().to_msg()
        
        # Publish upper body joints
        for joint_name, motor_id in JOINT_NAME_TO_ID.items():
            joint_state.name.append(joint_name)
            joint_state.position.append(state.motor_state[motor_id].q)
            joint_state.velocity.append(state.motor_state[motor_id].dq)
            joint_state.effort.append(state.motor_state[motor_id].tau_est)
        
        self.joint_state_pub.publish(joint_state)

    def _control_loop(self):
        """Main control loop sending commands at high frequency"""
        rate = 200  # Hz
        period = 1.0 / rate
        
        while self.running and rclpy.ok():
            start_time = time.time()
            
            state = self.lowstate_buffer.get()
            if state is None:
                time.sleep(period)
                continue
            
            # Get current and target positions
            current_q = np.array([m.q for m in state.motor_state])
            
            with self.target_lock:
                target_q = self.target_positions.copy()
            
            # Construct command
            sdk_cmd = unitree_hg_msg_dds__LowCmd_()
            sdk_cmd.mode_machine = state.mode_machine
            
            for i in range(G1_NUM_MOTOR):
                sdk_cmd.motor_cmd[i].mode = 1  # Servo mode
                sdk_cmd.motor_cmd[i].q = float(target_q[i])
                sdk_cmd.motor_cmd[i].dq = 0.0
                sdk_cmd.motor_cmd[i].kp = float(Kp[i])
                sdk_cmd.motor_cmd[i].kd = float(Kd[i])
                sdk_cmd.motor_cmd[i].tau = 0.0
            
            sdk_cmd.crc = self.crc_calculator.Crc(sdk_cmd)
            self.lowcmd_publisher.Write(sdk_cmd)
            
            # Maintain frequency
            elapsed = time.time() - start_time
            sleep_time = period - elapsed
            if sleep_time > 0:
                time.sleep(sleep_time)

    def goal_callback(self, goal_request):
        """Accept or reject a new goal"""
        self.get_logger().info('Received new trajectory goal')
        return GoalResponse.ACCEPT

    def cancel_callback(self, goal_handle):
        """Accept or reject a cancel request"""
        self.get_logger().info('Received cancel request')
        return CancelResponse.ACCEPT

    def execute_callback(self, goal_handle):
        """Execute the trajectory"""
        self.get_logger().info('Executing trajectory...')
        
        trajectory = goal_handle.request.trajectory
        feedback_msg = FollowJointTrajectory.Feedback()
        result = FollowJointTrajectory.Result()
        
        # Map joint names to motor IDs
        joint_indices = []
        motor_ids = []
        for joint_name in trajectory.joint_names:
            if joint_name in JOINT_NAME_TO_ID:
                motor_ids.append(JOINT_NAME_TO_ID[joint_name])
                joint_indices.append(len(motor_ids) - 1)
            else:
                self.get_logger().warn(f'Unknown joint: {joint_name}')
        
        if not motor_ids:
            self.get_logger().error('No valid joints in trajectory')
            goal_handle.abort()
            result.error_code = FollowJointTrajectory.Result.INVALID_JOINTS
            return result
        
        # Execute trajectory points
        start_time = self.get_clock().now()
        
        for i, point in enumerate(trajectory.points):
            if goal_handle.is_cancel_requested:
                goal_handle.canceled()
                self.get_logger().info('Goal canceled')
                result.error_code = FollowJointTrajectory.Result.SUCCESSFUL
                return result
            
            # Update target positions
            with self.target_lock:
                for idx, motor_id in enumerate(motor_ids):
                    if idx < len(point.positions):
                        self.target_positions[motor_id] = point.positions[idx]
            
            # Wait until time for this point
            target_time = start_time + rclpy.duration.Duration(seconds=point.time_from_start.sec,
                                                                nanoseconds=point.time_from_start.nanosec)
            while self.get_clock().now() < target_time and rclpy.ok():
                time.sleep(0.001)
            
            # Publish feedback
            state = self.lowstate_buffer.get()
            if state:
                feedback_msg.actual.positions = [state.motor_state[mid].q for mid in motor_ids]
                feedback_msg.desired.positions = list(point.positions)
                feedback_msg.error.positions = [
                    point.positions[idx] - state.motor_state[mid].q 
                    for idx, mid in enumerate(motor_ids)
                ]
                goal_handle.publish_feedback(feedback_msg)
        
        goal_handle.succeed()
        result.error_code = FollowJointTrajectory.Result.SUCCESSFUL
        self.get_logger().info('Trajectory execution completed successfully')
        return result

    def shutdown(self):
        """Clean shutdown"""
        self.get_logger().info('Shutting down...')
        self.running = False
        time.sleep(0.2)
        self.msc.ReleaseMode()
        self.get_logger().info('Control released')


def main(args=None):
    # Initialize DDS network
    network_interface = "eno1"  # Change if needed
    ChannelFactoryInitialize(0, network_interface)
    
    rclpy.init(args=args)
    controller = G1JointTrajectoryController()
    
    try:
        rclpy.spin(controller)
    except KeyboardInterrupt:
        pass
    finally:
        controller.shutdown()
        controller.destroy_node()
        rclpy.shutdown()


if __name__ == '__main__':
    main()
