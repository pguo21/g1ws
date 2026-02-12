#!/usr/bin/env python3
"""
MuJoCo Simulation Node for G1 Robot
===================================
加载 G1 URDF，启动 MuJoCo 仿真，接收关节指令并发布关节状态

功能:
1. 加载 URDF 并转换为 MuJoCo 模型
2. 订阅 /joint_commands (sensor_msgs/JointState) 接收关节位置指令
3. 发布 /joint_states (sensor_msgs/JointState) 供 robot_state_publisher 使用
4. 可选: 显示 MuJoCo 可视化窗口

Author: G1 DuArm Team
Date: 2026-02-06
"""

import rclpy
from rclpy.node import Node
from sensor_msgs.msg import JointState
from std_msgs.msg import Header
import mujoco
import mujoco.viewer
import numpy as np
import yaml
import os
import threading
import time
from ament_index_python.packages import get_package_share_directory


class MuJoCoSimNode(Node):
    def __init__(self):
        super().__init__('mujoco_sim_node')
        
        # 声明参数
        self.declare_parameter('urdf_path', '')
        self.declare_parameter('joint_config_path', '')
        self.declare_parameter('show_viewer', True)
        self.declare_parameter('sim_rate', 100.0)  # Hz
        self.declare_parameter('control_mode', 'position')  # position or velocity
        
        # 获取参数
        urdf_path = self.get_parameter('urdf_path').get_parameter_value().string_value
        joint_config_path = self.get_parameter('joint_config_path').get_parameter_value().string_value
        self.show_viewer = self.get_parameter('show_viewer').get_parameter_value().bool_value
        self.sim_rate = self.get_parameter('sim_rate').get_parameter_value().double_value
        
        # 默认路径
        if not urdf_path:
            try:
                pkg_path = get_package_share_directory('g1_description')
                urdf_path = os.path.join(pkg_path, 'urdf', 'g1_body29_hand14.urdf')
            except:
                urdf_path = '/home/ntu/g1ws/unitree_ros2/g1duarm/src/g1_description/urdf/g1_body29_hand14.urdf'
        
        if not joint_config_path:
            try:
                pkg_path = get_package_share_directory('g1_motion')
                joint_config_path = os.path.join(pkg_path, 'config', 'g1_joint_config.yaml')
            except:
                joint_config_path = '/home/ntu/g1ws/unitree_ros2/g1duarm/src/g1_motion/g1_motion/config/g1_joint_config.yaml'
        
        self.get_logger().info(f'Loading URDF from: {urdf_path}')
        self.get_logger().info(f'Loading joint config from: {joint_config_path}')
        
        # 加载关节配置
        self.joint_config = self._load_joint_config(joint_config_path)
        
        # 加载 URDF 并创建 MuJoCo 模型
        self._load_mujoco_model(urdf_path)
        
        # 关节名称映射 (URDF joint name -> MuJoCo actuator/joint index)
        self._setup_joint_mapping()
        
        # 当前关节指令
        self.joint_commands = {}
        self.command_lock = threading.Lock()
        
        # 发布者和订阅者
        self.joint_state_pub = self.create_publisher(JointState, '/joint_states', 10)
        self.joint_cmd_sub = self.create_subscription(
            JointState, '/joint_commands', self._joint_command_callback, 10)
        
        # 仿真定时器
        self.sim_timer = self.create_timer(1.0 / self.sim_rate, self._sim_step)
        
        # MuJoCo 可视化线程
        self.viewer = None
        self.viewer_thread = None
        self.running = True
        
        if self.show_viewer:
            self._start_viewer()
        
        # 设置初始姿态
        self._set_initial_pose()
        
        self.get_logger().info('MuJoCo Simulation Node initialized!')
        self.get_logger().info(f'  Simulation rate: {self.sim_rate} Hz')
        self.get_logger().info(f'  Number of joints: {len(self.joint_names)}')
        self.get_logger().info(f'  Publishing to: /joint_states')
        self.get_logger().info(f'  Subscribing to: /joint_commands')
    
    def _load_joint_config(self, config_path):
        """加载关节配置 YAML"""
        try:
            with open(config_path, 'r') as f:
                config = yaml.safe_load(f)
            return config
        except Exception as e:
            self.get_logger().warn(f'Failed to load joint config: {e}')
            return {}
    
    def _load_mujoco_model(self, urdf_path):
        """加载 URDF 并转换为 MuJoCo 模型"""
        try:
            # 获取 URDF 所在目录 (mesh 文件的相对路径基于此目录)
            urdf_dir = os.path.dirname(os.path.abspath(urdf_path))
            
            # 读取 URDF 并处理 mesh 路径
            with open(urdf_path, 'r') as f:
                urdf_string = f.read()
            
            # 将相对 mesh 路径转换为绝对路径
            # URDF 中的 mesh 通常是 "meshes/xxx.STL" 或 "package://..."
            import re
            
            def resolve_mesh_path(match):
                """替换 mesh filename 为绝对路径"""
                full_match = match.group(0)
                filename = match.group(1)
                
                # 如果已经是绝对路径，保持不变
                if filename.startswith('/'):
                    return full_match
                
                # 如果是 package:// 路径，解析为绝对路径
                if filename.startswith('package://'):
                    parts = filename[10:].split('/', 1)
                    if len(parts) == 2:
                        pkg_name, rel_path = parts
                        try:
                            pkg_dir = get_package_share_directory(pkg_name)
                            abs_path = os.path.join(pkg_dir, rel_path)
                            return f'filename="{abs_path}"'
                        except:
                            pass
                    return full_match
                
                # 相对路径：基于 URDF 目录解析
                abs_path = os.path.join(urdf_dir, filename)
                return f'filename="{abs_path}"'
            
            # 替换所有 mesh filename
            urdf_string = re.sub(r'filename="([^"]+)"', resolve_mesh_path, urdf_string)
            
            self.get_logger().info(f'URDF mesh paths resolved relative to: {urdf_dir}')
            
            # 从修改后的 URDF 创建 MuJoCo 模型
            self.model = mujoco.MjModel.from_xml_string(urdf_string)
            self.data = mujoco.MjData(self.model)
            
            self.get_logger().info(f'MuJoCo model loaded successfully!')
            self.get_logger().info(f'  nq (positions): {self.model.nq}')
            self.get_logger().info(f'  nv (velocities): {self.model.nv}')
            self.get_logger().info(f'  nu (actuators): {self.model.nu}')
            
        except Exception as e:
            self.get_logger().error(f'Failed to load MuJoCo model: {e}')
            raise
    
    def _setup_joint_mapping(self):
        """建立关节名称到 MuJoCo 索引的映射"""
        self.joint_names = []
        self.joint_to_qpos_idx = {}
        self.joint_to_qvel_idx = {}
        self.joint_to_actuator_idx = {}
        
        # 遍历所有关节
        for i in range(self.model.njnt):
            joint_name = mujoco.mj_id2name(self.model, mujoco.mjtObj.mjOBJ_JOINT, i)
            if joint_name and 'fixed' not in joint_name.lower():
                # 获取 qpos 索引
                qpos_adr = self.model.jnt_qposadr[i]
                qvel_adr = self.model.jnt_dofadr[i]
                
                self.joint_names.append(joint_name)
                self.joint_to_qpos_idx[joint_name] = qpos_adr
                self.joint_to_qvel_idx[joint_name] = qvel_adr
        
        # 遍历所有执行器
        for i in range(self.model.nu):
            actuator_name = mujoco.mj_id2name(self.model, mujoco.mjtObj.mjOBJ_ACTUATOR, i)
            if actuator_name:
                # 尝试匹配关节名称
                for jname in self.joint_names:
                    if jname in actuator_name or actuator_name in jname:
                        self.joint_to_actuator_idx[jname] = i
                        break
        
        self.get_logger().info(f'Joint mapping established:')
        for jname in self.joint_names[:10]:  # 只显示前10个
            act_idx = self.joint_to_actuator_idx.get(jname, 'N/A')
            self.get_logger().info(f'  {jname}: actuator={act_idx}')
        if len(self.joint_names) > 10:
            self.get_logger().info(f'  ... and {len(self.joint_names) - 10} more joints')
    
    def _set_initial_pose(self):
        """设置初始姿态 (从 GP_State_HC 配置)"""
        if 'GP_State_HC' in self.joint_config:
            hc_config = self.joint_config['GP_State_HC']['joints']
            
            # 映射 motor 名称到 URDF 关节名称
            motor_to_joint = {
                'motor_15_left_shoulder_pitch': 'left_shoulder_pitch_joint',
                'motor_16_left_shoulder_roll': 'left_shoulder_roll_joint',
                'motor_17_left_shoulder_yaw': 'left_shoulder_yaw_joint',
                'motor_18_left_elbow': 'left_elbow_joint',
                'motor_19_left_wrist_roll': 'left_wrist_roll_joint',
                'motor_20_left_wrist_pitch': 'left_wrist_pitch_joint',
                'motor_21_left_wrist_yaw': 'left_wrist_yaw_joint',
                'motor_22_right_shoulder_pitch': 'right_shoulder_pitch_joint',
                'motor_23_right_shoulder_roll': 'right_shoulder_roll_joint',
                'motor_24_right_shoulder_yaw': 'right_shoulder_yaw_joint',
                'motor_25_right_elbow': 'right_elbow_joint',
                'motor_26_right_wrist_roll': 'right_wrist_roll_joint',
                'motor_27_right_wrist_pitch': 'right_wrist_pitch_joint',
                'motor_28_right_wrist_yaw': 'right_wrist_yaw_joint',
            }
            
            for motor_name, value in hc_config.items():
                if motor_name in motor_to_joint:
                    joint_name = motor_to_joint[motor_name]
                    if joint_name in self.joint_to_qpos_idx:
                        idx = self.joint_to_qpos_idx[joint_name]
                        self.data.qpos[idx] = value
                        self.joint_commands[joint_name] = value
            
            # 前向运动学更新
            mujoco.mj_forward(self.model, self.data)
            self.get_logger().info('Initial pose set from GP_State_HC')
    
    def _joint_command_callback(self, msg: JointState):
        """接收关节指令"""
        with self.command_lock:
            for i, name in enumerate(msg.name):
                if i < len(msg.position):
                    self.joint_commands[name] = msg.position[i]
    
    def _sim_step(self):
        """仿真步进"""
        # 应用关节指令
        with self.command_lock:
            for joint_name, target_pos in self.joint_commands.items():
                if joint_name in self.joint_to_actuator_idx:
                    act_idx = self.joint_to_actuator_idx[joint_name]
                    self.data.ctrl[act_idx] = target_pos
                elif joint_name in self.joint_to_qpos_idx:
                    # 直接设置位置（如果没有执行器）
                    idx = self.joint_to_qpos_idx[joint_name]
                    self.data.qpos[idx] = target_pos
        
        # MuJoCo 步进
        mujoco.mj_step(self.model, self.data)
        
        # 发布关节状态
        self._publish_joint_states()
    
    def _publish_joint_states(self):
        """发布当前关节状态"""
        msg = JointState()
        msg.header = Header()
        msg.header.stamp = self.get_clock().now().to_msg()
        msg.header.frame_id = ''
        
        for joint_name in self.joint_names:
            if joint_name in self.joint_to_qpos_idx:
                qpos_idx = self.joint_to_qpos_idx[joint_name]
                qvel_idx = self.joint_to_qvel_idx[joint_name]
                
                msg.name.append(joint_name)
                msg.position.append(float(self.data.qpos[qpos_idx]))
                msg.velocity.append(float(self.data.qvel[qvel_idx]))
                msg.effort.append(0.0)  # MuJoCo 不直接提供力矩
        
        self.joint_state_pub.publish(msg)
    
    def _start_viewer(self):
        """启动 MuJoCo 可视化窗口"""
        def viewer_loop():
            try:
                with mujoco.viewer.launch_passive(self.model, self.data) as viewer:
                    self.viewer = viewer
                    while self.running and viewer.is_running():
                        viewer.sync()
                        time.sleep(1.0 / 60.0)  # 60 FPS
            except Exception as e:
                self.get_logger().warn(f'Viewer error: {e}')
        
        self.viewer_thread = threading.Thread(target=viewer_loop, daemon=True)
        self.viewer_thread.start()
        self.get_logger().info('MuJoCo viewer started in background thread')
    
    def destroy_node(self):
        """清理资源"""
        self.running = False
        if self.viewer_thread:
            self.viewer_thread.join(timeout=1.0)
        super().destroy_node()


def main(args=None):
    rclpy.init(args=args)
    
    try:
        node = MuJoCoSimNode()
        rclpy.spin(node)
    except KeyboardInterrupt:
        pass
    except Exception as e:
        print(f'Error: {e}')
    finally:
        rclpy.shutdown()


if __name__ == '__main__':
    main()
