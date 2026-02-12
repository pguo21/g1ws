# Executor Layer 完整数据流文档

> **范围**: Task Layer → Executor → 硬件  
> **版本**: V4.0 (2026-02-09)  
> **核心流程**: `PlanMotion(INIT)` → `PlanMotion(EVALUATE)` → `ExecutionMotion(EXECUTE)`

---

## 0. 接口定义速查

### 0.1 PlanMotion.action (Task ↔ Executor 规划接口)

```
Goal (Task → Executor):
  ActionInfo action_info      # {scene_id, stage_id, op_id}
  ActionComp action_comp      # {type="BOTH"/"GRASP"/"PLACE", stage="init"/"evaluate", arm="LEFT"/"RIGHT"}
  PlanTarget[] plan_target    # 目标列表 (每个包含 object_info, object_pose, action_type, arm, h_offset_distance...)
  string arm_num              # "single" / "multi"

Result (Executor → Task):
  ObjectIKSorted[] object_ik_sorted   # INIT 阶段返回: IK 解 + 代价
  PlanMsg[] plan_msg                  # INIT/EVALUATE 阶段返回: 每条轨迹信息
  PlanOneInfo[] plan_info             # EVALUATE 阶段返回: 每个物体的汇总规划结果 (含 traj_id)
```

### 0.2 ExecutionMotion.action (Task ↔ Executor 执行接口)

```
Goal (Task → Executor):
  string arm_num              # "single" / "multi"
  PlanOneInfo plan_info_a     # 来自 PlanMotion EVALUATE 的 Result.plan_info[0]
  PlanOneInfo plan_info_b     # multi 模式下第二个物体

Result (Executor → Task):
  ExecuteMsg execute_msg_a    # 执行结果 A
  ExecuteMsg execute_msg_b    # 执行结果 B
```

### 0.3 Holder 一览 (Executor 内部持久化数据)

| Holder 名称 | 类型 | 写入阶段 | 读取阶段 | 内容 |
|---|---|---|---|---|
| `ikJointsHolder` | IKJointsHolder | INIT | EVALUATE | IK 关节角解 (仅 target, V4.0 不存 offset) |
| `linearTrajHolder` | TrajHolder(LINEAR) | INIT | EVALUATE, EXECUTE | Cartesian SEG1+SEG2 轨迹 + pose_variant |
| `oneArmExecTrajHolder` | TrajHolder(ONE_ARM_EXEC) | EVALUATE | EXECUTE | 单臂 7DOF 执行轨迹 (FREE + LINEAR_copy) |
| `multiArmExecTrajHolder` | TrajHolder(MULTI_ARM_EXEC) | EVALUATE | EXECUTE | 双臂 14DOF 执行轨迹 |
| `traj_execute_holder_` | vector (成员变量) | EXECUTE (trajSegmentParser) | EXECUTE (executeSingleArmPhases) | 按执行顺序排列的 6 段轨迹 |

### 0.4 关键数据格式

```
pose_variant 格式 (存于 linearTrajHolder): "target_variant" + "_" + "offset_variant"
  例: "original_original", "symmetric_symmetric", "original_symmetric"

ObjectIKSorted 的 variant 字段:
  - grasp_target_variant / grasp_offset_variant  (GRASP 模块设置)
  - place_target_variant / place_offset_variant  (PLACE 模块设置)
```

---

## 1. INIT 阶段: Task 请求 → 求解 IK + 规划 Cartesian 路径

### 1.0 Task Layer 发送

```
PlanMotion.Goal {
  action_info: {scene_id=1, stage_id=1, op_id=1}
  action_comp: {type="BOTH", stage="init", arm="RIGHT"}
  plan_target: [
    {object_info={object_id=5, ...}, object_pose=..., action_type="grasp", 
     arm="RIGHT", h_offset_distance=0.03, pose_variant="original"},
    {object_info={object_id=5, ...}, object_pose=..., action_type="place",
     arm="RIGHT", h_offset_distance=0.03, pose_variant="symmetric"},
  ]
  arm_num: "single"
}
```

### 1.1 Executor 入口: `executePlanMotion()` → `processInitStage()`

