# 基础设施启动层 Startup 框架

**Version**: V1.0
**Type**: python launch, `g1_startup.launch.py`

# 0. 数据和参数定义

> 说明：本章节用于定义 **Startup 层涉及的配置参数与环境依赖**。
> 本层作为系统的“根节点”，负责加载全局共享的物理描述与算法配置。

### **0.1 核心启动参数 (Launch Arguments)**

- `use_sim_time`: `bool` (Default: `false`)
    - 是否使用仿真时间
- `use_rviz`: `bool` (Default: `true`)
    - 是否启动可视化监控界面
- `log_level`: `string` (Default: `info`)
    - 全局日志等级控制
- `network_interface`: `string` (Default: `eth0`)
    - **Controlros** 专用：机器人连接的网卡名称（用于 `unitree_hg` 通信）

### **0.2 物理引擎配置 (MoveIt Configs)**

- `robot_description`: **URDF**
    - 定义机器人连杆、关节物理属性
    - 来源: `g1_moveit_config/config/g1.urdf.xacro`
- `robot_description_semantic`: **SRDF**
    - 定义语义组 (MoveGroup)、虚拟关节、碰撞矩阵 (ACM)
    - 来源: `g1_moveit_config/config/g1.srdf`
- `robot_description_kinematics`: **Kinematics**
    - 定义 IK 求解器 (KDL/Trac-IK/PickIK) 及精度参数
    - 来源: `g1_moveit_config/config/kinematics.yaml`

### **0.3 算法库配置**

- `ompl_planning`: **OMPL** 
    - 采样规划算法配置 (RRTConnect, RRTStar 等)
    - 来源: `g1_moveit_config/config/ompl_planning.yaml`
- `moveit_controllers`: **Controllers**
    - 定义 MoveIt 如何对接底层硬件控制器的 Action 接口
    - 来源: `g1_moveit_config/config/moveit_controllers.yaml`

# 1. 接口定义 (节点与拓扑)

## A. 启动节点清单

### **1. `/g1_motion` (运动层)**
- **Executor 节点**: `g1_motion_executor`
    - **Action Server**: 
        - `\PlanMotionAction_Service` (对接 Task)
        - `\ExecutionMotionAction_Service` (对接 Task)
    - **Action Client**:
        - `\left_arm_client_`, `\right_arm_client_`, `\dual_arm_client_` (对接 Controlros)
    - **Subscriber**:
        - `\Arm_States_Pub` (来自 Controlros, 监控 gp_sub_state)
    - 依赖注入: `moveit_config` (需完整加载物理引擎参数)
- **Controlros 节点**: `g1_motion_controlros`
    - **Action Server**: 
        - 提供标准的 `FollowJointTrajectory` 接口 (Namespace: `/left_arm_controller`, `/right_arm_controller`, `/dual_arm_controller`)
    - **Publisher**:
        - `\Arm_States_Pub` (广播手臂状态机)
        - `\locked_joint_states` (广播参考位)
        - `\lowcmd` (底层电机指令)
        - `\joint_states` (ROS 标准关节状态)
    - **Subscriber**:
        - `\lowstate` (底层电机反馈)
    - **Service Server**:
        - `\Back2GP_State` (复位并回到 GRASP_PLACE 状态)
        - `\Back2Home_State` (复位并回到 HOME 状态)
    - 依赖注入: `network_interface` (硬件通信配置网口/串口)

### **2. `/g1_strategy` (策略层)**
- **Interface 节点**: `g1_strategy_interface`
    - **Subscriber**: 
        - `\yolo_grasp_pose` (来自外部 YOLO 节点)
    - **Action Client**:
        - `\strategyTaskAction_Service` (对接 Task)
- **Task 节点**: `g1_strategy_task`
    - **Action Server**: 
        - `\strategyTaskAction_Service` (对接 Interface)
    - **Action Client**:
        - `\PlanMotionAction_Service` (对接 Executor)
        - `\ExecutionMotionAction_Service` (对接 Executor)

### **3. MoveIt 基础设施**
- **Move Group**: `move_group`
    - 职责: 提供 `/compute_ik`, `/plan_kinematic_path` 等标准 ROS 服务
    - 核心: 加载 OMPL 插件，维护 Planning Scene
