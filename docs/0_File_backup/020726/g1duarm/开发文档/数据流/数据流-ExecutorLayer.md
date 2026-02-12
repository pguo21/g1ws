### g1_motion_executor 数据流说明文档
┌─────────────────────────────────────────────────────────────────────────────────┐
│                            EXECUTOR LAYER 数据流                                │
│                      (g1_motion_executor.md V2.2)                              │
└─────────────────────────────────────────────────────────────────────────────────┘

════════════════════════════════════════════════════════════════════════════════
阶段 0: 数据结构定义
════════════════════════════════════════════════════════════════════════════════

┌─────────────────────────────────────────────────────────────────────────────────┐
│ 核心 Holder 结构                                                                │
├─────────────────────────────────────────────────────────────────────────────────┤
│                                                                                 │
│ ikJoints_Holder (文档 0.5):                                                     │
│ ├── ikJoints_INFO<object_INFO, action_INFO, action_COMP, q_sol_id>              │
│ │     ├── object_INFO<object_id, class<name, type>>                             │
│ │     ├── action_INFO<scene_id, stage_id, op_id>                                │
│ │     ├── action_COMP<type, stage, arm>                                         │
│ │     └── q_sol_id: int32 (stage_id 作用域内唯一)                               │
│ ├── ikJoints_COMP<Cost_Displ, Cost_Limit, Cost_Manip, Cost_Flip, Cost_Total>    │
│ │     └── 权重: λ1(Displ)=3.0, λ2(Limit)=2.0, λ3(Manip)=1.0, λ4(Flip)=4.0      │
│ └── q_sol_data<joint_names[], positions[]>                                      │
│                                                                                 │
│ 生命周期: 与 stage_id 绑定，Stage 切换时导出 CSV 并清空                         │
│ 上限: 50 条/stage                                                               │
├─────────────────────────────────────────────────────────────────────────────────┤
│                                                                                 │
│ linear_traj_Holder (文档 0.7) - init 阶段 LINEAR 轨迹                           │
│ free_traj_Holder (文档 0.9) - evaluate 阶段 FREE_SPACE 轨迹                     │
│ traj_Holder (文档 0.11) - 面向 ExecutionMotion 的融合轨迹                       │
│ ├── traj_INFO<object_INFO, action_INFO, action_COMP, traj_id>                   │
│ ├── traj_COMP<traj_planner, plan_time, traj_distance>                           │
│ └── traj_data<joint_names[], q_trajStart, q_trajEnd, points[]>                  │
│                                                                                 │
│ 生命周期: 与当前执行点绑定，完成后导出 CSV 并清空                               │
└─────────────────────────────────────────────────────────────────────────────────┘

┌─────────────────────────────────────────────────────────────────────────────────┐
│ 消息结构                                                                        │
├─────────────────────────────────────────────────────────────────────────────────┤
│                                                                                 │
│ object_iKSorted (文档 0.6):                                                     │
│ ├── bool ik_success                                                             │
│ ├── object_INFO<object_id, class>                                               │
│ ├── action_INFO<scene_id, stage_id, op_id>                                      │
│ ├── action_COMP<type, stage, arm>                                               │
│ ├── q_sol_id: int32                                                             │
│ ├── q_offset[]: float64[]                                                       │
│ ├── q_target[]: float64[]                                                       │
│ ├── ik_offset_comp: IKJointsComp                                                │
│ ├── ik_target_comp: IKJointsComp                                                │
│ └── sort_cost: float64                                                          │
│                                                                                 │
│ plan_Msg (文档 0.12):                                                           │
│ ├── bool success                                                                │
│ ├── int32 err_code                                                              │
│ ├── string error_msg                                                            │
│ ├── object_INFO                                                                 │
│ ├── action_INFO                                                                 │
│ ├── action_COMP<type, stage, arm>                                               │
│ ├── int32 traj_id                                                               │
│ └── traj_COMP<traj_planner, plan_time, traj_distance>                           │
└─────────────────────────────────────────────────────────────────────────────────┘

════════════════════════════════════════════════════════════════════════════════
阶段 1: Action Goal 接收 (PlanMotion)
════════════════════════════════════════════════════════════════════════════════