```
输入: Goal 的全部字段
处理: 
  1. waitForJointStates() → q_current (7DOF 或 14DOF)
  2. 根据 action_comp.type 分流:
     - "GRASP":  grasp_module_->init(...)
     - "PLACE":  place_module_->init(...)
     - "BOTH":   grasp_module_->init(...) → 构建 grasp_offset_map → place_module_->init(...)
输出: {object_ik_sorted[], plan_msgs[]} → PlanMotion.Result
```

### 1.2 BOTH 模式详细流程 (type="BOTH")

```
┌─────────────────────────────────────────────────────────────────────────────┐
│ processInitStage (type="BOTH")                                             │
│                                                                             │
│ Step 1: grasp_module_->init(action_info, grasp_comp, plan_targets,         │
│                              q_current, arm_num, feedback_cb)               │
│   输入:                                                                     │
│     - plan_targets: Task 给的所有 target (grasp+place 混合)                  │
│     - q_current: 从 joint_states 实时获取                                    │
│   内部处理: → 见 1.3                                                         │
│   输出: GraspModuleResult {object_ik_sorted[], plan_msgs[]}                 │
│                                                                             │
│ Step 2: 构建 grasp_offset_map                                               │
│   遍历 grasp_result.object_ik_sorted:                                       │
│     if (ik.ik_success && !ik.q_grasp_offset.empty()):                       │
│       grasp_offset_map[ik.object_info.object_id] = ik.q_grasp_offset       │
│   用途: PLACE 的 transfer 起点 (grasp 完成后的关节角)                         │
│                                                                             │
│ Step 3: 过滤 plan_targets → place_targets                                   │
│   只保留 object_id 在 grasp_offset_map 中的 target (grasp 成功的物体)          │
│                                                                             │
│ Step 4: place_module_->init(action_info, place_comp, place_targets,         │
│                              q_current, arm_num, feedback_cb,               │
│                              grasp_offset_map)                              │
│   输入:                                                                     │
│     - place_targets: 只有 grasp 成功的物体                                    │
│     - grasp_offset_map: 每个物体的 grasp q_offset → 作为 PLACE transfer 起点  │
│   内部处理: → 见 1.4                                                         │
│   输出: PlaceModuleResult {object_ik_sorted[], plan_msgs[]}                 │
│                                                                             │
│ Step 5: 合并 grasp + place 的 ik_sorted 和 plan_msgs                         │
│ Step 6: publishDebugInit() + exportIKInfoCSV() + exportInitHolderCSV()      │
└─────────────────────────────────────────────────────────────────────────────┘
```

### 1.3 GraspModule::init() 内部流程

```
输入: action_info, action_comp(type=GRASP), plan_targets, q_current, arm_num

Step 1: IK 求解
  ik_optimal_->solveAllGraspCombos(plan_targets, ..., ik_solve_mode_)
  输出: all_combos: vector<ObjectGraspCombosResult>
    每个 ObjectGraspCombosResult = {
      object_info, action_info, stage, arm,
      combos[]: GraspComboIKResult {
        target_variant ("original"/"symmetric"),
        offset_variant ("original"/"symmetric"),  ← V4.0 由 Cartesian 决定, 不是独立 IK
        q_target (7DOF), q_offset (空, 由 Step 2 填充),
        ik_target_comp (IK 代价), total_ik_cost,
        approach_distance (0.03m),
        collision_checked, combo_collision_free
      }
    }
  ⚠ 副作用: 所有 target IK 解同时存入 ikJointsHolder
             (key: stage_id + object_id + "GRASP" + arm + "target" + variant)

Step 2: Cartesian Approach Planning (逐 combo)
  for each combo in all_combos:
    if (!combo.combo_collision_free) → SKIP
    
    path_planning_->cartesianApproachOngoing(
      "GRASP", arm, stage, combo.q_target, combo.approach_distance,
      object_info, action_info,
      "grasp_ongoing_" + target_variant + "_" + offset_variant,
      q_offset  ← 输出参数
    )
    
    内部 cartesianApproachOngoing():
      1. planner_->planCartesianApproach(arm, q_target, approach_distance)
         = FK(q_target) → TCP 位姿 → 沿 TCP Z轴后退 approach_distance → IK得 q_offset
         → computeCartesianPath(q_offset→q_target) 生成 SEG1 轨迹
         → 反转得 SEG2 轨迹
      2. 解析 segment_name 得 target_variant, offset_variant
      3. 存入 linearTrajHolder:
         SEG1: {action_type="GRASP", segment_type=LINEAR_SEG1, pose_variant="original_original", data=trajectory}
         SEG2: {action_type="GRASP", segment_type=LINEAR_SEG2, pose_variant="original_original", data=trajectory}
    
    combo.q_offset = q_offset (从 Cartesian 得到)
    combo.linear_plan_success = seg1_ok && seg2_ok
    
    if (linear_success):
      quickPlanningValidate("GRASP", arm, stage, q_current, q_offset, ...)
      → RRT_CONNECT 验证 q_current → q_offset 可达性
      combo.free_plan_success = 可达

Step 3: 选择最佳 Combo (碰撞OK + linear_OK + free_OK 中 ik_cost 最小的)
  best_combo → 构建 ObjectIKSorted:
    ik_sorted.ik_success = true
    ik_sorted.grasp_target_variant = best_combo->target_variant  ← ✅ 设置了
    ik_sorted.grasp_offset_variant = best_combo->offset_variant  ← ✅ 设置了
    ik_sorted.q_grasp_target = best_combo->q_target
    ik_sorted.q_grasp_offset = best_combo->q_offset
    ik_sorted.grasp_total_cost = best_combo->total_ik_cost

Step 4: 清理未选中 combo 的 linearTrajHolder 条目 (eraseByTrajId)

⭐ INIT 完成后 Holder 状态:
  ikJointsHolder:     有 GRASP target IK (所有变体, 只存 target 不存 offset)
  linearTrajHolder:   只保留 best_combo 的 SEG1+SEG2 (其他已清理)
                      entry.pose_variant = "original_original" (示例)
```

