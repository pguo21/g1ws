"""
ROS2 launch file to start Gazebo and spawn the URDF model.
"""
from launch import LaunchDescription
from launch.actions import IncludeLaunchDescription, SetEnvironmentVariable
from launch_ros.actions import Node
from launch.launch_description_sources import PythonLaunchDescriptionSource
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

    gazebo_pkg_share = get_package_share_directory('gazebo_ros')
    gazebo_launch = os.path.join(gazebo_pkg_share, 'launch', 'gazebo.launch.py')
    
    # 设置 Gazebo 模型路径
    gazebo_model_path = SetEnvironmentVariable(
        name='GAZEBO_MODEL_PATH',
        value=pkg_share
    )

    return LaunchDescription([
        # 设置 Gazebo 模型路径
        gazebo_model_path,
        
        # Include Gazebo
        IncludeLaunchDescription(
            PythonLaunchDescriptionSource(gazebo_launch),
            launch_arguments={'verbose': 'true'}.items()
        ),

        # robot_state_publisher
        Node(
            package='robot_state_publisher',
            executable='robot_state_publisher',
            name='robot_state_publisher',
            output='screen',
            parameters=[{'robot_description': robot_desc}]
        ),

        # Spawn entity using spawn_entity.py from gazebo_ros
        Node(
            package='gazebo_ros',
            executable='spawn_entity.py',
            arguments=['-topic', 'robot_description', '-entity', 'AR4_SG1_assembly'],
            output='screen'
        )
    ])
