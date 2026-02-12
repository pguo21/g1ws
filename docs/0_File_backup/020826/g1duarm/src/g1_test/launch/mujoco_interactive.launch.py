"""
MuJoCo + RViz Interactive Control Launch File
==============================================
启动完整的验证环境:
1. robot_state_publisher - 发布 TF 变换
2. MuJoCo 仿真器 - 物理仿真
3. Interactive Marker 控制器 - RViz 交互控制
4. RViz - 可视化

使用方法:
  ros2 launch g1_test mujoco_interactive.launch.py

Author: G1 DuArm Team
Date: 2026-02-06
"""

import os
from launch import LaunchDescription
from launch.actions import DeclareLaunchArgument, ExecuteProcess
from launch.substitutions import LaunchConfiguration, Command
from launch_ros.actions import Node
from ament_index_python.packages import get_package_share_directory


def generate_launch_description():
    # 获取包路径
    g1_description_path = get_package_share_directory('g1_description')
    g1_motion_path = get_package_share_directory('g1_motion')
    g1_test_path = get_package_share_directory('g1_test')
    
    # URDF 文件路径
    urdf_file = os.path.join(g1_description_path, 'urdf', 'g1_body29_hand14.urdf')
    
    # 配置文件路径
    joint_config_file = os.path.join(g1_motion_path, 'config', 'g1_joint_config.yaml')
    
    # RViz 配置文件
    rviz_config_file = os.path.join(g1_test_path, 'config', 'mujoco_interactive.rviz')
    
    # 声明参数
    show_mujoco_viewer = DeclareLaunchArgument(
        'show_mujoco_viewer',
        default_value='true',
        description='Show MuJoCo visualization window'
    )
    
    use_ik = DeclareLaunchArgument(
        'use_ik',
        default_value='false',
        description='Use IK for end-effector control (requires MoveIt)'
    )
    
    # 读取 URDF
    with open(urdf_file, 'r') as f:
        robot_description = f.read()
    
    # Robot State Publisher
    robot_state_publisher = Node(
        package='robot_state_publisher',
        executable='robot_state_publisher',
        name='robot_state_publisher',
        parameters=[{
            'robot_description': robot_description,
            'publish_frequency': 50.0,
        }],
        output='screen'
    )
    
    # Static TF: world -> pelvis (固定机器人位置)
    static_tf_world = Node(
        package='tf2_ros',
        executable='static_transform_publisher',
        name='world_to_pelvis_tf',
        arguments=['0', '0', '0.82', '0', '0', '0', 'world', 'pelvis'],
        output='screen'
    )
    
    # MuJoCo 仿真节点
    mujoco_sim = Node(
        package='g1_test',
        executable='mujoco_sim_node',
        name='mujoco_sim_node',
        parameters=[{
            'urdf_path': urdf_file,
            'joint_config_path': joint_config_file,
            'show_viewer': LaunchConfiguration('show_mujoco_viewer'),
            'sim_rate': 100.0,
        }],
        output='screen'
    )
    
    # Interactive Marker 控制节点
    interactive_controller = Node(
        package='g1_test',
        executable='interactive_arm_controller',
        name='interactive_arm_controller',
        parameters=[{
            'joint_config_path': joint_config_file,
            'use_ik': LaunchConfiguration('use_ik'),
            'marker_scale': 0.06,
        }],
        output='screen'
    )
    
    # RViz
    rviz = Node(
        package='rviz2',
        executable='rviz2',
        name='rviz2',
        arguments=['-d', rviz_config_file] if os.path.exists(rviz_config_file) else [],
        output='screen'
    )
    
    return LaunchDescription([
        show_mujoco_viewer,
        use_ik,
        static_tf_world,
        robot_state_publisher,
        mujoco_sim,
        interactive_controller,
        rviz,
    ])