### 1.4 PlaceModule::init() 内部流程

```
输入: action_info, action_comp(type=PLACE), place_targets, q_current, arm_num, grasp_offset_map

Step 1: IK 求解
  ik_optimal_->solveAllPlaceCombos(place_targets, ..., ik_solve_mode_, grasp_offset_map)
  输出: all_combos (与 grasp 结构相同)
  ⚠ 副作用: 所有 target IK 存入 ikJointsHolder (key: "PLACE" + ...)

Step 2: Cartesian Approach Planning (逐 combo)
  path_planning_->cartesianApproachOngoing(
    "PLACE", arm, stage, combo.q_target, combo.approach_distance,
    ..., "place_ongoing_" + target_variant + "_" + offset_variant, q_offset)
  
  存入 linearTrajHolder:
    SEG1: {action_type="PLACE", segment_type=LINEAR_SEG1, pose_variant="symmetric_symmetric"}
    SEG2: {action_type="PLACE", segment_type=LINEAR_SEG2, pose_variant="symmetric_symmetric"}
  
  Transfer Planning (PLACE 特有):
    起点 = grasp_offset_map[obj_id]  (grasp 完成后的 q_offset)
    终点 = q_offset (place 的 offset, 从 cartesian 得到)
    quickPlanningValidate("PLACE", arm, stage, free_start, q_offset, ..., RRT_CONNECT)

Step 3: 选择最佳 Combo → 构建 ObjectIKSorted:
    ik_sorted.place_target_variant = best_combo->target_variant  ← ✅ 设置了
    ik_sorted.place_offset_variant = best_combo->offset_variant  ← ✅ 设置了
    ik_sorted.q_place_target = best_combo->q_target
    ik_sorted.q_place_offset = best_combo->q_offset

Step 4: 清理未选中 combo

⭐ INIT 完成后 Holder 状态 (GRASP+PLACE 合计):
  ikJointsHolder:     GRASP target IK + PLACE target IK
  linearTrajHolder:   GRASP best_combo SEG1+SEG2 (pose_variant="original_original")
                      PLACE best_combo SEG1+SEG2 (pose_variant="symmetric_symmetric")
```

### 1.5 INIT → Task 返回

```
PlanMotion.Result {
  object_ik_sorted: [
    {ik_success=true, object_id=5, type=GRASP, grasp_target_variant="original",
     grasp_offset_variant="original", q_grasp_target=[...], q_grasp_offset=[...],
     grasp_total_cost=0.23},
    {ik_success=true, object_id=5, type=PLACE, place_target_variant="symmetric",
     place_offset_variant="symmetric", q_place_target=[...], q_place_offset=[...],
     place_total_cost=0.18},
  ]
  plan_msg: [PlanMsg{GRASP, CARTESIAN}, PlanMsg{PLACE, CARTESIAN}]
  plan_info: []  ← INIT 阶段不产出 PlanOneInfo
}
```

