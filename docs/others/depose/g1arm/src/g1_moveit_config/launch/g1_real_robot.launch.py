#!/usr/bin/env python3
"""
G1 Real Robot Launch File
完整启动 MoveIt2 + ros2_control + 真实机器人硬件接口

使用方法:
  ros2 launch g1_moveit_config g1_real_robot.launch.py

前提条件:
  1. Unitree SDK 必须运行并发布 /lowstate 话题
  2. 已 source ws_moveit 和 g1arm 工作空间
"""

from launch import LaunchDescription
from launch.actions import DeclareLaunchArgument, OpaqueFunction, RegisterEventHandler, TimerAction
from launch.substitutions import LaunchConfiguration, Command, FindExecutable, PathJoinSubstitution
from launch.conditions import IfCondition
from launch.event_handlers import OnProcessExit, OnProcessStart
from launch_ros.actions import Node
from launch_ros.substitutions import FindPackageShare
from launch_ros.parameter_descriptions import ParameterValue
from moveit_configs_utils import MoveItConfigsBuilder


def generate_launch_description():
    declared_arguments = []
    declared_arguments.append(
        DeclareLaunchArgument(
            "use_rviz",
            default_value="true",
            description="启动 RViz 可视化",
        )
    )
    declared_arguments.append(
        DeclareLaunchArgument(
            "log_level",
            default_value="info",
            description="日志级别: debug, info, warn, error",
        )
    )

    return LaunchDescription(
        declared_arguments + [OpaqueFunction(function=launch_setup)]
    )


def launch_setup(context, *args, **kwargs):
    use_rviz = LaunchConfiguration("use_rviz")
    log_level = LaunchConfiguration("log_level")

    # ========== 1. 机器人描述 (URDF) ==========
    robot_description_content = Command(
        [
            PathJoinSubstitution([FindExecutable(name="xacro")]),
            " ",
            PathJoinSubstitution(
                [FindPackageShare("g1_moveit_config"), "config", "g1.urdf.xacro"]
            ),
        ]
    )
    robot_description = {
        "robot_description": ParameterValue(robot_description_content, value_type=str)
    }

    # ========== 2. MoveIt 配置 ==========
    moveit_config = (
        MoveItConfigsBuilder("g1", package_name="g1_moveit_config")
        .robot_description(file_path="config/g1.urdf.xacro")
        .robot_description_semantic(file_path="config/g1.srdf")
        .trajectory_execution(file_path="config/moveit_controllers.yaml")
        .planning_pipelines(pipelines=["ompl"])
        .to_moveit_configs()
    )

    # 控制器配置
    ros2_controllers_yaml = PathJoinSubstitution(
        [FindPackageShare("g1_moveit_config"), "config", "ros2_controllers.yaml"]
    )

    # ========== 3. Robot State Publisher ==========
    robot_state_publisher = Node(
        package="robot_state_publisher",
        executable="robot_state_publisher",
        name="robot_state_publisher",
        output="screen",
        parameters=[robot_description],
    )

    # ========== 4. ros2_control 硬件接口 ==========
    ros2_control_node = Node(
        package="controller_manager",
        executable="ros2_control_node",
        parameters=[robot_description, ros2_controllers_yaml],
        output="screen",
        arguments=["--ros-args", "--log-level", log_level],
    )

    # ========== 5. 控制器 Spawners ==========
    joint_state_broadcaster_spawner = Node(
        package="controller_manager",
        executable="spawner",
        arguments=[
            "joint_state_broadcaster",
            "--controller-manager", "/controller_manager",
        ],
        output="screen",
    )

    dual_arm_controller_spawner = Node(
        package="controller_manager",
        executable="spawner",
        arguments=[
            "dual_arm_controller",
            "--controller-manager", "/controller_manager",
        ],
        output="screen",
    )

    # ========== 6. MoveIt Move Group ==========
    move_group_node = Node(
        package="moveit_ros_move_group",
        executable="move_group",
        output="screen",
        parameters=[
            moveit_config.to_dict(),
            {"use_sim_time": False},
        ],
        arguments=["--ros-args", "--log-level", log_level],
    )

    # ========== 7. RViz ==========
    rviz_config_file = PathJoinSubstitution(
        [FindPackageShare("g1_moveit_config"), "config", "moveit.rviz"]
    )
    
    # 使用 env 前缀设置环境变量来避免 Snap 库冲突
    rviz_node = Node(
        package="rviz2",
        executable="rviz2",
        name="rviz2",
        output="screen",
        arguments=["-d", rviz_config_file],
        parameters=[
            moveit_config.robot_description,
            moveit_config.robot_description_semantic,
            moveit_config.robot_description_kinematics,
            moveit_config.planning_pipelines,
        ],
        prefix="env LD_LIBRARY_PATH=/lib/x86_64-linux-gnu:/usr/lib/x86_64-linux-gnu:/opt/ros/humble/lib QT_QPA_PLATFORM=xcb",
        condition=IfCondition(use_rviz),
    )

    # ========== 8. 静态 TF: odom → pelvis ==========
    # 如果 Unitree SDK 或 odom_translator 已发布此 TF，可以注释掉
    static_tf_odom_pelvis = Node(
        package="tf2_ros",
        executable="static_transform_publisher",
        name="static_tf_odom_pelvis",
        arguments=["0", "0", "0", "0", "0", "0", "odom", "pelvis"],
        output="log",
    )

    # ========== 9. 手部/腿部/腰部关节发布器 (dummy) ==========
    # G1 手部/腿部/腰部关节不在 ros2_control 中，需要发布假数据避免碰撞检测失败
    dummy_joint_publisher = Node(
        package="g1_control_py",
        executable="dummy_joint_state_publisher",
        name="dummy_joint_state_publisher",
        output="log",
    )

    # ========== 延迟启动控制器 spawners ==========
    # 等待 ros2_control_node 启动 2 秒后再加载控制器
    delay_joint_state_broadcaster_spawner = TimerAction(
        period=2.0,
        actions=[joint_state_broadcaster_spawner],
    )

    delay_dual_arm_controller_spawner = RegisterEventHandler(
        event_handler=OnProcessExit(
            target_action=joint_state_broadcaster_spawner,
            on_exit=[dual_arm_controller_spawner],
        )
    )

    # ========== 节点启动顺序 ==========
    nodes_to_start = [
        robot_state_publisher,
        ros2_control_node,
        delay_joint_state_broadcaster_spawner,  # 延迟 2 秒启动
        delay_dual_arm_controller_spawner,       # 等待 joint_state_broadcaster 成功后启动
        move_group_node,
        rviz_node,
        static_tf_odom_pelvis,
        dummy_joint_publisher,  # 发布腿部/腰部/手部假关节状态
    ]

    return nodes_to_start
