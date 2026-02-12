#!/usr/bin/env python3
# -*- coding: utf-8 -*-

"""
G1机器人完整验证Pipeline启动文件

此launch文件会：
1. 启动MoveIt2完整环境（move_group, RViz, ros2_control等）
2. 延迟启动验证脚本
3. 确保所有节点在同一个ROS2上下文中运行，避免节点发现问题

作者: GitHub Copilot
日期: 2025-10-20
"""

import os
from launch import LaunchDescription
from launch.actions import DeclareLaunchArgument, RegisterEventHandler, TimerAction
from launch.event_handlers import OnProcessStart
from launch.substitutions import LaunchConfiguration, PathJoinSubstitution
from launch_ros.actions import Node
from launch_ros.substitutions import FindPackageShare
from launch.actions import IncludeLaunchDescription
from launch.launch_description_sources import PythonLaunchDescriptionSource
from ament_index_python.packages import get_package_share_directory


def generate_launch_description():
    
    # 获取 g1_moveit_config 包的路径
    g1_moveit_config_path = get_package_share_directory('g1_moveit_config')
    
    # 包含 MoveIt2 的 demo.launch.py
    moveit_demo_launch = IncludeLaunchDescription(
        PythonLaunchDescriptionSource([
            PathJoinSubstitution([
                FindPackageShare('g1_moveit_config'),
                'launch',
                'demo.launch.py'
            ])
        ])
    )
    
    # 验证器脚本路径
    validator_script = os.path.expanduser('~/g1ws/test_pipeline/g1_validator.py')
    
    # 延迟启动验证器（等待MoveIt2完全启动）
    validator_node = TimerAction(
        period=15.0,  # 等待15秒让MoveIt2完全启动
        actions=[
            Node(
                executable='python3',
                arguments=[validator_script],
                output='screen',
                name='g1_validator',
                # 确保在正确的环境中运行
                additional_env={'PYTHONUNBUFFERED': '1'}
            )
        ]
    )
    
    return LaunchDescription([
        moveit_demo_launch,
        validator_node,
    ])
