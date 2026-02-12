#!/usr/bin/env python3
"""
Interactive Marker Control Node for G1 Robot Arms
==================================================
创建交互式 Marker (球体) 来控制机械臂末端执行器位置
通过 IK 求解将末端位置转换为关节角度

功能:
1. 为左右手臂各创建一个交互式 Marker (可拖动的球体)
2. 当用户拖动球体时，使用 MoveIt IK 求解关节角度
3. 发布 /joint_commands 供 MuJoCo 仿真器使用

Author: G1 DuArm Team
Date: 2026-02-06
"""

import rclpy
from rclpy.node import Node
from rclpy.callback_groups import ReentrantCallbackGroup
from sensor_msgs.msg import JointState
from geometry_msgs.msg import Pose, Point, Quaternion
from visualization_msgs.msg import InteractiveMarker, InteractiveMarkerControl, Marker
from interactive_markers import InteractiveMarkerServer
from std_msgs.msg import Header
import numpy as np
import yaml
import os
from ament_index_python.packages import get_package_share_directory

# MoveIt imports
try:
    from moveit.core.robot_state import RobotState
    from moveit.core.robot_model import RobotModel
    from moveit_configs_utils import MoveItConfigsBuilder
    MOVEIT_AVAILABLE = True
except ImportError:
    MOVEIT_AVAILABLE = False
    print("Warning: MoveIt not available, using direct joint control mode")


