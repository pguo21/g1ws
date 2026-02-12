"""
简化的 Gazebo launch 文件
"""
from launch import LaunchDescription
from launch.actions import ExecuteProcess, SetEnvironmentVariable
from launch_ros.actions import Node
from ament_index_python.packages import get_package_share_directory
import os


def generate_launch_description():
    pkg_share = get_package_share_directory('AR4_SG1_assembly')
    urdf_path = os.path.join(pkg_share, 'urdf', 'AR4_SG1_assembly.urdf')

    # 读取URDF文件内容并移除XML声明
    with open(urdf_path, 'r') as urdf_file:
        robot_desc = urdf_file.read()
    
    # 移除XML声明以避免解析错误
    if robot_desc.startswith('<?xml'):
        robot_desc = '\n'.join(robot_desc.split('\n')[1:])
    
    # 设置 Gazebo 模型路径
    gazebo_model_path = SetEnvironmentVariable(
        name='GAZEBO_MODEL_PATH',
        value=pkg_share
    )

    return LaunchDescription([
        # 设置模型路径
        gazebo_model_path,
        
        # 启动 Gazebo 服务器
        ExecuteProcess(
            cmd=['gzserver', '--verbose', '-s', 'libgazebo_ros_factory.so'],
            output='screen'
        ),

        # 启动 Gazebo 客户端（GUI）
        ExecuteProcess(
            cmd=['gzclient'],
            output='screen'
        ),

        # robot_state_publisher
        Node(
            package='robot_state_publisher',
            executable='robot_state_publisher',
            name='robot_state_publisher',
            output='screen',
            parameters=[{'robot_description': robot_desc}]
        ),

        # Spawn entity
        Node(
            package='gazebo_ros',
            executable='spawn_entity.py',
            arguments=['-topic', 'robot_description', '-entity', 'AR4_SG1_assembly'],
            output='screen'
        )
    ])
