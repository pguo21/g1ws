from launch import LaunchDescription
from launch.substitutions import Command, FindExecutable, PathJoinSubstitution
from launch_ros.actions import Node
from launch_ros.substitutions import FindPackageShare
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

    # Load MoveIt planning parameters
    moveit_planning_config = PathJoinSubstitution([
        FindPackageShare("g1_moveit_config"),
        "config",
        "moveit_planning.yaml"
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
            {
                "publish_robot_description_semantic": True,
                "publish_planning_scene": True,
                "publish_geometry_updates": True,
                "publish_state_updates": True,
                "publish_transforms_updates": True,
                "monitor_dynamics": False,
            }
        ],
    )

    # RViz visualization
    rviz_config_file = PathJoinSubstitution([
        FindPackageShare("g1_moveit_config"), 
        "config", 
        "moveit.rviz"
    ])
    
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
        ],
    )

    # G1 Control ROS Bridge - Low-level motor control
    g1_controlros_node = Node(
        package="g1_rosControl", 
        executable="g1_controlros",
        name="g1_controlros",
        output="screen",
    )

    # G1 MoveIt Control Bridge - Planning and trajectory execution
    g1_controlmoveit_node = Node(
        package="g1_rosControl",
        executable="g1_controlmoveit",
        name="g1_controlmoveit",
        output="screen",
        parameters=[
            moveit_config.robot_description,
            moveit_config.robot_description_semantic,
            moveit_config.robot_description_kinematics,
            moveit_planning_config,
        ],
    )

    # Static transform: odom -> pelvis (1.0m height for standing robot)
    static_tf_node = Node(
        package="tf2_ros",
        executable="static_transform_publisher",
        name="odom_to_pelvis_tf", 
        arguments=["0", "0", "0.82", "0", "0", "0", "odom", "pelvis"],
        output="screen",
    )

    return LaunchDescription([
        static_tf_node,
        robot_state_publisher_node,
        move_group_node,
        rviz_node,
        g1_controlros_node,
        g1_controlmoveit_node,
    ])