【输入】Task Layer: PlanMotion.action Goal
┌─────────────────────────────────────────────────────────────────────────────────┐
│ PlanMotionAction.Goal                                                           │
│ ├── header: std_msgs/Header                                                     │
│ ├── action_INFO<scene_id, stage_id, op_id>                                      │
│ ├── action_COMP<type, stage, arm>                                               │
│ │     ├── type: "GRASP" / "PLACE" / "BOTH"                                      │
│ │     ├── stage: "init" / "evaluate" / "execute"                                │
│ │     └── arm: "LEFT" / "RIGHT" / "DUAL"                                        │
│ └── plan_target[]<object_INFO, object_pose, h_offset>                           │
│       ├── object_INFO<object_id, class<name, type>>                             │
│       ├── object_pose: geometry_msgs/PoseStamped                                │
│       ├── h_offset_enable: bool                                                 │
│       ├── h_offset_type: "grasp" / "place"                                      │
│       └── h_offset_distance: float64 (offset 距离)                              │
└─────────────────────────────────────────────────────────────────────────────────┘
                                    │
                                    ▼
┌─────────────────────────────────────────────────────────────────────────────────┐
│ ExecutorCore::handleGoal() - Goal 验证                                          │
│ ────────────────────────────────────────────────────────────────────────────    │
│                                                                                 │
│   ① 检查 Executor 状态 (state_ == IDLE)                                         │
│   ② 解析 action_COMP.type / action_COMP.stage / action_COMP.arm                 │
│   ③ 返回 ACCEPT_AND_EXECUTE 或 REJECT                                           │
└─────────────────────────────────────────────────────────────────────────────────┘

════════════════════════════════════════════════════════════════════════════════
阶段 2: stage == INIT 处理
════════════════════════════════════════════════════════════════════════════════

┌─────────────────────────────────────────────────────────────────────────────────┐
│ graspModule.init() / placeModule.init() (文档 C.1.1 / C.2.1)                    │
│ ────────────────────────────────────────────────────────────────────────────    │
│                                                                                 │
│ Step 1: IK 求解 - semantic_ikOptimalJoints() (文档 B.1)                         │
│ ┌─────────────────────────────────────────────────────────────────────────┐     │
│ │ for each plan_target[i]:                                                │     │
│ │     ① ik_nullSpaceSeeding(q_current, target_pose)                       │     │
│ │        └── 根据臂角 ψ 生成 N 个种子 → q_seedJoints[N]                   │     │
│ │     ② ik_solveJoints(q_seedJoints[N], target_pose)                      │     │
│ │        └── 调用 MoveIt RobotState::setFromIK() → q_sol[N]               │     │
│ │     ③ ik_jointCostFunction(q_seedJoints, q_sol, q_current)              │     │
│ │        └── 计算代价: C_total = λ1*C_displ + λ2*C_limit + λ3*C_manip + λ4*C_flip │
│ │     ④ 选择最优解 → 写入 ikJoints_Holder                                  │     │
│ │     ⑤ 生成 object_iKSorted[i]                                           │     │
│ └─────────────────────────────────────────────────────────────────────────┘     │
│                                                                                 │
│ 【Feedback】"INFO - Grasping/Placing Initialization Module: Start/Complete IK Solving" │
│                                                                                 │
│ Step 2: 快速规划 - semantic_pathPlanning(stage=init) (文档 B.2)                 │
│ ┌─────────────────────────────────────────────────────────────────────────┐     │
│ │ for each IK成功的物体:                                                   │     │
│ │     ① stagePre(q_start → q_offset)                                      │     │
│ │        └── FREE_SPACE 规划 (RRTConnect)                                 │     │
│ │        └── 写入 free_traj_Holder → plan_free_Msg                        │     │
│ │     ② stageOngoing(q_offset → q_target → q_offset)                      │     │
│ │        └── LINEAR 规划 (Pilz)                                           │     │
│ │        └── 写入 linear_traj_Holder → plan_linear_Msg                    │     │
│ │     ③ (模拟) gripper_execution() - 1.5秒                                │     │
│ │        └── grasp: 关闭夹爪，attach 物体，scene_token: 0→1               │     │
│ │        └── place: 打开夹爪，detach 物体，scene_token: 1→0               │     │
│ └─────────────────────────────────────────────────────────────────────────┘     │
│                                                                                 │
│ 【Feedback】"INFO - Grasping/Placing Initialization Module: Start/Complete Quick Planning" │
│                                                                                 │
│ 【输出】                                                                         │
│     ├── object_iKSorted[] (按 cost_total 排序)                                  │
│     ├── ikJoints_Holder (内部缓存)                                              │
│     ├── linear_traj_Holder[] (内部缓存)                                         │
│     └── plan_linear_Msg[]                                                       │
└─────────────────────────────────────────────────────────────────────────────────┘