---

## 2. EVALUATE 阶段: 用实时 q_current 重新规划 FREE 轨迹 + 复制 LINEAR 轨迹

### 2.0 Task Layer 发送

```
PlanMotion.Goal {
  action_info: {scene_id=1, stage_id=1, op_id=2}
  action_comp: {type="BOTH", stage="evaluate", arm="RIGHT"}
  plan_target: [同 INIT 的 plan_target]
  arm_num: "single"
}
```

### 2.1 Executor 入口: `processEvaluateStage()`

```
输入: Goal 的全部字段
处理:
  1. waitForJointStates() → q_current (实时)
  2. 清空 execTrajHolder (oneArm 或 multiArm, 根据 arm_num)
  3. 根据 type 分流:
     - "BOTH": grasp_module_->evaluate() → 计算 q_for_place → place_module_->evaluate()
  4. 构建 PlanOneInfo 汇总 (每物体一个)
输出: {plan_msgs[], plan_infos[]} → PlanMotion.Result
```

### 2.2 BOTH 模式详细流程 (type="BOTH")

```
┌─────────────────────────────────────────────────────────────────────────────┐
│ processEvaluateStage (type="BOTH")                                         │
│                                                                             │
│ Step 1: grasp_module_->evaluate(action_info, grasp_comp, plan_targets,     │
│                                  q_current, arm_num, feedback_cb)           │
│   → 见 2.3                                                                  │
│   产出: oneArmExecTrajHolder 中新增:                                         │
│     - GRASP FREE_SPACE (q_current → q_grasp_offset, RRT*)                   │
│     - GRASP_LINEAR SEG1 (从 linearTrajHolder 复制)                           │
│     - GRASP_LINEAR SEG2 (从 linearTrajHolder 复制)                           │
│                                                                             │
│ Step 2: 计算 PLACE 起点 q_for_place                                          │
│   遍历 plan_targets 找第一个 action_type=="GRASP" 的 object:                  │
│   q_for_place = getGraspExpectedQFinal(object_id, arm)                      │
│   │                                                                         │
│   getGraspExpectedQFinal 搜索顺序:                                            │
│   1) oneArmExecTrajHolder: 找 GRASP_LINEAR + segment_type==SEG2 → q_traj_end│
│   2) linearTrajHolder (stage=1): 找 GRASP + SEG2 → q_traj_end              │
│   含义: GRASP SEG2 的终点 = q_grasp_offset = GRASP 完成后机器人应在的位置       │
│   回退: 找不到则用 q_current                                                  │
│                                                                             │
│ Step 3: place_module_->evaluate(action_info, place_comp, plan_targets,     │
│                                  q_for_place, arm_num, feedback_cb)         │
│   注意: 传入的 q_current = q_for_place (不是实际 q_current!)                   │
│   → 见 2.4                                                                  │
│   产出: oneArmExecTrajHolder 中新增:                                         │
│     - PLACE FREE_SPACE (q_for_place → q_place_offset, RRT*)                 │
│     - PLACE_LINEAR SEG1 (从 linearTrajHolder 复制) ← ✅                      │
│     - PLACE_LINEAR SEG2 (从 linearTrajHolder 复制) ← ✅                      │
│                                                                             │
│ Step 4: 构建 PlanOneInfo 汇总                                                │
│   遍历 all_plan_msgs, 每个 object_id 取第一条成功的 → PlanOneInfo              │
│   PlanOneInfo.action_comp.type = 原始 "BOTH" (不是拆分后的 GRASP/PLACE)       │
│   PlanOneInfo.traj_id = 第一条轨迹 ID                                        │
│   PlanOneInfo 传给 Task, Task 透传给 ExecutionMotion.Goal.plan_info_a         │
│                                                                             │
│ Step 5: publishDebugEvaluate() + exportTrajInfoCSV() + exportEvaluateHolderCSV() │
└─────────────────────────────────────────────────────────────────────────────┘
```

### 2.3 GraspModule::evaluate() 内部流程 ← ✅ 正常

