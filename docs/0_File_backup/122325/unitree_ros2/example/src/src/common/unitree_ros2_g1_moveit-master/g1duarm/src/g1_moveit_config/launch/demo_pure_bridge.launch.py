from launch import LaunchDescription
from launch.actions import DeclareLaunchArgument, IncludeLaunchDescription
from launch.conditions import IfCondition, UnlessCondition
from launch.substitutions import Command, FindExecutable, LaunchConfiguration, PathJoinSubstitution
from launch_ros.actions import Node
from launch_ros.substitutions import FindPackageShare
from launch.launch_description_sources import PythonLaunchDescriptionSource
from moveit_configs_utils import MoveItConfigsBuilder


def generate_launch_description():
    # Build MoveIt configuration
    moveit_config = MoveItConfigsBuilder("g1", package_name="g1_moveit_config").to_moveit_configs()

    # Get URDF via xacro
    robot_description_content = Command(
        [
            PathJoinSubstitution([FindExecutable(name="xacro")]),
            " ",
            PathJoinSubstitution([FindPackageShare("g1_moveit_config"), "config", "g1.urdf.xacro"]),
        ]
    )
    robot_description = {"robot_description": robot_description_content}

    # Robot state publisher
    robot_state_publisher_node = Node(
        package="robot_state_publisher",
        executable="robot_state_publisher",
        output="screen",
        parameters=[robot_description],
    )

    # Load trajectory execution config
    trajectory_execution_config = PathJoinSubstitution([
        FindPackageShare("g1_moveit_config"), 
        "config", 
        "trajectory_execution.yaml"
    ])
    
    # MoveIt move_group node
    move_group_node = Node(
        package="moveit_ros_move_group",
        executable="move_group",
        output="screen",
        parameters=[
            moveit_config.robot_description,
            moveit_config.robot_description_semantic,
            moveit_config.robot_description_kinematics,
            moveit_config.planning_pipelines,
            moveit_config.trajectory_execution,
            moveit_config.planning_scene_monitor,
        ],
    )

    # RViz
    rviz_config_file = PathJoinSubstitution([
        FindPackageShare("g1_moveit_config"), 
        "config", 
        "moveit.rviz"
    ])
    
    rviz_node = Node(
        package="rviz2",
        executable="rviz2",
        name="rviz2",
        output="log",
        arguments=["-d", rviz_config_file],
        parameters=[
            moveit_config.robot_description,
            moveit_config.robot_description_semantic,
            moveit_config.robot_description_kinematics,
        ],
    )

    # G1 MoveIt Bridge (replaces ros2_control)
    g1_bridge_node = Node(
        package="g1_rosControl", 
        executable="g1_moveit_bridge",
        name="g1_moveit_bridge",
        output="screen",
        parameters=[],
    )

    # Static transform from odom to pelvis (matching URDF floating_base_joint)
    # Height 1.0m matches typical standing G1 robot height
    static_tf_node = Node(
        package="tf2_ros",
        executable="static_transform_publisher",
        name="odom_to_pelvis_tf", 
        arguments=["0", "0", "1.0", "0", "0", "0", "odom", "pelvis"],
        output="screen",
    )

    return LaunchDescription([
        static_tf_node,
        robot_state_publisher_node,
        move_group_node,
        rviz_node,
        g1_bridge_node,
    ])