════════════════════════════════════════════════════════════════════════════════
阶段 3: stage == EVALUATE 处理
════════════════════════════════════════════════════════════════════════════════

┌─────────────────────────────────────────────────────────────────────────────────┐
│ graspModule.evaluate() / placeModule.evaluate() (文档 C.1.2 / C.2.2)            │
│ ────────────────────────────────────────────────────────────────────────────    │
│                                                                                 │
│ Step 1: IK 检查                                                                 │
│ ┌─────────────────────────────────────────────────────────────────────────┐     │
│ │ ① 检查 object_iKSorted 是否有有效解                                      │     │
│ │ ② 无效解 → 跳过当前点                                                    │     │
│ └─────────────────────────────────────────────────────────────────────────┘     │
│                                                                                 │
│ 【Feedback】"INFO - Grasping/Placing Evaluation Module: Start IK Check"         │
│                                                                                 │
│ Step 2: 精细规划 - semantic_pathPlanning(stage=evaluate) (文档 B.2)             │
│ ┌─────────────────────────────────────────────────────────────────────────┐     │
│ │ ① stagePre(q_start → q_offset)                                          │     │
│ │    └── FREE_SPACE 规划 (RRT*)                                           │     │
│ │    └── 写入 free_traj_Holder → plan_free_Msg                            │     │
│ │ ② 索引 linear_traj_Holder 获取 init 阶段的 LINEAR 轨迹                   │     │
│ │    └── 匹配条件: action_INFO, object_INFO, action_COMP                   │     │
│ │ ③ 轨迹融合 → traj_Holder[]                                               │     │
│ │    └── free_traj + linear_traj → 可执行轨迹                              │     │
│ │ ④ 生成 plan_Msg[]                                                        │     │
│ └─────────────────────────────────────────────────────────────────────────┘     │
│                                                                                 │
│ 【Feedback】"INFO - Grasping/Placing Evaluation Module: Start/Complete Final Planning" │
│                                                                                 │
│ 【输出】                                                                         │
│     ├── free_traj_Holder[] (内部缓存)                                           │
│     ├── plan_free_Msg[]                                                         │
│     ├── traj_Holder[] (可执行轨迹)                                              │
│     └── plan_Msg[] → Task Layer                                                 │
└─────────────────────────────────────────────────────────────────────────────────┘

════════════════════════════════════════════════════════════════════════════════
阶段 4: Action Result 返回
════════════════════════════════════════════════════════════════════════════════

【输出】Task Layer: PlanMotion.action Result
┌─────────────────────────────────────────────────────────────────────────────────┐
│ PlanMotionAction.Result                                                         │
│ ├── header: std_msgs/Header                                                     │
│ ├── action_INFO<scene_id, stage_id, op_id>                                      │
│ ├── object_iKSorted[]                                                           │
│ │     ├── ik_success: bool                                                      │
│ │     ├── object_INFO, action_INFO, action_COMP                                 │
│ │     ├── q_sol_id, q_offset[], q_target[]                                      │
│ │     ├── ik_offset_comp, ik_target_comp                                        │
│ │     └── sort_cost                                                             │
│ └── plan_Msg[]                                                                  │
│       ├── success, err_code, error_msg                                          │
│       ├── object_INFO, action_INFO, action_COMP                                 │
│       ├── traj_id                                                               │
│       └── traj_COMP<traj_planner, plan_time, traj_distance>                     │
└─────────────────────────────────────────────────────────────────────────────────┘

════════════════════════════════════════════════════════════════════════════════
阶段 5: ExecutionMotion 处理 (文档 1.2)
════════════════════════════════════════════════════════════════════════════════

【输入】Task Layer: ExecutionMotion.action Goal
┌─────────────────────────────────────────────────────────────────────────────────┐
│ ExecutionMotionAction.Goal                                                      │
│ ├── type_A (左臂槽位):                                                          │
│ │     ├── header_a: std_msgs/Header                                             │
│ │     └── plan_info_a: PlanOneInfo                                              │
│ └── type_B (右臂槽位):                                                          │
│       ├── header_b: std_msgs/Header                                             │
│       └── plan_info_b: PlanOneInfo                                              │
│                                                                                 │
│ ⚠️ 重要: type_A = 左臂, type_B = 右臂 (不是按 grasp/place 区分!)               │
└─────────────────────────────────────────────────────────────────────────────────┘
                                    │
                                    ▼
