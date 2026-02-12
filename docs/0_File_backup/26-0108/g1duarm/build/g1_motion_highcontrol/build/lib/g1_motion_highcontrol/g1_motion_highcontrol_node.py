#!/usr/bin/env python3
"""
G1 Motion High Control Node (Minimal)
功能：
1. 初始化DDS (Unitree SDK)
2. 锁定全身关节
3. 开启高层运动控制 (Motion Mode)
"""

import sys
import os

# 1. 引入Unitree SDK路径 (用户指定)
SDK_PATH = '/home/ntu/g1ws/unitree_sdk2_python'
if SDK_PATH not in sys.path:
    sys.path.append(SDK_PATH)

import time
import rclpy
from rclpy.node import Node

# Unitree SDK Imports
from unitree_sdk2py.core.channel import ChannelPublisher, ChannelSubscriber, ChannelFactoryInitialize
from unitree_sdk2py.idl.unitree_hg.msg.dds_ import LowCmd_ as LowCmd, LowState_ as LowState
from unitree_sdk2py.idl.default import unitree_hg_msg_dds__LowCmd_
from unitree_sdk2py.utils.crc import CRC

class G1MotionHighControl(Node):
    def __init__(self):
        super().__init__('g1_motion_highcontrol')
        self.get_logger().info(">>> G1 Motion High Control Node Starting...")

        # 2. 初始化DDS
        # 0: Real Robot, 1: Simulation
        # 必须指定网卡名称！
        ChannelFactoryInitialize(0, "eno1") 
        
        self.pub = ChannelPublisher("rt/arm_sdk", LowCmd)
        self.pub.Init()
        
        self.sub = ChannelSubscriber("rt/lowstate", LowState)
        self.sub.Init()

        # 等待连接（最多30秒）
        self.get_logger().info("Waiting for DDS connection (rt/lowstate)...")
        timeout = 30
        elapsed = 0
        while self.sub.Read() is None:
            if elapsed >= timeout:
                self.get_logger().error(f"Timeout: No lowstate received after {timeout}s")
                self.get_logger().error("Please check:")
                self.get_logger().error("  1. Is the robot powered on?")
                self.get_logger().error("  2. Is the network interface correct? (default: enp3s0)")
                self.get_logger().error("  3. Try running: ros2 topic list")
                raise RuntimeError("DDS connection timeout")
            if elapsed % 5 == 0:
                self.get_logger().info(f"Still waiting... ({elapsed}/{timeout}s)")
            time.sleep(1.0)
            elapsed += 1
        
        self.get_logger().info("DDS Connected!")

        # 3. 初始化控制消息 & 锁定关节
        self.crc = CRC()
        self.cmd_msg = unitree_hg_msg_dds__LowCmd_()
        self.cmd_msg.mode_pr = 0
        self.cmd_msg.mode_machine = self.sub.Read().mode_machine
        
        # 关键：在锁定关节前就设置motion mode（参考robot_arm.py第167行）
        self.cmd_msg.motor_cmd[29].q = 1.0
        
        self.lock_current_joints()

        # 4. 开启控制循环 (250Hz)
        self.create_timer(0.004, self.control_loop)
        self.get_logger().info("="*50)
        self.get_logger().info("Motion Mode ENABLED - Robot is now under low-level control")
        self.get_logger().info("="*50)

    def lock_current_joints(self):
        """读取当前状态并锁定"""
        state = self.sub.Read()
        
        # G1有29个电机，但SDK数组大小可能是35
        for i in range(35):
            self.cmd_msg.motor_cmd[i].mode = 1 # Enable
            self.cmd_msg.motor_cmd[i].q = state.motor_state[i].q
            self.cmd_msg.motor_cmd[i].dq = 0.0
            self.cmd_msg.motor_cmd[i].tau = 0.0
            
            # 简单增益设置
            if i < 12: # 腿部
                self.cmd_msg.motor_cmd[i].kp = 300.0
                self.cmd_msg.motor_cmd[i].kd = 3.0
            elif i >= 15 and i <= 28: # 手臂
                self.cmd_msg.motor_cmd[i].kp = 80.0
                self.cmd_msg.motor_cmd[i].kd = 3.0
            else: # 腰部等
                self.cmd_msg.motor_cmd[i].kp = 100.0
                self.cmd_msg.motor_cmd[i].kd = 3.0

    def control_loop(self):
        # motor_cmd[29].q 已经在__init__中设置为1.0，这里只需发送
        # 发送指令
        self.cmd_msg.crc = self.crc.Crc(self.cmd_msg)
        self.pub.Write(self.cmd_msg)
    
    def shutdown_node(self):
        """安全退出：停止motion mode并释放控制"""
        self.get_logger().info("Shutting down - Stopping motion control...")
        
        # 渐进退出motion mode
        for weight in [0.8, 0.6, 0.4, 0.2, 0.0]:
            self.cmd_msg.motor_cmd[29].q = weight
            self.cmd_msg.crc = self.crc.Crc(self.cmd_msg)
            self.pub.Write(self.cmd_msg)
            time.sleep(0.05)
        
        self.get_logger().info("Motion control stopped. Robot can now be controlled by other methods.")

def main(args=None):
    rclpy.init(args=args)
    node = G1MotionHighControl()
    try:
        rclpy.spin(node)
    except KeyboardInterrupt:
        node.get_logger().info("KeyboardInterrupt received")
    finally:
        try:
            node.shutdown_node()
            node.destroy_node()
        except:
            pass
        if rclpy.ok():
            rclpy.shutdown()

if __name__ == '__main__':
    main()

if __name__ == '__main__':
    main()
