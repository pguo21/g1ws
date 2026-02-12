# simple_control_arm.py (FINAL VERSION with mode_machine fix)

import rclpy
from rclpy.node import Node
from unitree_hg.msg import LowState, LowCmd, MotorCmd
import numpy as np
import time
import sys
import os
import struct

# --- 导入原生SDK组件 ---
try:
    # 请根据你的实际路径修改
    unitree_sdk2_python_path = '/home/ntu/g1ws/unitree_sdk2_python' 
    if not os.path.exists(unitree_sdk2_python_path):
        raise FileNotFoundError(f"指定的路径不存在: {unitree_sdk2_python_path}")
    sys.path.append(unitree_sdk2_python_path)

    from unitree_sdk2py.core.channel import ChannelFactoryInitialize
    from unitree_sdk2py.idl.default import unitree_hg_msg_dds__LowCmd_
    from unitree_sdk2py.utils.crc import CRC
    from unitree_sdk2py.comm.motion_switcher.motion_switcher_client import MotionSwitcherClient
except (ModuleNotFoundError, FileNotFoundError) as e:
    print(f"致命错误：无法导入SDK组件。请确保 'sdk_python' 项目存在于 '{unitree_sdk2_python_path}'。")
    print(f"详细错误: {e}")
    sys.exit(1)

# --- 参数定义 ---
G1_NUM_MOTOR = 29
Kp = [60,60,60,100,40,40, 60,60,60,100,40,40, 60,40,40, 40,40,40,40,40,40,40, 40,40,40,40,40,40,40]
Kd = [1,1,1,2,1,1, 1,1,1,2,1,1, 1,1,1, 1,1,1,1,1,1,1, 1,1,1,1,1,1,1]

# --- 运动参数 ---
TARGET_JOINT_ID = 22
MAX_DEVIATION_RAD = 1.0 
CONTROL_DT = 0.002

class JoystickArmControlNode(Node):
    def __init__(self):
        super().__init__('joystick_arm_control_node')
        
        # --- 状态变量 ---
        self.initial_q = None
        self.node_ready = False
        self.joystick_rh_y = 0.0
        self.mode_machine = 0  # <-- 修改点1: 初始化 mode_machine 状态变量
        self.crc_calculator = CRC()
        
        self.get_logger().info("Gaining low-level control of the robot...")
        self.msc = MotionSwitcherClient()
        self.msc.Init()
        status, result = self.msc.CheckMode()
        while result['name']:
            self.msc.ReleaseMode()
            status, result = self.msc.CheckMode()
            time.sleep(1)
        self.get_logger().info("Successfully gained low-level control.")

        self.subscription = self.create_subscription(
            LowState, 'lowstate', self._lowstate_callback, 10)
        self.publisher = self.create_publisher(LowCmd, 'lowcmd', 10)
        self.control_timer = self.create_timer(CONTROL_DT, self._control_loop)
        self.get_logger().info("JoystickArmControlNode initialized, waiting for robot state...")

    def _lowstate_callback(self, msg: LowState):
        if not self.node_ready:
            self.initial_q = np.array([m.q for m in msg.motor_state])
            self.node_ready = True
            self.get_logger().info(f"Successfully received initial robot state, remote control activated!")
            
        self.mode_machine = msg.mode_machine

        remote_data = bytes(msg.wireless_remote)
        if len(remote_data) != 40:
            self.get_logger().warn(f"Remote controller data length abnormal: {len(remote_data)} bytes", throttle_duration_sec=5)
            return
            
        try:
            _, _, _, _, _, rh_y, _, _ = struct.unpack('<2B H 5f', remote_data[:24])
            self.joystick_rh_y = rh_y
        except struct.error as e:
            self.get_logger().error(f"Error decoding remote controller data: {e}", throttle_duration_sec=5)

    def _control_loop(self):
        if not self.node_ready:
            return
            
        target_q = self.initial_q.copy() 
        deviation = self.joystick_rh_y * MAX_DEVIATION_RAD
        target_q[TARGET_JOINT_ID] = self.initial_q[TARGET_JOINT_ID] + deviation

        cmd_msg = LowCmd()
        cmd_msg.mode_machine = self.mode_machine 

        for i in range(G1_NUM_MOTOR):
            motor_cmd = MotorCmd()
            motor_cmd.mode = 1
            motor_cmd.q = target_q[i]
            motor_cmd.dq = 0.0
            motor_cmd.tau = 0.0
            motor_cmd.kp = float(Kp[i])
            motor_cmd.kd = float(Kd[i])
            cmd_msg.motor_cmd[i] = motor_cmd
        
        sdk_cmd_for_crc = unitree_hg_msg_dds__LowCmd_()
        sdk_cmd_for_crc.mode_machine = cmd_msg.mode_machine
        for i in range(G1_NUM_MOTOR):
            sdk_cmd_for_crc.motor_cmd[i] = cmd_msg.motor_cmd[i]
        cmd_msg.crc = self.crc_calculator.Crc(sdk_cmd_for_crc)
        
        self.publisher.publish(cmd_msg)

def main(args=None):
    network_interface = "eno1" 
    if len(sys.argv) > 1:
        network_interface = sys.argv[1]

    ChannelFactoryInitialize(0, network_interface)
    rclpy.init(args=args)
    
    joystick_node = JoystickArmControlNode()
    
    try:
        rclpy.spin(joystick_node)
    except (KeyboardInterrupt, SystemExit):
        pass
    finally:
        joystick_node.destroy_node()
        rclpy.shutdown()

if __name__ == '__main__':
    main()