┌─────────────────────────────────────────────────────────────────────────────────┐
│ ExecutionMotion 处理流程                                                        │
│ ────────────────────────────────────────────────────────────────────────────    │
│                                                                                 │
│ Step 1: 轨迹提取与融合                                                          │
│ ┌─────────────────────────────────────────────────────────────────────────┐     │
│ │ ① 根据 planINFO.object_id/traj_id 从 traj_Holder 提取轨迹               │     │
│ │ ② 提取 grasp 轨迹 + place 轨迹                                          │     │
│ │ ③ 按时序融合 → traj_Holder_execute                                      │     │
│ │    └── 更新 action_COMP.type = "BOTH"                                   │     │
│ └─────────────────────────────────────────────────────────────────────────┘     │
│                                                                                 │
│ 【Feedback】"INFO: Start Trajectory Combination"                                │
│                                                                                 │
│ Step 2: 调用 Arm Action                                                         │
│ ┌─────────────────────────────────────────────────────────────────────────┐     │
│ │ action_COMP.arm == "LEFT":                                              │     │
│ │     └── 调用 LeftArmAction (Executor → Controlros)                      │     │
│ │ action_COMP.arm == "RIGHT":                                             │     │
│ │     └── 调用 RightArmAction (Executor → Controlros)                     │     │
│ │ action_COMP.arm == "DUAL":                                              │     │
│ │     └── 调用 DualArmAction (Executor → Controlros)                      │     │
│ └─────────────────────────────────────────────────────────────────────────┘     │
│                                                                                 │
│ 【Feedback】"INFO: Start Arm Execution Module - LEFT/RIGHT/DUAL Arm"            │
│                                                                                 │
│ Step 3: 等待 Controlros 返回                                                    │
│ ┌─────────────────────────────────────────────────────────────────────────┐     │
│ │ ① 接收 execute_status<success, arm_States, retryable>                   │     │
│ │ ② 处理重试逻辑:                                                         │     │
│ │    ├── retryable == "retryable" → 重新发送同一 Goal                     │     │
│ │    ├── retryable == "cannot retry" → 返回失败                           │     │
│ │    └── retryable == "none" → 返回成功                                   │     │
│ └─────────────────────────────────────────────────────────────────────────┘     │
│                                                                                 │
│ 【Feedback】"INFO: Completed Arm Execution Module"                              │
└─────────────────────────────────────────────────────────────────────────────────┘

【输出】Task Layer: ExecutionMotion.action Result
┌─────────────────────────────────────────────────────────────────────────────────┐
│ ExecutionMotionAction.Result                                                    │
│ ├── type_A:                                                                     │
│ │     ├── header_a: std_msgs/Header                                             │
│ │     └── execute_msg_a: ExecuteMsg                                             │
│ │           ├── success: bool                                                   │
│ │           └── plan_info: PlanOneInfo                                          │
│ └── type_B:                                                                     │
│       ├── header_b: std_msgs/Header                                             │
│       └── execute_msg_b: ExecuteMsg                                             │
└─────────────────────────────────────────────────────────────────────────────────┘

════════════════════════════════════════════════════════════════════════════════
阶段 6: 与 Controlros 交互
════════════════════════════════════════════════════════════════════════════════

【输出】Controlros Layer: LeftArm/RightArm/DualArm.action Goal
┌─────────────────────────────────────────────────────────────────────────────────┐
│ ArmAction.Goal                                                                  │
│ ├── header: std_msgs/Header                                                     │
│ ├── action_INFO<scene_id, stage_id, op_id>                                      │
│ ├── action_COMP<type, stage, arm>                                               │
│ └── traj_data:                                                                  │
│       ├── joint_names: string[]                                                 │
│       ├── q_traj_start: float64[]                                               │
│       ├── q_traj_end: float64[]                                                 │
│       └── points[]: TrajPoint[]                                                 │
│             ├── positions: float64[]                                            │
│             ├── velocities: float64[]                                           │
│             ├── accelerations: float64[]                                        │
│             └── time_from_start: Duration                                       │
└─────────────────────────────────────────────────────────────────────────────────┘