class InteractiveArmController(Node):
    def __init__(self):
        super().__init__('interactive_arm_controller')
        
        # 参数
        self.declare_parameter('joint_config_path', '')
        self.declare_parameter('use_ik', False)  # 是否使用 IK (需要 MoveIt)
        self.declare_parameter('marker_scale', 0.08)  # Marker 球体大小
        
        joint_config_path = self.get_parameter('joint_config_path').get_parameter_value().string_value
        self.use_ik = self.get_parameter('use_ik').get_parameter_value().bool_value
        self.marker_scale = self.get_parameter('marker_scale').get_parameter_value().double_value
        
        # 加载关节配置
        if not joint_config_path:
            joint_config_path = '/home/ntu/g1ws/unitree_ros2/g1duarm/src/g1_motion/g1_motion/config/g1_joint_config.yaml'
        self.joint_config = self._load_joint_config(joint_config_path)
        
        # 关节名称定义
        self.left_arm_joints = [
            'left_shoulder_pitch_joint',
            'left_shoulder_roll_joint', 
            'left_shoulder_yaw_joint',
            'left_elbow_joint',
            'left_wrist_roll_joint',
            'left_wrist_pitch_joint',
            'left_wrist_yaw_joint',
        ]
        
        self.right_arm_joints = [
            'right_shoulder_pitch_joint',
            'right_shoulder_roll_joint',
            'right_shoulder_yaw_joint', 
            'right_elbow_joint',
            'right_wrist_roll_joint',
            'right_wrist_pitch_joint',
            'right_wrist_yaw_joint',
        ]
        
        # 当前关节角度
        self.current_joints = {}
        self._init_joints_from_config()
        
        # 发布者
        self.joint_cmd_pub = self.create_publisher(JointState, '/joint_commands', 10)
        
        # 订阅当前关节状态
        self.joint_state_sub = self.create_subscription(
            JointState, '/joint_states', self._joint_state_callback, 10)
        
        # 交互式 Marker 服务器
        self.marker_server = InteractiveMarkerServer(self, 'arm_control_markers')
        
        # 创建左右手臂的交互式 Marker
        self._create_arm_marker('left_arm', [0.3, 0.25, 0.0])   # 初始位置 (torso 坐标系)
        self._create_arm_marker('right_arm', [0.3, -0.25, 0.0])
        
        # 创建单关节控制滑块 Markers
        self._create_joint_sliders()
        
        self.marker_server.applyChanges()
        
        # 定期发布关节指令
        self.publish_timer = self.create_timer(0.02, self._publish_joint_commands)  # 50 Hz
        
        self.get_logger().info('Interactive Arm Controller initialized!')
        self.get_logger().info('  Use IK: ' + str(self.use_ik))
        self.get_logger().info('  Drag the spheres in RViz to control the arms')
        self.get_logger().info('  Or use the joint sliders for direct control')
    
    def _load_joint_config(self, config_path):
        """加载关节配置"""
        try:
            with open(config_path, 'r') as f:
                return yaml.safe_load(f)
        except Exception as e:
            self.get_logger().warn(f'Failed to load joint config: {e}')
            return {}
    
    def _init_joints_from_config(self):
        """从 GP_State_HC 初始化关节角度"""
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
        
        if 'GP_State_HC' in self.joint_config:
            hc_joints = self.joint_config['GP_State_HC']['joints']
            for motor_name, value in hc_joints.items():
                if motor_name in motor_to_joint:
                    joint_name = motor_to_joint[motor_name]
                    self.current_joints[joint_name] = value
        else:
            # 默认值
            for j in self.left_arm_joints + self.right_arm_joints:
                self.current_joints[j] = 0.0
    
    def _create_arm_marker(self, arm_name: str, init_pos: list):
        """创建手臂末端控制的交互式 Marker"""
        int_marker = InteractiveMarker()
        int_marker.header.frame_id = 'torso_link'
        int_marker.name = arm_name + '_target'
        int_marker.description = f'{arm_name.replace("_", " ").title()} Target'
        int_marker.scale = self.marker_scale * 2
        
        # 初始位置
        int_marker.pose.position.x = init_pos[0]
        int_marker.pose.position.y = init_pos[1]
        int_marker.pose.position.z = init_pos[2]
        int_marker.pose.orientation.w = 1.0
        
        # 创建球体 Marker
        sphere_marker = Marker()
        sphere_marker.type = Marker.SPHERE
        sphere_marker.scale.x = self.marker_scale
        sphere_marker.scale.y = self.marker_scale
        sphere_marker.scale.z = self.marker_scale
        
        if 'left' in arm_name:
            sphere_marker.color.r = 0.2
            sphere_marker.color.g = 0.8
            sphere_marker.color.b = 0.2
        else:
            sphere_marker.color.r = 0.8
            sphere_marker.color.g = 0.2
            sphere_marker.color.b = 0.2
        sphere_marker.color.a = 0.8
        
        # 6-DOF 控制
        control = InteractiveMarkerControl()
        control.always_visible = True
        control.markers.append(sphere_marker)
        int_marker.controls.append(control)
        
        # 添加移动控制 (X, Y, Z 轴)
        for axis, orientation in [
            ('x', [1, 0, 0, 1]),
            ('y', [0, 0, 1, 1]),
            ('z', [0, 1, 0, 1]),
        ]:
            move_control = InteractiveMarkerControl()
            move_control.name = f'move_{axis}'
            move_control.orientation.w = orientation[3]
            move_control.orientation.x = orientation[0]
            move_control.orientation.y = orientation[1]
            move_control.orientation.z = orientation[2]
            move_control.interaction_mode = InteractiveMarkerControl.MOVE_AXIS
            int_marker.controls.append(move_control)
        
        # 添加旋转控制
        for axis, orientation in [
            ('roll', [1, 0, 0, 1]),
            ('pitch', [0, 0, 1, 1]),
            ('yaw', [0, 1, 0, 1]),
        ]:
            rotate_control = InteractiveMarkerControl()
            rotate_control.name = f'rotate_{axis}'
            rotate_control.orientation.w = orientation[3]
            rotate_control.orientation.x = orientation[0]
            rotate_control.orientation.y = orientation[1]
            rotate_control.orientation.z = orientation[2]
            rotate_control.interaction_mode = InteractiveMarkerControl.ROTATE_AXIS
            int_marker.controls.append(rotate_control)
        
        # 注册回调
        self.marker_server.insert(int_marker, feedback_callback=self._marker_feedback)
    
    def _create_joint_sliders(self):
        """创建单关节控制滑块"""
        # 关节限制 (rad)
        joint_limits = {
            'left_shoulder_pitch_joint': (-3.0892, 2.6704),
            'left_shoulder_roll_joint': (-1.5882, 2.2515),
            'left_shoulder_yaw_joint': (-2.618, 2.618),
            'left_elbow_joint': (-1.0472, 2.0944),
            'left_wrist_roll_joint': (-1.97222, 1.97222),
            'left_wrist_pitch_joint': (-1.61443, 1.61443),
            'left_wrist_yaw_joint': (-1.61443, 1.61443),
            'right_shoulder_pitch_joint': (-3.0892, 2.6704),
            'right_shoulder_roll_joint': (-2.2515, 1.5882),
            'right_shoulder_yaw_joint': (-2.618, 2.618),
            'right_elbow_joint': (-1.0472, 2.0944),
            'right_wrist_roll_joint': (-1.97222, 1.97222),
            'right_wrist_pitch_joint': (-1.61443, 1.61443),
            'right_wrist_yaw_joint': (-1.61443, 1.61443),
        }
        
        # 为每个关节创建滑块 (垂直排列)
        y_offset = 0.5
        for i, (joint_name, (lower, upper)) in enumerate(joint_limits.items()):
            int_marker = InteractiveMarker()
            int_marker.header.frame_id = 'torso_link'
            int_marker.name = f'joint_slider_{joint_name}'
            int_marker.description = joint_name.replace('_joint', '').replace('_', ' ')
            int_marker.scale = 0.05
            
            # 位置 - 排列在左侧或右侧
            if 'left' in joint_name:
                int_marker.pose.position.x = -0.3
                int_marker.pose.position.y = 0.5
            else:
                int_marker.pose.position.x = -0.3
                int_marker.pose.position.y = -0.5
            int_marker.pose.position.z = 0.4 - (i % 7) * 0.08
            
            # 滑块控制 - 沿 X 轴移动表示关节角度
            slider_control = InteractiveMarkerControl()
            slider_control.name = 'slider'
            slider_control.orientation.w = 1.0
            slider_control.orientation.x = 1.0
            slider_control.interaction_mode = InteractiveMarkerControl.MOVE_AXIS
            
            # 小方块指示器
            box_marker = Marker()
            box_marker.type = Marker.CUBE
            box_marker.scale.x = 0.02
            box_marker.scale.y = 0.02
            box_marker.scale.z = 0.02
            box_marker.color.r = 0.5
            box_marker.color.g = 0.5
            box_marker.color.b = 1.0
            box_marker.color.a = 0.9
            slider_control.markers.append(box_marker)
            slider_control.always_visible = True
            
            int_marker.controls.append(slider_control)
            
            # 存储关节限制信息
            self.marker_server.insert(
                int_marker, 
                feedback_callback=lambda fb, jn=joint_name, lo=lower, up=upper: 
                    self._joint_slider_feedback(fb, jn, lo, up)
            )
    
    def _marker_feedback(self, feedback):
        """处理末端位置 Marker 的反馈"""
        marker_name = feedback.marker_name
        pose = feedback.pose
        
        self.get_logger().debug(
            f'{marker_name}: pos=({pose.position.x:.3f}, {pose.position.y:.3f}, {pose.position.z:.3f})')
        
        if self.use_ik and MOVEIT_AVAILABLE:
            # 使用 IK 求解
            # TODO: 实现 IK 求解
            pass
        else:
            # 简化模式: 直接映射位置到关节角度 (演示用)
            self._simple_ik(marker_name, pose)
    
    def _simple_ik(self, marker_name: str, pose: Pose):
        """简化的 IK 映射 (演示用，不是真正的 IK)"""
        # 这是一个非常简化的映射，仅用于演示
        # 真正的应用应该使用 MoveIt IK
        
        if 'left' in marker_name:
            joints = self.left_arm_joints
            sign = 1.0
        else:
            joints = self.right_arm_joints
            sign = -1.0
        
        # 简单的位置 -> 关节映射 (仅用于可视化验证)
        x, y, z = pose.position.x, pose.position.y, pose.position.z
        
        # shoulder_pitch: 前后 (x 方向)
        self.current_joints[joints[0]] = np.clip(-(x - 0.3) * 3.0, -1.5, 1.5)
        
        # shoulder_roll: 左右 (y 方向)
        self.current_joints[joints[1]] = np.clip((y - sign * 0.25) * 2.0 * sign, -1.5, 1.5)
        
        # shoulder_yaw: 保持中间
        # self.current_joints[joints[2]] = 0.0
        
        # elbow: 基于 z 高度
        self.current_joints[joints[3]] = np.clip(-z * 2.0, -1.0, 1.5)
    
    def _joint_slider_feedback(self, feedback, joint_name: str, lower: float, upper: float):
        """处理关节滑块的反馈"""
        # X 位置映射到关节角度
        x_pos = feedback.pose.position.x + 0.3  # 偏移回原点
        
        # 将 x 位置 (-0.2 到 0.2) 映射到关节角度范围
        normalized = (x_pos + 0.2) / 0.4  # 0 到 1
        normalized = np.clip(normalized, 0, 1)
        
        angle = lower + normalized * (upper - lower)
        self.current_joints[joint_name] = angle
        
        self.get_logger().debug(f'{joint_name}: {np.degrees(angle):.1f}°')
    
    def _joint_state_callback(self, msg: JointState):
        """更新当前关节状态"""
        for i, name in enumerate(msg.name):
            if name in self.current_joints and i < len(msg.position):
                # 只在没有主动控制时更新
                pass  # 保持用户控制的值
    
    def _publish_joint_commands(self):
        """发布关节指令"""
        msg = JointState()
        msg.header = Header()
        msg.header.stamp = self.get_clock().now().to_msg()
        
        for joint_name, angle in self.current_joints.items():
            msg.name.append(joint_name)
            msg.position.append(float(angle))
        
        self.joint_cmd_pub.publish(msg)


def main(args=None):
    rclpy.init(args=args)
    
    try:
        node = InteractiveArmController()
        rclpy.spin(node)
    except KeyboardInterrupt:
        pass
    finally:
        rclpy.shutdown()


if __name__ == '__main__':
    main()
