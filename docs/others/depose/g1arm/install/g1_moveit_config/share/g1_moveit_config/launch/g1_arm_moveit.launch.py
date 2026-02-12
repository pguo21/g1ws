# g1_arm_moveit.launch.py
# Author: GitHub Copilot
# Description: Streamlined MoveIt2 launch file for G1 Arm.

from launch import LaunchDescription
from launch.actions import DeclareLaunchArgument, OpaqueFunction
from launch.substitutions import LaunchConfiguration, PathJoinSubstitution
from launch.conditions import IfCondition
from launch_ros.actions import Node
from launch_ros.substitutions import FindPackageShare
from moveit_configs_utils import MoveItConfigsBuilder

def generate_launch_description():
    # Declare arguments
    declared_arguments = []
    declared_arguments.append(
        DeclareLaunchArgument(
            "use_rviz",
            default_value="true",
            description="Launch RViz?",
        )
    )

    # Using OpaqueFunction to handle context-dependent logic
    return LaunchDescription(
        declared_arguments + [OpaqueFunction(function=launch_setup)]
    )

def launch_setup(context, *args, **kwargs):
    # Initialize MoveItConfigsBuilder
    moveit_config = (
        MoveItConfigsBuilder("g1", package_name="g1_moveit_config")
        .robot_description(
            file_path="config/g1.urdf.xacro",
        )
        .robot_description_semantic(file_path="config/g1.srdf")
        .trajectory_execution(file_path="config/moveit_controllers.yaml")
        .ros2_controllers(file_path="config/ros2_controllers.yaml")
        .to_moveit_configs()
    )

    # 1. Robot State Publisher (rsp.launch.py)
    robot_state_publisher_node = Node(
        package="robot_state_publisher",
        executable="robot_state_publisher",
        name="robot_state_publisher",
        output="screen",
        parameters=[moveit_config.robot_description],
    )

    # 2. ros2_control_node (ros2_control.launch.py)
    ros2_control_node = Node(
        package="controller_manager",
        executable="ros2_control_node",
        parameters=[
            moveit_config.robot_description,
            moveit_config.ros2_controllers,
        ],
        output="screen",
    )

    # 3. Controller Spawners (spawn_controllers.launch.py)
    controller_spawners = [
        Node(
            package="controller_manager",
            executable="spawner",
            arguments=[controller, "-c", "/controller_manager"],
        )
        for controller in ["joint_state_broadcaster", "dual_arm_controller"]
    ]

    # 4. MoveGroup (move_group.launch.py)
    move_group_node = Node(
        package="moveit_ros_move_group",
        executable="move_group",
        output="screen",
        parameters=[
            moveit_config.to_dict(),
            {"use_sim_time": False},
        ],
        arguments=["--ros-args", "--log-level", "info"],
    )

    # 5. RViz (moveit_rviz.launch.py)
    rviz_node = Node(
        package="rviz2",
        executable="rviz2",
        name="rviz2",
        output="log",
        arguments=[
            "-d",
            PathJoinSubstitution(
                [FindPackageShare("g1_moveit_config"), "config", "moveit.rviz"]
            ),
        ],
        parameters=[
            moveit_config.robot_description,
            moveit_config.robot_description_semantic,
            moveit_config.robot_description_kinematics,
            moveit_config.planning_pipelines,
        ],
        condition=IfCondition(LaunchConfiguration("use_rviz")),
    )
    
    # 6. Static TF Publisher (odom -> pelvis)
    # This is required to fix the "odom" frame not found error
    static_tf_publisher = Node(
        package='tf2_ros',
        executable='static_transform_publisher',
        name='static_transform_publisher',
        output='log',
        arguments=['0.0', '0.0', '0.0', '0.0', '0.0', '0.0', 'odom', 'pelvis'],
    )

    nodes_to_start = [
        robot_state_publisher_node,
        ros2_control_node,
        move_group_node,
        rviz_node,
        static_tf_publisher,
    ] + controller_spawners

    return nodes_to_start
