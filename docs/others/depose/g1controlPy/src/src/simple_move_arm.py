# simple_move_arm.py

import rclpy
from rclpy.node import Node
from unitree_hg.msg import LowState, LowCmd, MotorCmd
import numpy as np
import time
import sys
import os


# --- 导入原生SDK组件 ---
try:
    unitree_sdk2_python_path = '/home/ntu/g1ws/unitree_sdk2_python' # 请根据你的实际路径修改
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

# --- 参数定义 (参考 g1_low_level_example.py) ---
G1_NUM_MOTOR = 29
# 电机Kp和Kd增益
Kp = [60,60,60,100,40,40, 60,60,60,100,40,40, 60,40,40, 40,40,40,40,40,40,40, 40,40,40,40,40,40,40]
Kd = [1,1,1,2,1,1, 1,1,1,2,1,1, 1,1,1, 1,1,1,1,1,1,1, 1,1,1,1,1,1,1]

# --- 运动参数 ---
TARGET_JOINT_ID = 22 # 左肩俯仰关节
POSITION_CHANGE_RAD = -2.0 # 运动幅度 (弧度)
MOVE_DURATION_S = 5.0 # 单程运动时长 (秒)
CONTROL_DT = 0.002 # 控制周期 (秒), 对应500Hz


class SingleArmMoveNode(Node):
    """
    一个模仿 g1_low_level_example.py 框架的 ROS 2 节点，用于单次移动左臂。
    """
    def __init__(self):
        super().__init__('single_arm_move_node')
        
        # --- 状态变量，模仿 g1_low_level_example.py 中的 Custom 类 ---
        self.time_ = 0.0
        self.initial_q = None
        self.mode_machine = 0
        self.node_ready = False
        self.move_stage = "idle" # "move_to_target", "move_back", "finished"
        self.crc_calculator = CRC()
        
        # 获取机器人控制权
        self.get_logger().info("正在获取机器人底层控制权...")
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

        # 创建ROS 2定时器，用于驱动控制循环
        self.control_timer = self.create_timer(CONTROL_DT, self._control_loop)
        self.get_logger().info("等待接收机器人初始状态...")

    def _lowstate_callback(self, msg: LowState):
        """模仿 LowStateHandler，用于获取初始状态"""
        if not self.node_ready:
            self.initial_q = np.array([m.q for m in msg.motor_state])
            self.mode_machine = msg.mode_machine
            self.node_ready = True
            self.get_logger().info(f"成功接收到机器人初始状态，运动将在2秒后开始...")
            # 增加一个延时，确保有足够的时间从遥控器切换到代码控制
            time.sleep(2.0) 
            self.move_stage = "move_to_target"

    def _control_loop(self):
        """控制循环，模仿 LowCmdWrite 方法，由ROS 2定时器驱动"""
        if not self.node_ready or self.move_stage == "finished":
            return
            
        # --- 运动逻辑 ---
        if self.move_stage == "idle":
            # 保持所有关节在初始位置
            target_q = self.initial_q
        else:
            # 计算当前运动阶段的起始和目标位置
            if self.move_stage == "move_to_target":
                start_q = self.initial_q
                end_q = self.initial_q.copy()
                end_q[TARGET_JOINT_ID] += POSITION_CHANGE_RAD
            elif self.move_stage == "move_back":
                start_q = self.initial_q.copy()
                start_q[TARGET_JOINT_ID] += POSITION_CHANGE_RAD
                end_q = self.initial_q # 轻微超调，防止关节停在边界位置
            
            # 使用线性插值计算当前时刻的目标位置
            ratio = min(self.time_ / MOVE_DURATION_S, 1.0)
            target_q = (1.0 - ratio) * start_q + ratio * end_q
            self.time_ += CONTROL_DT
            
            # 检查是否完成一个阶段的运动
            if ratio >= 1.0:
                self.time_ = 0.0 # 重置计时器
                if self.move_stage == "move_to_target":
                    self.get_logger().info("已到达目标位置，准备返回。")
                    self.move_stage = "move_back"
                elif self.move_stage == "move_back":
                    self.get_logger().info("已返回初始位置，任务完成。节点将关闭。")
                    self.move_stage = "finished"
                    self.control_timer.cancel()
                    rclpy.shutdown()

        # --- 指令填充与发布 ---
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
        
        # 使用原生SDK对象进行CRC计算
        sdk_cmd_for_crc = unitree_hg_msg_dds__LowCmd_()
        sdk_cmd_for_crc.mode_machine = cmd_msg.mode_machine
        for i in range(G1_NUM_MOTOR):
            sdk_cmd_for_crc.motor_cmd[i] = cmd_msg.motor_cmd[i]
        cmd_msg.crc = self.crc_calculator.Crc(sdk_cmd_for_crc)
        
        self.publisher.publish(cmd_msg)

def main(args=None):
    network_interface = "eno1" # 请根据你的实际网络接口修改
    if len(sys.argv) > 1:
        network_interface = sys.argv[1]

    ChannelFactoryInitialize(0, network_interface)
    rclpy.init(args=args)
    
    move_node = SingleArmMoveNode()
    
    try:
        rclpy.spin(move_node)
    except (KeyboardInterrupt, SystemExit):
        pass
    finally:
        move_node.destroy_node()

if __name__ == '__main__':
    main()