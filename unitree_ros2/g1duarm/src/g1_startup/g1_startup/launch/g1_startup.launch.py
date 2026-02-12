"""
G1 Startup Launch File
=======================
MoveIt 基础设施层，负责启动所有节点

节点层级:
1. 基础设施: static_tf, robot_state_publisher, move_group
2. 底层控制: g1_motion_controlros (Controlros - 轨迹执行层)
3. 中层规划: g1_motion_executor (Executor - 轨迹规划层)
4. 高层任务: g1_strategy_task (Task - 任务决策层)
5. 智能决策: g1_strategy_interface (Interface - 智能决策层)

Usage:
  ros2 launch g1_startup g1_startup.launch.py
  ros2 launch g1_startup g1_startup.launch.py use_rviz:=false
  ros2 launch g1_startup g1_startup.launch.py control_mode:=HC_MODE
  ros2 launch g1_startup g1_startup.launch.py use_gripper:=true
"""

from launch import LaunchDescription
from launch.actions import (
    DeclareLaunchArgument,
    ExecuteProcess,
    LogInfo,
    TimerAction,
)
from launch.conditions import IfCondition
from launch.substitutions import (
    LaunchConfiguration,
    PathJoinSubstitution,
    OrSubstitution,
)
from launch_ros.actions import Node
from launch_ros.substitutions import FindPackageShare
from moveit_configs_utils import MoveItConfigsBuilder


