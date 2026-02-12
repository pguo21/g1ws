"""
G1 IK Experiments Launch File
==============================

启动 MoveIt 基础设施 + 实验节点

Usage:
  # 只启动基础设施 (然后手动运行实验)
  ros2 launch g1_exp g1_exp.launch.py
  
  # 启动基础设施 + 实验 A
  ros2 launch g1_exp g1_exp.launch.py experiment:=a
  
  # 启动基础设施 + 实验 B
  ros2 launch g1_exp g1_exp.launch.py experiment:=b
  
  # 启动基础设施 + 实验 C
  ros2 launch g1_exp g1_exp.launch.py experiment:=c
"""

from launch import LaunchDescription
from launch.actions import DeclareLaunchArgument, TimerAction, LogInfo
from launch.conditions import IfCondition
from launch.substitutions import (
    LaunchConfiguration, 
    PathJoinSubstitution,
    PythonExpression,
)
from launch_ros.actions import Node
from launch_ros.substitutions import FindPackageShare
from moveit_configs_utils import MoveItConfigsBuilder


def generate_launch_description():
    # =========================================================================
    # Launch Arguments
    # =========================================================================
    use_rviz_arg = DeclareLaunchArgument(
        "use_rviz",
        default_value="true",
        description="Launch RViz2 visualization",
    )
    
    arm_side_arg = DeclareLaunchArgument(
        "arm_side",
        default_value="left",
        choices=["left", "right"],
        description="Arm to test: left or right",
    )
    
    experiment_arg = DeclareLaunchArgument(
        "experiment",
        default_value="none",
        choices=["none", "a", "b", "c"],
        description="Which experiment to run: a, b, c, or none (just infrastructure)",
    )
    
    output_dir_arg = DeclareLaunchArgument(
        "output_dir",
        default_value="/tmp/g1_ik_experiments",
        description="Directory for CSV output",
    )
    
    # Launch configurations
    use_rviz = LaunchConfiguration("use_rviz")
    arm_side = LaunchConfiguration("arm_side")
    experiment = LaunchConfiguration("experiment")
    output_dir = LaunchConfiguration("output_dir")
    
    # =========================================================================
    # MoveIt Configuration
    # =========================================================================
    moveit_config = (
        MoveItConfigsBuilder("g1", package_name="g1_startup")
        .pilz_cartesian_limits()
        .to_moveit_configs()
    )
    
    # =========================================================================
    # Paths
    # =========================================================================
    g1_startup_pkg = FindPackageShare("g1_startup")
    
    rviz_config = PathJoinSubstitution([
        g1_startup_pkg, "config", "moveit.rviz"
    ])
    
    # =========================================================================
    # 基础设施节点
    # =========================================================================
    
    # Static TF: world -> pelvis
    static_tf_node = Node(
        package="tf2_ros",
        executable="static_transform_publisher",
        name="world_to_pelvis_tf",
        arguments=["0", "0", "0.82", "0", "0", "0", "world", "pelvis"],
        output="screen",
    )
    
    # Robot State Publisher
    robot_state_publisher_node = Node(
        package="robot_state_publisher",
        executable="robot_state_publisher",
        name="robot_state_publisher",
        output="screen",
        parameters=[moveit_config.robot_description],
    )
    
    # MoveIt move_group
    move_group_node = Node(
        package="moveit_ros_move_group",
        executable="move_group",
        name="move_group",
        output="screen",
        parameters=[
            moveit_config.robot_description,
            moveit_config.robot_description_semantic,
            moveit_config.robot_description_kinematics,
            moveit_config.planning_pipelines,
            moveit_config.trajectory_execution,
            moveit_config.planning_scene_monitor,
            moveit_config.joint_limits,
            moveit_config.pilz_cartesian_limits,
            {
                "publish_robot_description_semantic": True,
                "publish_planning_scene": True,
                "publish_geometry_updates": True,
                "publish_state_updates": True,
                "publish_transforms_updates": True,
            },
        ],
    )
    
    # RViz2
    rviz_node = Node(
        condition=IfCondition(use_rviz),
        package="rviz2",
        executable="rviz2",
        name="rviz2",
        output="screen",
        arguments=["-d", rviz_config],
        parameters=[
            moveit_config.robot_description,
            moveit_config.robot_description_semantic,
            moveit_config.robot_description_kinematics,
        ],
    )
    
    # =========================================================================
    # 实验节点 (延迟启动，等待 MoveIt 初始化)
    # =========================================================================
    
    # Experiment A: Linearity Validation
    experiment_a_node = Node(
        condition=IfCondition(PythonExpression(["'", experiment, "' == 'a'"])),
        package="g1_exp",
        executable="experiment_a_linearity",
        name="experiment_a_linearity",
        output="screen",
        parameters=[
            moveit_config.robot_description,
            moveit_config.robot_description_semantic,
            moveit_config.robot_description_kinematics,
            {"arm_side": arm_side},
            {"output_dir": output_dir},
            {"num_random_seeds": 500},
            {"num_test_poses": 5},
        ],
    )
    
    # Experiment B: Guidance Quality
    experiment_b_node = Node(
        condition=IfCondition(PythonExpression(["'", experiment, "' == 'b'"])),
        package="g1_exp",
        executable="experiment_b_guidance",
        name="experiment_b_guidance",
        output="screen",
        parameters=[
            moveit_config.robot_description,
            moveit_config.robot_description_semantic,
            moveit_config.robot_description_kinematics,
            {"arm_side": arm_side},
            {"output_dir": output_dir},
            {"num_psi_samples": 20},
            {"num_random_seeds": 20},
            {"num_test_poses": 5},
        ],
    )
    
    # Experiment C: E2E Performance
    experiment_c_node = Node(
        condition=IfCondition(PythonExpression(["'", experiment, "' == 'c'"])),
        package="g1_exp",
        executable="experiment_c_e2e",
        name="experiment_c_e2e",
        output="screen",
        parameters=[
            moveit_config.robot_description,
            moveit_config.robot_description_semantic,
            moveit_config.robot_description_kinematics,
            {"arm_side": arm_side},
            {"output_dir": output_dir},
            {"trajectory_points": 100},
            {"num_seeds_geometric": 20},
            {"num_seeds_random": 20},
        ],
    )
    
    # =========================================================================
    # 启动日志
    # =========================================================================
    startup_log = LogInfo(
        msg=[
            "\n",
            "=" * 60, "\n",
            "  G1 IK Experiments Launch\n",
            "=" * 60, "\n",
            "  Arm side: ", arm_side, "\n",
            "  Experiment: ", experiment, "\n",
            "  Output dir: ", output_dir, "\n",
            "  Use RViz: ", use_rviz, "\n",
            "=" * 60, "\n",
            "  Manual run after infrastructure:\n",
            "    ros2 run g1_exp experiment_a_linearity\n",
            "    ros2 run g1_exp experiment_b_guidance\n",
            "    ros2 run g1_exp experiment_c_e2e\n",
            "=" * 60, "\n",
        ]
    )
    
    # =========================================================================
    # Launch Description
    # =========================================================================
    return LaunchDescription([
        # Arguments
        use_rviz_arg,
        arm_side_arg,
        experiment_arg,
        output_dir_arg,
        
        # Startup log
        startup_log,
        
        # Infrastructure
        static_tf_node,
        robot_state_publisher_node,
        move_group_node,
        rviz_node,
        
        # Experiments (delayed start)
        TimerAction(
            period=5.0,
            actions=[experiment_a_node, experiment_b_node, experiment_c_node],
        ),
    ])
