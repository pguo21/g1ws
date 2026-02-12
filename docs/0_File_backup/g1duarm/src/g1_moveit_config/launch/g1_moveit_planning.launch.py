from launch import LaunchDescription
from launch.actions import ExecuteProcess, DeclareLaunchArgument
from launch.substitutions import Command, FindExecutable, PathJoinSubstitution, LaunchConfiguration
from launch_ros.actions import Node
from launch_ros.substitutions import FindPackageShare
from moveit_configs_utils import MoveItConfigsBuilder


def generate_launch_description():
    # Declare arguments
    network_interface_arg = DeclareLaunchArgument(
        "network_interface",
        default_value="eth0",
        description="Network interface for DDS communication (e.g., eth0, enp3s0)"
    )
    network_interface = LaunchConfiguration("network_interface")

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

    # ========== 机器人底层控制节点 (小脑) ==========
    # G1 Control ROS Bridge - 底层电机控制
    #   - 职责：接收轨迹 → 插值 → 发布 LowCmd 到电机
    #   - Action Server：/left_arm_controller, /right_arm_controller
    #   - 发布：/joint_states, /locked_joint_states (命令目标)
    #   - 内部状态机：HOME_MODE → PRE_GRASP_MODE ⇄ PLAN_MODE
    g1_controlros_node = Node(
        package="g1_rosControl", 
        executable="g1_controlros",
        name="g1_controlros",
        output="screen",
        remappings=[
            # 将默认的 'lowcmd' 重映射为专用话题 '/arm_cmd_raw'
            # 这样它就不会直接发给机器人，而是发给我们的 Bridge 节点
            ('lowcmd', '/arm_cmd_raw'),
        ]
    )

    # ========== DDS Bridge & Stabilizer Node ==========
    # G1 Bridge Node - 连接 ROS2 与 DDS，并稳定身体
    #   - 职责：
    #     1. 监听 /arm_cmd_raw，转发到 DDS rt/arm_sdk (仅手臂)
    #     2. 监听 DDS rt/lowstate，转发到 ROS /lowstate
    #     3. 启动时调用 LocoClient 稳定身体 (BalanceStand)
    g1_bridge_node = Node(
        package="g1_control_stag",
        executable="g1_bridge_node",
        name="g1_bridge_node",
        output="screen",
        parameters=[
            {'network_interface': network_interface}
        ]
    )

    # ========== 任务编排与规划节点 (大脑) ==========
    # G1 Motion Executor - 任务编排与执行模块
    #   - 职责：
    #     1. 调用 G1MotionPlanner 获取轨迹规划
    #     2. 通过 ActionClient 发送轨迹到 controlros
    #     3. 监控执行状态（成功/失败/超时）
    #   - 服务接口（面向用户）：
    #     /execute_grasp - 触发抓取任务
    #     /move_to_home - 触发归零任务
    #     /execute_return_to_pre_grasp - 触发安全回收任务
    #   - 订阅：/grasp_point, /locked_joint_states
    #   - 特点：纯任务编排，不包含规划逻辑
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

    # ========== 抓取流程控制节点 ==========
    # G1 Control Stage - 抓取策略与流程控制
    #   - 职责：
    #     1. 输入验证（YOLO/Manual）
    #     2. 流程控制（选择模式 → 抓取 → 夹爪闭合）
    #     3. 发布 /grasp_point 到 Executor
    #     4. 自动夹爪控制（到达目标3秒后闭合）
    #   - 服务接口：
    #     /select_manual_mode - 选择手动输入模式
    #     /select_yolo_mode - 选择YOLO检测模式
    #     /reset_to_pre_grasp_mode - 重置到预抓取位置（调用 Executor）
    #   - 客户端调用：/execute_grasp, /execute_return_to_pre_grasp, /set_gripper
    g1_control_stag_node = Node(
        package="g1_control_stag",
        executable="g1_control_stag",
        name="g1_control_stag",
        output="screen",
        parameters=[
            {'robot_base_frame': 'torso_link'},
            {'gripper_close_delay': 3.0},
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
            'source /opt/ros/foxy/setup.bash && source ~/Documents/jinyou_code/jy_ws/install/setup.bash && ros2 launch gripper_controller gripper.launch.py'
        ],
        output='screen',
    )

    return LaunchDescription([
        network_interface_arg,
        # 基础设施
        static_tf_node,
        robot_state_publisher_node,
        move_group_node,
        rviz_node,
        
        # 机器人控制节点（按层级排序）
        g1_bridge_node,              # 桥梁：DDS通信 + 身体稳定
        g1_controlros_node,          # 底层：电机控制 (小脑)
        g1_motion_executor_node,     # 中层：任务编排 (大脑)
        g1_control_stag_node,        # 上层：流程控制 (策略)
        
        # 外部硬件服务
        remote_gripper_service,      # 远程夹爪控制
    ])