```
输入: action_info, action_comp(type=GRASP), plan_targets, q_current(实时), arm_num

Step 1: 提取目标 object_ids + object_arm_map

Step 2: 从 Holder 检索 IK + q_offset + variant ★关键步骤★
  
  2a. 从 linearTrajHolder 提取 selected_variants + traj_q_offsets
      遍历 linearTrajHolder.getAllEntries():
        if action_type=="GRASP":
          if SEG1 → selected_variants[obj_id] = entry.pose_variant  (例: "original_original")
          if SEG2 → traj_q_offsets[obj_id] = entry.data.q_traj_end  (= q_offset)
  
  2b. 遍历 plan_targets 构建 ik_sorted:
      解析 selected_variants: "original_original" → target="original", offset="original"
      
      从 ikJointsHolder 获取 target IK (匹配 variant):
        ik_sorted.q_grasp_target = ik_entry.data.positions (where pose_variant==selected_target_variant)
        ik_sorted.grasp_target_variant = selected_target_variant  ← ✅
      
      从 traj_q_offsets 获取 offset:
        ik_sorted.q_grasp_offset = traj_q_offsets[obj_id]
        ik_sorted.grasp_offset_variant = selected_offset_variant  ← ✅

Step 3: 调用 planEvaluate (Single Arm 模式)
  for each ik_sorted:
    path_planning_->planEvaluate(
      "GRASP", arm, stage,
      q_current,                        ← FREE 起点 (实时)
      ik_sorted.q_grasp_offset,         ← FREE 终点 = Cartesian 起点
      ik_sorted.q_grasp_target,         ← 参考 (planEvaluate 不直接用)
      object_info, action_info, arm_num,
      ik_sorted.grasp_target_variant,   ← ✅ "original"
      ik_sorted.grasp_offset_variant    ← ✅ "original"
    )
    
    planEvaluate 内部:
      Step A: stagePre() → RRT* 规划 q_current → q_offset → 存入 oneArmExecTrajHolder (FREE_SPACE)
      Step B: 从 linearTrajHolder 复制匹配的 LINEAR 轨迹:
        expected_variant = target_variant + "_" + offset_variant = "original_original"
        遍历 linearTrajHolder(stage=1):
          if obj_id匹配 && action_type含"GRASP" && arm匹配 && pose_variant==expected_variant:
            → 复制到 oneArmExecTrajHolder (action_type = "GRASP_LINEAR")
        结果: 复制 2 条 (SEG1 + SEG2) ← ✅ 正常工作
```

### 2.4 PlaceModule::evaluate() 内部流程 ← ✅ 已修复 (与 GraspModule 对称)

```
输入: action_info, action_comp(type=PLACE), plan_targets, q_current(=q_for_place), arm_num

Step 1: 提取目标 object_ids + object_arm_map

Step 2: 从 Holder 检索 IK + q_offset + variant ★与 GraspModule 对称★

  2a. 从 linearTrajHolder 提取 selected_variants + traj_q_offsets:
      遍历 linearTrajHolder.getAllEntries():
        if action_type=="PLACE":
          if SEG1 → selected_variants[obj_id] = entry.pose_variant  (例: "symmetric_symmetric")
          if SEG2 → traj_q_offsets[obj_id] = entry.data.q_traj_end  (= q_offset)
  
  2b. 遍历 plan_targets 构建 ik_sorted:
      解析 selected_variants: "symmetric_symmetric" → target="symmetric", offset="symmetric"
      
      从 ikJointsHolder 获取 target IK (匹配 variant):
        ik_sorted.q_place_target = ik_entry.data.positions (where pose_variant==selected_target_variant)
        ik_sorted.place_target_variant = selected_target_variant  ← ✅
      
      从 traj_q_offsets 获取 offset:
        ik_sorted.q_place_offset = traj_q_offsets[obj_id]
        ik_sorted.place_offset_variant = selected_offset_variant  ← ✅

Step 3: 调用 planEvaluate (Single Arm 模式)
  path_planning_->planEvaluate(
    "PLACE", arm, stage,
    q_for_place,                      ← FREE 起点
    ik_sorted.q_place_offset,         ← FREE 终点
    ik_sorted.q_place_target,
    object_info, action_info, arm_num,
    ik_sorted.place_target_variant,   ← ✅ "symmetric"
    ik_sorted.place_offset_variant    ← ✅ "symmetric"
  )
  
  planEvaluate 内部:
    Step A: stagePre() → RRT* 规划 q_for_place → q_place_offset → 存入 oneArmExecTrajHolder ← ✅
    Step B: 从 linearTrajHolder 复制匹配的 LINEAR 轨迹:
      expected_variant = "symmetric" + "_" + "symmetric" = "symmetric_symmetric"
      遍历 linearTrajHolder(stage=1):
        每个 PLACE 条目的 pose_variant = "symmetric_symmetric"
        "symmetric_symmetric" == "symmetric_symmetric" → 匹配!
      结果: 复制 2 条 (SEG1 + SEG2) ← ✅
```

