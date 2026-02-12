from launch import LaunchDescription
from launch_ros.actions import Node


def generate_launch_description():
    return LaunchDescription([
        # G1 Control Stage Node
        Node(
            package='g1_control_stag',
            executable='g1_control_stag',
            name='g1_control_stag',
            output='screen',
            parameters=[
                {'robot_base_frame': 'torso_link'},
            ]
        ),
    ])