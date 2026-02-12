from launch import LaunchDescription
from launch.actions import ExecuteProcess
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

    # G1 Control ROS Bridge - Low-level motor control (小脑)
    g1_controlros_node = Node(
        package="g1_rosControl", 
        executable="g1_controlros",
        name="g1_controlros",
        output="screen",
    )

    # G1 Motion Executor - Task orchestration and execution (大脑)
    g1_motion_executor_node = Node(
        package="g1_rosControl",
        executable="g1_motion_executor",
        name="g1_motion_executor",
        output="screen",
        parameters=[
            moveit_config.robot_description,
            moveit_config.robot_description_semantic,
            moveit_config.robot_description_kinematics,
            # 加载executor配置
            PathJoinSubstitution([
                FindPackageShare("g1_rosControl"),
                "config",
                "g1_motion_executor_config.yaml"
            ]),
            # 加载planner配置
            PathJoinSubstitution([
                FindPackageShare("g1_rosControl"),
                "config",
                "g1_motion_planner_config.yaml"
            ]),
        ],
    )

    # Static transform: world -> pelvis (0.82m height for standing robot)
    # Note: Since floating_base_joint is commented out in URDF, pelvis is now the root link
    static_tf_node = Node(
        package="tf2_ros",
        executable="static_transform_publisher",
        name="world_to_pelvis_tf", 
        arguments=["0", "0", "0.82", "0", "0", "0", "world", "pelvis"],
        output="screen",
    )

    # Remote Gripper Controller (SSH到机器人启动gripper服务)
    # 使用sshpass自动输入密码（需要安装: sudo apt-get install sshpass）
    remote_gripper_service = ExecuteProcess(
        cmd=[
            'sshpass', '-p', '123',
            'ssh', '-o', 'StrictHostKeyChecking=no',
            '-o', 'UserKnownHostsFile=/dev/null',
            'unitree@192.168.123.164',
            'bash', '-c',
            'source ~/Documents/jinyou_code/jy_ws/install/setup.bash && ros2 launch gripper_controller gripper.launch.py'
        ],
        output='screen',
    )

    return LaunchDescription([
        static_tf_node,
        robot_state_publisher_node,
        move_group_node,
        rviz_node,
        g1_controlros_node,
        g1_motion_executor_node,  # 使用新的executor替代旧的controlmoveit
        remote_gripper_service,  # 远程启动gripper服务
    ])