### 2.5 EVALUATE → Task 返回

```
PlanMotion.Result {
  object_ik_sorted: []  ← EVALUATE 阶段不返回 ik_sorted
  plan_msg: [
    PlanMsg{GRASP, FREE_SPACE, traj_id=1},    ← ✅
    PlanMsg{GRASP_LINEAR, SEG1, traj_id=2},   ← ✅ 从 linearTrajHolder 复制
    PlanMsg{GRASP_LINEAR, SEG2, traj_id=3},   ← ✅ 从 linearTrajHolder 复制
    PlanMsg{PLACE, FREE_SPACE, traj_id=4},    ← ✅ RRT* 新规划
    PlanMsg{PLACE_LINEAR, SEG1, traj_id=5},   ← ✅ 从 linearTrajHolder 复制
    PlanMsg{PLACE_LINEAR, SEG2, traj_id=6},   ← ✅ 从 linearTrajHolder 复制
  ]
  plan_info: [
    PlanOneInfo{object_id=5, type="BOTH", traj_id=1}  ← 汇总, Task 会透传给 Execute
  ]
}
```

---

## 3. EXECUTE 阶段: 从 ExecHolder 提取 6 段轨迹 → 5 阶段执行

### 3.0 Task Layer 发送

```
ExecutionMotion.Goal {
  arm_num: "single"
  plan_info_a: PlanOneInfo{object_id=5, type="BOTH", traj_id=1}  ← 来自 EVALUATE Result
}
```

### 3.1 Executor 入口: `executeExecutionMotion()` → `executeSingleArmPhases()`

```
输入: plan_info_a (含 object_id, action_comp.type, traj_id)
处理:
  Step 0: trajSegmentParser(plan_info) → 从 ExecHolder 提取 6 段轨迹
  Step 1-5: 按顺序执行 5 个 Phase
```

### 3.2 trajSegmentParser() — 轨迹段查找

```
输入: PlanOneInfo {object_id=5, action_comp.type="BOTH"}

解析 type:
  "BOTH" → need_grasp=true, need_place=true → 需要 6 段
  "GRASP" → need_grasp=true → 需要 3 段
  "PLACE" → need_place=true → 需要 3 段

查找 (通过 findExecTrajBySegmentType):
  [0] GRASP + FREE_SPACE(0)   → 从 oneArmExecTrajHolder 搜索 ← ✅ 找到
  [1] GRASP_LINEAR + SEG1(1)  → 从 oneArmExecTrajHolder 搜索 ← ✅ 找到 (evaluate 阶段复制的)
  [2] GRASP_LINEAR + SEG2(2)  → 从 oneArmExecTrajHolder 搜索 ← ✅ 找到
  [3] PLACE + FREE_SPACE(0)   → 从 oneArmExecTrajHolder 搜索 ← ✅ 找到
  [4] PLACE_LINEAR + SEG1(1)  → 从 oneArmExecTrajHolder 搜索 ← ✅ 找到 (evaluate 阶段复制的)
  [5] PLACE_LINEAR + SEG2(2)  → 从 oneArmExecTrajHolder 搜索 ← ✅ 找到

结果: segments=6 → 全部找到, 进入 executeSingleArmPhases()
```

### 3.3 executeSingleArmPhases() — 5 阶段执行 (正常情况)

