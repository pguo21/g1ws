# g1_remote_control.py

import rclpy
from rclpy.node import Node
from unitree_hg.msg import LowState, LowCmd, MotorCmd
import numpy as np
import time
import sys
import os
import struct

# --- Manually add project paths to fix import errors ---
unitree_sdk2_python_path = '/home/ntu/g1ws/unitree_sdk2_python'
if os.path.exists(unitree_sdk2_python_path):
    sys.path.append(unitree_sdk2_python_path)

xr_teleoperate_path = '/home/ntu/g1ws/xr_teleoperate'
if os.path.exists(xr_teleoperate_path):
    sys.path.append(xr_teleoperate_path)

# --- Import necessary SDK components, following the user's working examples ---
try:
    # Assuming the environment is sourced correctly, we don't need to modify sys.path
    from unitree_sdk2py.core.channel import ChannelFactoryInitialize
    from unitree_sdk2py.idl.default import unitree_hg_msg_dds__LowCmd_
    from unitree_sdk2py.utils.crc import CRC
    from unitree_sdk2py.comm.motion_switcher.motion_switcher_client import MotionSwitcherClient
    from teleop.robot_control.robot_arm_ik import G1_29_ArmIK

except (ModuleNotFoundError, FileNotFoundError) as e:
    print(f"Fatal Error: Could not import a required module.")
    print("Please ensure 'xr_teleoperate' and 'unitree_sdk2_python' are installed in your environment,")
    print("and that you have sourced the correct ROS 2 and conda environments.")
    print(f"Detail: {e}")
    sys.exit(1)

# --- Remote Controller Button Mapping ---
BUTTON_MAP = {
    'R1': 0x0001, 'L1': 0x0002, 'start': 0x0004, 'select': 0x0008,
    'R2': 0x0010, 'L2': 0x0020, 'F1': 0x0040, 'F2': 0x0080,
    'A': 0x0100, 'B': 0x0200, 'X': 0x0400, 'Y': 0x0800,
    'up': 0x1000, 'right': 0x2000, 'down': 0x4000, 'left': 0x8000,
}

# --- Parameter Definitions ---
G1_NUM_MOTOR = 29
# ARM_MOTOR_IDS = list(range(15, 29))
# Kp = [60,60,60,100,40,40, 60,60,60,100,40,40, 60,40,40, 40,40,40,40,40,40,40, 40,40,40,40,40,40,40]
# Kd = [1,1,1,2,1,1, 1,1,1,2,1,1, 1,1,1, 1,1,1,1,1,1,1, 1,1,1,1,1,1,1]

ARM_MOTOR_IDS = list(range(15, 29)) # Motor IDs for the 14 arm joints
# Set gains for non-arm motors to 0 to prevent accidental movement
Kp = [0]*15 + [60, 40, 40, 40, 40, 40, 40, 60, 40, 40, 40, 40, 40, 40]
Kd = [0]*15 + [1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1]

# --- 遥操作参数 ---
JOYSTICK_SPEED = 0.2  # 水平移动速度 (米/秒)
Z_SPEED = 0.1         # 垂直移动速度 (米/秒)
CONTROL_FREQUENCY = 100 # 控制频率 (Hz)

def create_se3_matrix(translation):
    """Helper function to create a 4x4 SE(3) matrix from a translation vector."""
    mat = np.eye(4)
    mat[:3, 3] = translation
    return mat