- **State Publisher**: `robot_state_publisher`
    - 职责: 广播 `robot_description` 与 TF 树

## B. 接口逻辑 (Node Graph Wiring)

### **1. 物理引擎共享**
- `g1_startup` 负责在内存中解析一次 Xacro，生成 `RobotDescription` 字典。
- 将此字典同时注入给 `move_group`, `g1_motion_executor` 和 `robot_state_publisher`。
- **目的**: 确保规划层 (Executor) 与 MoveIt 内核 (MoveGroup) 看到完全一致的机器人模型，避免碰撞检测不一致。

### **2. 关键通信链路映射 (Remapping Definition)**

> 确保各层文档定义的接口名称在运行时正确连接。

- **Strategy Layer Link**:
    - `Interface` (`\strategyTaskAction_Service` [Clt]) <==> `Task` (`\strategyTaskAction_Service` [Srv])
- **Motion Planning Link**:
    - `Task` (`\PlanMotionAction_Service` [Clt]) <==> `Executor` (`\PlanMotionAction_Service` [Srv])
    - `Task` (`\ExecutionMotionAction_Service` [Clt]) <==> `Executor` (`\ExecutionMotionAction_Service` [Srv])
- **Motion Control Link**:
    - `Executor` (`\left_arm_client_` [Clt]) ==> Remap to ==> `Controlros` (`/left_arm_controller/follow_joint_trajectory` [Srv])
    - `Executor` (`\right_arm_client_` [Clt]) ==> Remap to ==> `Controlros` (`/right_arm_controller/follow_joint_trajectory` [Srv])
    - `Executor` (`\dual_arm_client_` [Clt]) ==> Remap to ==> `Controlros` (`/dual_arm_controller/follow_joint_trajectory` [Srv])
- **Motion Status Feedback**:
    - `Controlros` (`\Arm_States_Pub` [Pub]) ==> `Executor` (`gp_sub_state_subscriber` [Sub])
- **Perception Input (External)**:
    - 外部 YOLO Node (`\yolo_grasp_pose` [Pub]) ==> `Interface` (`\geometry_msgs/msg/PoseStamped[]` [Sub])

# 2. 模块、流程、函数的定义

## A. 核心函数 (Launch Logic)

### **A.1 `generate_moveit_config()`**

- **功能**: 构建 MoveIt 运行上下文
- **逻辑**:
    1. 调用 `xacro` 命令处理 URDF 文件。
    2. 读取 SRDF 文件。
    3. 加载 YAML 配置文件 (OMPL, Kinematics, Controllers, Trajectory Execution)。
    4. 返回封装好的 `MoveItConfigsBuilder` 对象。

### **A.2 `generate_launch_description()`**

- **功能**: 定义系统启动序列 (Startup Sequence)
- **逻辑序列**:
    1. **Level 0: Hardware Definitions**: 加载上述 Configs。
    2. **Level 1: Hardware Layer**: 启动 `g1_motion_controlros`。
        - 注入: `network_interface`。
        - *Check*: 确保硬件通信建立，`joint_states` 开始发布。
    3. **Level 2: Base Layer**: 启动 `robot_state_publisher`, `rviz2`.
        - *Check*: TF 树完整 (World -> Torso)。
    4. **Level 3: Planning Kernel**: 启动 `move_group`.
        - *Check*: MoveIt Capability Server 就绪。
    5. **Level 4: Application Layer (Motion)**: 启动 `g1_motion_executor`.
        - 注入: `moveit_config`。
        - 等待: `Arm_States_Pub` 话题有数据。
        - *Check*: 连接上 `move_group`，Action Server (`PlanMotion`) 就绪。
    6. **Level 5: Application Layer (Strategy)**: 启动 `g1_strategy_task` 和 `g1_strategy_interface`.
        - *Check*: 连接上 `g1_motion_executor`。

### **B. 监控与调试**

- **Rviz Visual Tools**:
    - 配置 Rviz 加载 `MotionPlanning` 插件。
    - 订阅 `/monitored_planning_scene` 以从 Executor/Task 视角观察规划场景。
- **Executor Logs**:
    - 设置 Executor 节点输出为 screen，监控具体的 `op_id` 执行流与报警。