```
前提: trajSegmentParser 返回 6 段 (traj_execute_holder_[0..5])

Phase 1: Grasp 接近
  轨迹: mergeTrajSegments({0, 1}) = GRASP_FREE + GRASP_LINEAR_SEG1
  含义: q_current → q_grasp_offset → q_grasp_target
  执行: sendTrajWithRetry(arm, traj)

Phase 2: Gripper 关闭
  动作: callGripperService(arm, false)  // CLOSE
  含义: 在 q_grasp_target 处闭合夹爪抓取物体

Phase 3: Grasp 撤离 + Place 接近
  轨迹: mergeTrajSegments({2, 3, 4}) = GRASP_SEG2 + PLACE_FREE + PLACE_SEG1
  含义: q_grasp_target → q_grasp_offset → q_place_offset → q_place_target
  执行: sendTrajWithRetry(arm, traj)

Phase 4: Gripper 打开
  动作: callGripperService(arm, true)  // OPEN
  含义: 在 q_place_target 处松开夹爪放置物体

Phase 5: Place 撤离
  轨迹: traj_execute_holder_[5] = PLACE_SEG2
  含义: q_place_target → q_place_offset
  执行: sendTrajWithRetry(arm, traj)
```

---

## 4. 6 段轨迹链完整图示

```
Phase 1                    Phase 2      Phase 3                                    Phase 4      Phase 5
├─────────────────────────┤├──────────┤├──────────────────────────────────────────┤├──────────┤├──────────────┤

q_current ──FREE──→ q_grasp_offset ──SEG1──→ q_grasp_target [GRIP_CLOSE]
                                              q_grasp_target ──SEG2──→ q_grasp_offset
                                                                       q_grasp_offset ──FREE──→ q_place_offset
                                                                                                 q_place_offset ──SEG1──→ q_place_target [GRIP_OPEN]
                                                                                                                          q_place_target ──SEG2──→ q_place_offset

段号:   [0] GRASP_FREE      [1] GRASP_SEG1     [2] GRASP_SEG2     [3] PLACE_FREE      [4] PLACE_SEG1     [5] PLACE_SEG2
来源:   evaluate RRT*       init Cartesian      init Cartesian      evaluate RRT*       init Cartesian     init Cartesian
存储:   oneArmExecTrajHolder                                        oneArmExecTrajHolder
        (evaluate 新规划)    (evaluate 从 linearTrajHolder 复制)      (evaluate 新规划)    (evaluate 从 linearTrajHolder 复制)
```

---

## 5. 已修复问题记录

### 5.1 [已修复] Place evaluate variant 缺失 (2026-02-09)

**根因**: `place_module.cpp::evaluate()` Step 2a 只提取了 `traj_q_offsets`，遗漏了 `selected_variants` 提取。
导致 `ik_sorted.place_target_variant` 和 `place_offset_variant` 保持默认空字符串。
`planEvaluate()` 用 `"" + "_" + "" = "_"` 匹配，与 linearTrajHolder 中的 `"symmetric_symmetric"` 不匹配，复制 0 条 LINEAR 轨迹。

**修复内容**: 在 `place_module.cpp::evaluate()` 的 linearTrajHolder 扫描循环中:
1. 增加 `selected_variants` 从 PLACE SEG1 的 `pose_variant` 提取
2. 解析 `"symmetric_symmetric"` → `target="symmetric"` + `offset="symmetric"`
3. 用 `selected_target_variant` 过滤 ikJointsHolder (只取匹配变体的 IK)
4. 赋值 `ik_sorted.place_target_variant` / `place_offset_variant`

**修复后对比** (grasp ✅ vs place ✅):

| 步骤 | grasp_module evaluate | place_module evaluate |
|---|---|---|
| 提取 selected_variants | ✅ 从 SEG1 的 pose_variant | ✅ 从 SEG1 的 pose_variant |
| 提取 traj_q_offsets | ✅ 从 SEG2 的 q_traj_end | ✅ 从 SEG2 的 q_traj_end |
| 解析 variant | ✅ "original_original" → target+offset | ✅ "symmetric_symmetric" → target+offset |
| 过滤 IK by variant | ✅ pose_variant == selected_target_variant | ✅ pose_variant == selected_target_variant |
| 设置 target_variant | ✅ ik_sorted.grasp_target_variant | ✅ ik_sorted.place_target_variant |
| 设置 offset_variant | ✅ ik_sorted.grasp_offset_variant | ✅ ik_sorted.place_offset_variant |
| planEvaluate 匹配 | ✅ "original_original" → 复制2条 | ✅ "symmetric_symmetric" → 复制2条 |
