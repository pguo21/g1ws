from launch import LaunchDescription
from launch_ros.actions import Node
from launch.substitutions import PathJoinSubstitution, Command, FindExecutable
from launch_ros.substitutions import FindPackageShare
from moveit_configs_utils import MoveItConfigsBuilder


def generate_launch_description():
    """
    启动G1抓取控制器（作为独立节点）
    
    使用方法：
    1. 先启动基础系统: ros2 launch g1_moveit_config demo_pure_bridge.launch.py
    2. 再启动此节点: ros2 launch g1_moveit_config grasp_controller.launch.py
    """

    # 使用 MoveItConfigsBuilder 加载完整配置
    moveit_config = MoveItConfigsBuilder("g1", package_name="g1_moveit_config").to_moveit_configs()

    # 加载抓取控制器参数
    grasp_params_file = PathJoinSubstitution([
        FindPackageShare("g1_moveit_config"),
        "config",
        "grasp_controller_params.yaml"
    ])

    # G1 Grasp Controller节点（需要完整的MoveIt配置）
    grasp_controller_node = Node(
        package="g1_rosControl",
        executable="g1_grasp_controller",
        name="g1_grasp_controller",
        output="screen",
        parameters=[
            moveit_config.robot_description,          # robot_description (URDF)
            moveit_config.robot_description_semantic, # robot_description_semantic (SRDF)
            moveit_config.robot_description_kinematics, # kinematics.yaml
            grasp_params_file,                        # 抓取控制器参数
        ],
        emulate_tty=True,  # 确保日志颜色正常显示
    )

    return LaunchDescription([
        grasp_controller_node,
    ])