def generate_launch_description():
    # =========================================================================
    # Launch Arguments
    # =========================================================================
    use_sim_time_arg = DeclareLaunchArgument(
        "use_sim_time",
        default_value="false",
        description="Use simulation time if true",
    )
    
    use_rviz_arg = DeclareLaunchArgument(
        "use_rviz",
        default_value="true",
        description="Launch RViz2 visualization",
    )
    
    control_mode_arg = DeclareLaunchArgument(
        "control_mode",
        default_value="HC_MODE",
        choices=["LC_MODE", "HC_MODE"],
        description="Control mode: LC_MODE (full body) or HC_MODE (arm only with high-level)",
    )
    
    use_gripper_arg = DeclareLaunchArgument(
        "use_gripper",
        default_value="false",
        description="Launch remote gripper service via SSH",
    )
    
    use_strategy_arg = DeclareLaunchArgument(
        "use_strategy",
        default_value="false",
        description="Launch g1_strategy_task node (can run separately: ros2 run g1_strategy g1_strategy_task)",
    )
    
    use_task_arg = DeclareLaunchArgument(
        "use_task",
        default_value="false",
        description="Alias for use_strategy - Launch g1_strategy_task node",
    )
    
    use_interface_arg = DeclareLaunchArgument(
        "use_interface",
        default_value="false",
        description="Launch g1_strategy_interface node (requires stdin, recommend running separately)",
    )
    
    use_executor_arg = DeclareLaunchArgument(
        "use_executor",
        default_value="true",
        description="Launch g1_motion_executor node",
    )
    
    use_controlros_arg = DeclareLaunchArgument(
        "use_controlros",
        default_value="true",
        description="Launch g1_motion_controlros node",
    )
    
    ik_solve_mode_arg = DeclareLaunchArgument(
        "ik_solve_mode",
        default_value="full",
        description="IK solve mode: 'full' (solveOneIK, 40 seeds + cost + Top-N) or 'simple' (TRAC-IK direct, 1 seed per variant)",
    )
    
    # Launch configurations
    use_sim_time = LaunchConfiguration("use_sim_time")
    use_rviz = LaunchConfiguration("use_rviz")
    control_mode = LaunchConfiguration("control_mode")
    use_gripper = LaunchConfiguration("use_gripper")
    use_strategy = LaunchConfiguration("use_strategy")
    use_task = LaunchConfiguration("use_task")
    use_interface = LaunchConfiguration("use_interface")
    use_executor = LaunchConfiguration("use_executor")
    use_controlros = LaunchConfiguration("use_controlros")
    ik_solve_mode = LaunchConfiguration("ik_solve_mode")
    
    # =========================================================================
    # MoveIt Configuration (使用 MoveItConfigsBuilder)
    # =========================================================================
    # 注意: pilz_cartesian_limits() 需要显式调用才能加载 PILZ LIN 的笛卡尔限制参数
    moveit_config = (
        MoveItConfigsBuilder("g1", package_name="g1_startup")
        .pilz_cartesian_limits()  # 加载 pilz_cartesian_limits.yaml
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
    # 1. 基础设施节点
    # =========================================================================
    
    # Static TF: world -> pelvis (机器人站立高度 0.82m)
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
        parameters=[
            moveit_config.robot_description,
            {"use_sim_time": use_sim_time},
        ],
    )
    
    # MoveIt move_group Node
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
            moveit_config.joint_limits,            # joint_limits.yaml (速度/加速度限制)
            moveit_config.pilz_cartesian_limits,   # pilz_cartesian_limits.yaml (PILZ LIN 笛卡尔限制)
            {
                "publish_robot_description_semantic": True,
                "publish_planning_scene": True,
                "publish_geometry_updates": True,
                "publish_state_updates": True,
                "publish_transforms_updates": True,
                "monitor_dynamics": False,
                "use_sim_time": use_sim_time,
            },
        ],
    )
    
    # RViz2 (conditional)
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
            {"use_sim_time": use_sim_time},
        ],
    )
    
    # =========================================================================
    # 2. 底层-轨迹执行层 (Controlros)
    # =========================================================================
    g1_motion_controlros_node = Node(
        condition=IfCondition(use_controlros),
        package="g1_motion",
        executable="g1_motion_controlros",
        name="g1_motion_controlros",
        output="screen",
        arguments=["--ros-args", "-p", ["control_mode:=", control_mode]],
        parameters=[
            {"use_sim_time": use_sim_time},
        ],
    )
    
    # =========================================================================
    # 3. 底层-轨迹规划层 (Executor)
    # =========================================================================
    g1_motion_executor_node = Node(
        condition=IfCondition(use_executor),
        package="g1_motion",
        executable="g1_motion_executor",
        name="g1_motion_executor",
        output="screen",
        parameters=[
            moveit_config.robot_description,
            moveit_config.robot_description_semantic,
            moveit_config.robot_description_kinematics,
            moveit_config.joint_limits,            # V3.1: 加载 joint_limits.yaml 供 IK 求解器使用
            {"use_sim_time": use_sim_time},
            {"ik_solve_mode": ik_solve_mode},      # V4.0: 'full' or 'simple'
        ],
    )
    
    # =========================================================================
    # 4. 高层-任务决策层 (Task)
    # =========================================================================
    # 支持两种参数: use_strategy 或 use_task (任一为 true 即启动)
    # 默认不启动，需要时: ros2 launch ... use_task:=true
    # 或单独运行: ros2 run g1_strategy g1_strategy_task
    g1_strategy_task_node = Node(
        condition=IfCondition(OrSubstitution(use_strategy, use_task)),
        package="g1_strategy",
        executable="g1_strategy_task",
        name="g1_strategy_task",
        output="screen",
        parameters=[
            {"use_sim_time": use_sim_time},
        ],
    )
    
    # =========================================================================
    # 5. 高层-智能决策层 (Interface)
    # =========================================================================
    # 注意: Interface 需要 stdin 输入，通过 launch 启动时输入不可用
    # 建议单独运行: ros2 run g1_strategy g1_strategy_interface
    g1_strategy_interface_node = Node(
        condition=IfCondition(use_interface),
        package="g1_strategy",
        executable="g1_strategy_interface",
        name="g1_strategy_interface",
        output="screen",
        parameters=[
            {"use_sim_time": use_sim_time},
        ],
    )
    
    # =========================================================================
    # 6. 远程夹爪服务 (已禁用 - 改为本地服务调用)
    # =========================================================================
    # 注意: Gripper 控制现在通过 /set_gripper 服务调用
    # 不再需要 SSH 远程启动 gripper_controller
    # 如需启用远程 SSH 方式，取消注释以下代码
    # remote_gripper_service = ExecuteProcess(
    #     condition=IfCondition(use_gripper),
    #     cmd=[
    #         "sshpass", "-p", "123",
    #         "ssh", "-o", "StrictHostKeyChecking=no",
    #         "-o", "UserKnownHostsFile=/dev/null",
    #         "unitree@192.168.123.164",
    #         "bash", "-c",
    #         "source /opt/ros/foxy/setup.bash && "
    #         "source ~/Documents/jinyou_code/jy_ws/install/setup.bash && "
    #         "ros2 launch gripper_controller gripper.launch.py"
    #     ],
    #     output="screen",
    # )
    
    # =========================================================================
    # 启动日志
    # =========================================================================
    startup_log = LogInfo(
        msg=[
            "\n",
            "=" * 60, "\n",
            "  G1 DuArm System Startup\n",
            "=" * 60, "\n",
            "  Control Mode: ", control_mode, "\n",
            "  Use RViz: ", use_rviz, "\n",
            "  Use Task: ", use_task, " (or use_strategy: ", use_strategy, ")\n",
            "  Use Interface: ", use_interface, "\n",
            "  Use Executor: ", use_executor, "\n",
            "  Use Controlros: ", use_controlros, "\n",
            "  Use Gripper: ", use_gripper, "\n",
            "  IK Solve Mode: ", ik_solve_mode, "\n",
            "=" * 60, "\n",
            "  Note: Task and Interface default OFF, run separately:\n",
            "    ros2 run g1_strategy g1_strategy_task\n",
            "    ros2 run g1_strategy g1_strategy_interface\n",
            "  Or launch with: use_task:=true use_interface:=true\n",
            "=" * 60, "\n",
        ]
    )
    
    # =========================================================================
    # Launch Description
    # =========================================================================
    return LaunchDescription([
        # Arguments
        use_sim_time_arg,
        use_rviz_arg,
        control_mode_arg,
        use_gripper_arg,
        use_strategy_arg,
        use_task_arg,
        use_interface_arg,
        use_executor_arg,
        use_controlros_arg,
        ik_solve_mode_arg,
        
        # Startup log
        startup_log,
        
        # 1. 基础设施 (立即启动)
        static_tf_node,
        robot_state_publisher_node,
        move_group_node,
        rviz_node,
        
        # 2. 底层控制 (等待 move_group 初始化)
        TimerAction(
            period=2.0,
            actions=[g1_motion_controlros_node],
        ),
        
        # 3. 中层规划 (等待 controlros 初始化)
        TimerAction(
            period=5.0,
            actions=[g1_motion_executor_node],
        ),
        
        # 4. 高层任务 (等待 executor 初始化)
        TimerAction(
            period=8.0,
            actions=[g1_strategy_task_node],
        ),
        
        # 5. 高层决策接口 (可选，需要stdin)
        TimerAction(
            period=8.0,
            actions=[g1_strategy_interface_node],
        ),
        
        # 6. 远程夹爪服务 (已禁用 - 改为本地服务调用)
        # remote_gripper_service,
    ])
