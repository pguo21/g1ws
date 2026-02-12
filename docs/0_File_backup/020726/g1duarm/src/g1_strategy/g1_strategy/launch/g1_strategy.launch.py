from launch import LaunchDescription
from launch_ros.actions import Node


def generate_launch_description():
    return LaunchDescription(
        [
            Node(
                package="g1_strategy",
                executable="g1_strategy_task",
                name="g1_strategy_task",
                output="screen",
            ),
            Node(
                package="g1_strategy",
                executable="g1_strategy_interface",
                name="g1_strategy_interface",
                output="screen",
            ),
        ]
    )
