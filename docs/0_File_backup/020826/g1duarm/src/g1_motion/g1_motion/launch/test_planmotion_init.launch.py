"""
PlanMotion INIT 阶段测试 Launch 文件

启动 test_planmotion_init 节点，使用 g1_startup 的 MoveIt 配置

用法:
  ros2 launch g1_motion test_planmotion_init.launch.py

注意: 需要先在另一个终端启动 MoveIt:
  ros2 launch g1_startup g1_startup.launch.py use_executor:=false use_controlros:=false
"""

from launch import LaunchDescription
from launch_ros.actions import Node
from moveit_configs_utils import MoveItConfigsBuilder


def generate_launch_description():
    # 使用与 g1_startup 相同的配置源
    moveit_config = MoveItConfigsBuilder("g1", package_name="g1_startup").to_moveit_configs()

    return LaunchDescription([
        Node(
            package="g1_motion",
            executable="test_planmotion_init",
            name="planmotion_init_tester",
            output="screen",
            parameters=[
                # 传入 MoveIt 需要的模型和运动学参数
                moveit_config.robot_description,
                moveit_config.robot_description_semantic,
                moveit_config.robot_description_kinematics,
            ],
        )
    ])