【输入】Controlros Layer: ArmAction Feedback/Result
┌─────────────────────────────────────────────────────────────────────────────────┐
│ ArmAction.Feedback                                                              │
│ ├── header, action_INFO, action_COMP                                            │
│ └── traj_status<current_point, total_points, time_elapsed>                      │
├─────────────────────────────────────────────────────────────────────────────────┤
│ ArmAction.Result                                                                │
│ ├── header, action_INFO, action_COMP                                            │
│ └── execute_status:                                                             │
│       ├── success: bool                                                         │
│       ├── arm_States<arm_model, arm_status>                                     │
│       │     ├── arm_model: "GP_HOLD" / "GP_TRANSITION" / "GP_EXECUTE"           │
│       │     └── arm_status.left/right: "Ready" / "Busy"                         │
│       └── retryable: "none" / "retryable" / "cannot retry"                      │
└─────────────────────────────────────────────────────────────────────────────────┘

════════════════════════════════════════════════════════════════════════════════
IK 代价函数详解 (文档 A.1.3)
════════════════════════════════════════════════════════════════════════════════

┌─────────────────────────────────────────────────────────────────────────────────┐
│ C_total = λ1 * C_displ + λ2 * C_limit + λ3 * C_manip + λ4 * C_flip              │
│                                                                                 │
│ 权重配置:                                                                       │
│ ├── λ4 (Flip) = 4.0     : 最高优先，避免关节符号突变                            │
│ ├── λ1 (Displacement) = 3.0 : 减少关节位移，响应快                              │
│ ├── λ2 (Joint Limit) = 2.0  : 远离关节限位                                      │
│ └── λ3 (Manipulability) = 1.0 : 选更灵活构型                                    │
│                                                                                 │
│ 关节位移权重:                                                                   │
│ ├── w1, w2, w3 (大臂) = 1.0  : 大臂惯量大，优先少动                             │
│ └── w5, w6, w7 (手腕) = 0.2  : 手腕惯量小，可多动                               │
│                                                                                 │
│ Flip 检测阈值: 1.5 rad                                                          │
└─────────────────────────────────────────────────────────────────────────────────┘

════════════════════════════════════════════════════════════════════════════════
Holder 生命周期管理
════════════════════════════════════════════════════════════════════════════════

┌─────────────────────────────────────────────────────────────────────────────────┐
│ Stage 切换时 (stage_id 变化):                                                   │
│ ────────────────────────────────────────────────────────────────────────────    │
│                                                                                 │
│ TrajectoryHolderManager::onStageChange(old_stage_id, export_dir)                │
│ ├── ikJointsHolder.exportToCSV() → IK_Joints_Stage{id}.csv                      │
│ ├── linearTrajHolder.exportToCSV() → Trajectory_InitialStage.csv                │
│ ├── freeTrajHolder.exportToCSV() → Trajectory_EvaluationStage.csv               │
│ ├── execTrajHolder.exportToCSV() → Trajectory_ExecutionStage.csv                │
│ └── clearStage(old_stage_id)                                                    │
└─────────────────────────────────────────────────────────────────────────────────┘

════════════════════════════════════════════════════════════════════════════════
文件结构
════════════════════════════════════════════════════════════════════════════════

g1_motion/
├── include/g1_motion/executor/
│   ├── executor_core.hpp           # 核心处理类
│   ├── g1_motion_executor_node.hpp # ROS2 节点
│   ├── ik_kinematic_functions.hpp  # IK 函数 (A.1)
│   ├── ik_joints_holder.hpp        # IKJointsHolder (0.5)
│   ├── trajectory_holders.hpp      # TrajHolder (0.7-0.11)
│   ├── semantic_modules.hpp        # 语义模块 (B.1-B.3)
│   ├── grasp_module.hpp            # 抓取模块 (C.1)
│   └── place_module.hpp            # 放置模块 (C.2)
├── src/
│   ├── g1_motion_executor.cpp      # main 入口
│   ├── utils/
│   │   ├── executor_core.cpp
│   │   ├── ik_kinematic_functions.cpp
│   │   ├── ik_joints_holder.cpp
│   │   ├── trajectory_holders.cpp
│   │   └── semantic_modules.cpp
│   ├── modules/
│   │   ├── grasp_module.cpp
│   │   └── place_module.cpp
│   └── test/
│       └── executor_pipeline_test.cpp
