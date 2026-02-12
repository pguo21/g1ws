from launch import LaunchDescription
from launch_ros.actions import Node
from launch.actions import ExecuteProcess
from moveit_configs_utils import MoveItConfigsBuilder

def generate_launch_description():
    # 使用与 g1_startup 相同的配置源，确保 kinematics.yaml 被正确加载
    moveit_config = MoveItConfigsBuilder("g1", package_name="g1_startup").to_moveit_configs()

    return LaunchDescription([
        Node(
            package="g1_motion",
            executable="test_ik_functions",
            name="ik_tester",
            output="screen",
            # 关键：添加 emulate_tty 以支持交互式输入
            emulate_tty=True,
            parameters=[
                # 关键：传入 MoveIt 需要的模型和运动学参数
                moveit_config.robot_description,
                moveit_config.robot_description_semantic,
                moveit_config.robot_description_kinematics,
            ],
        )
    ])