class G1RemoteControlNode(Node):
    def __init__(self):
        super().__init__('g1_remote_control_node')
        
        # 状态变量
        self.current_full_q = None
        self.current_full_dq = None
        self.mode_machine = 0
        self.buttons = 0
        self.joystick_lx, self.joystick_ly = 0.0, 0.0
        self.joystick_rx, self.joystick_ry = 0.0, 0.0
        self.crc_calculator = CRC()

        # Initialize IK solver
        self.get_logger().info("Initializing IK solver...")
        try:
            self.ik_solver = G1_29_ArmIK(Unit_Test=False) # Use Unit_Test=False for normal operation
        except Exception as e:
            self.get_logger().error(f"Failed to initialize IK solver: {e}", exc_info=True)
            sys.exit(1)
        self.get_logger().info("IK solver initialized.")

        # Initialize arm target poses as 4x4 NumPy arrays
        # self.left_target_pose = create_se3_matrix(np.array([0.4, 0.25, 0.2]))
        # self.right_target_pose = create_se3_matrix(np.array([0.4, -0.25, 0.2]))

        self.left_target_pose = create_se3_matrix(np.array([0.4, 0.25, 0.2]))
        self.right_target_pose = create_se3_matrix(np.array([0.4, -0.25, 0.2]))

        # Take over robot's low-level control
        self.get_logger().info("Requesting low-level control of the robot...")
        self.msc = MotionSwitcherClient()
        self.msc.Init()
        status, result = self.msc.CheckMode()
        while result['name']:
            self.msc.ReleaseMode()
            status, result = self.msc.CheckMode()
            time.sleep(1)
        self.get_logger().info("成功获取底层控制权！")

        # 创建ROS 2订阅者和发布者
        self.subscription = self.create_subscription(
            LowState, 'lowstate', self._lowstate_callback, 10)
        self.publisher = self.create_publisher(LowCmd, 'lowcmd', 10)

        # 创建ROS 2定时器
        self.control_timer = self.create_timer(1.0 / CONTROL_FREQUENCY, self._control_loop)
        self.get_logger().info("G1遥控节点已启动，等待接收机器人初始状态...")

    def _lowstate_callback(self, msg: LowState):
        """解码遥控器和机器人状态"""
        self.current_full_q = np.array([m.q for m in msg.motor_state])
        self.current_full_dq = np.array([m.dq for m in msg.motor_state])
        self.mode_machine = msg.mode_machine

        # Decode joystick and button data from the 40-byte array
        remote_data = bytes(msg.wireless_remote)
        if len(remote_data) == 40:
            try:
                # 严格按照 g1_console_decoder.py 的格式解码
                _h1, _h2, buttons, lh_x, rh_x, rh_y, _unk, lh_y = struct.unpack('<2B H 5f', remote_data[:24])
                self.buttons = buttons
                # self.joystick_lx = lh_x if abs(lh_x) > 0.15 else 0.0
                # self.joystick_ly = lh_y if abs(lh_y) > 0.15 else 0.0
                # self.joystick_rx = rh_x if abs(rh_x) > 0.15 else 0.0
                # self.joystick_ry = rh_y if abs(rh_y) > 0.15 else 0.0

                self.joystick_lx = lh_x if abs(lh_x) > 0.1 else 0.0
                self.joystick_ly = lh_y if abs(lh_y) > 0.1 else 0.0
                self.joystick_rx = rh_x if abs(rh_x) > 0.1 else 0.0
                self.joystick_ry = rh_y if abs(rh_y) > 0.1 else 0.0

            except struct.error:
                pass

    def _control_loop(self):
        """主控制循环"""
        if self.current_full_q is None:
            return # Wait for the first state message
            
        # --- 更新目标位姿 ---
        # 1. 垂直(Z)方向控制 (方向键上/下)
        delta_z = 0.0
        if self.buttons & BUTTON_MAP['up']: delta_z = Z_SPEED / CONTROL_FREQUENCY
        elif self.buttons & BUTTON_MAP['down']: delta_z = -Z_SPEED / CONTROL_FREQUENCY
        
        self.left_target_pose[2, 3] += delta_z
        self.right_target_pose[2, 3] += delta_z

        self.left_target_pose[0, 3] += -self.joystick_ly * JOYSTICK_SPEED / CONTROL_FREQUENCY
        self.left_target_pose[1, 3] += -self.joystick_lx * JOYSTICK_SPEED / CONTROL_FREQUENCY

        self.right_target_pose[0, 3] += -self.joystick_ry * JOYSTICK_SPEED / CONTROL_FREQUENCY
        self.right_target_pose[1, 3] += -self.joystick_rx * JOYSTICK_SPEED / CONTROL_FREQUENCY

        # --- Inverse Kinematics ---
        current_arm_q = self.current_full_q[ARM_MOTOR_IDS]
        current_arm_dq = self.current_full_dq[ARM_MOTOR_IDS]
        sol_q, sol_tauff = self.ik_solver.solve_ik(
            self.left_target_pose, self.right_target_pose, current_arm_q, current_arm_dq)

        # --- 指令填充与发布 (基于simple_move_arm的稳定框架) ---
        cmd_msg = LowCmd()
        sdk_cmd_for_crc = unitree_hg_msg_dds__LowCmd_()

        for i in range(G1_NUM_MOTOR):
            motor_cmd = MotorCmd()
            motor_cmd.mode = 1 # Servo mode
            motor_cmd.dq = 0.0
            motor_cmd.kp = float(Kp[i])
            motor_cmd.kd = float(Kd[i])

            if i in ARM_MOTOR_IDS:
                arm_idx = ARM_MOTOR_IDS.index(i)
                motor_cmd.q = sol_q[arm_idx]
                motor_cmd.tau = sol_tauff[arm_idx]
            else:
                motor_cmd.q = self.current_full_q[i] # Hold position for non-arm motors
                motor_cmd.tau = 0.0
            
            cmd_msg.motor_cmd[i] = motor_cmd
            sdk_cmd_for_crc.motor_cmd[i] = motor_cmd

        # 使用原生SDK对象进行CRC计算
        # sdk_cmd_for_crc = unitree_hg_msg_dds__LowCmd_()
        # sdk_cmd_for_crc.mode_machine = cmd_msg.mode_machine
        # for i in range(G1_NUM_MOTOR):
            # sdk_cmd_for_crc.motor_cmd[i] = cmd_msg.motor_cmd[i]
        cmd_msg.crc = self.crc_calculator.Crc(sdk_cmd_for_crc)
        self.publisher.publish(cmd_msg)

def main(args=None):
    network_interface = "eno1" # 可选：指定网络接口，如 "eno1"
    if len(sys.argv) > 1:
        network_interface = sys.argv[1]
    
    ChannelFactoryInitialize(0, network_interface)
    rclpy.init(args=args)
    
    teleop_node = G1RemoteControlNode()
    
    try:
        rclpy.spin(teleop_node)
    except (KeyboardInterrupt, SystemExit):
        pass
    finally:
        teleop_node.get_logger().info("Shutting down, releasing control.")
        teleop_node.msc.ReleaseMode() # Release low-level control
        teleop_node.destroy_node()
        rclpy.shutdown()

if __name__ == '__main__':
    main()
