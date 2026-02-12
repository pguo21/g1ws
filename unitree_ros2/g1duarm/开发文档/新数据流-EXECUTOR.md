# G1 Motion Executor — 完整数据流文档 (V4.0)

> 生成时间: 2025 年  
> 源文件: `g1_motion_executor.cpp`, `grasp_module.cpp`, `place_module.cpp`, `semantic_modules.cpp`

---

## 1. 架构总览

```
┌──────────────────────────────────────────────────────┐
│                 Task Layer (上游)                     │
│  发送 PlanMotionAction Goal → Executor               │
│  发送 ExecutionMotionAction Goal → Executor           │
└────────────────────┬─────────────────────────────────┘
                     │ Action Goal/Result
                     ▼
┌──────────────────────────────────────────────────────┐
│              G1MotionExecutor (主节点)                │
│                                                      │
│  ┌─── PlanMotionAction ───┐  ┌─ ExecutionMotionAction ┐
│  │  stage=INIT → processInitStage()                   │
│  │  stage=EVALUATE → processEvaluateStage()           │
│  └────────────────────────┘  │                        │
│                              │ executeSingleArmPhases()│
│                              │ executeDualArmPhases()  │
│                              └────────────────────────┘
│                                                      │
│  ┌─ GraspModule ─┐  ┌─ PlaceModule ─┐               │
│  │ init()        │  │ init()         │               │
│  │ initMultiArm()│  │ initMultiArm() │               │
│  │ evaluate()    │  │ evaluate()     │               │
│  └───────────────┘  └────────────────┘               │
│                                                      │
│  ┌─ SemanticIKOptimal ─┐  ┌─ SemanticPathPlanning ──┐│
│  │ solveAllGraspCombos │  │ cartesianApproachOngoing ││
│  │ solveAllPlaceCombos │  │ quickPlanningValidate    ││
│  └─────────────────────┘  │ stagePre                 ││
│                           │ planEvaluate             ││
│                           │ planEvaluateDualArm      ││
│                           └──────────────────────────┘│
└──────────────────────────────────────────────────────┘
```

---

## 2. Holder 体系 (数据容器)

| Holder | 存储阶段 | 内容 | 生命周期 |
|---|---|---|---|
| **ikJointsHolder** | INIT | target IK 关节角 (7DOF) | INIT 写入, EVALUATE 读取 |
| **linearTrajHolder** | INIT | SEG1+SEG2 Cartesian 轨迹 | INIT 写入, EVALUATE 复制到 execHolder |
| **oneArmExecTrajHolder** | EVALUATE | FREE + LINEAR 执行轨迹 (7DOF) | EVALUATE 清空→写入, EXECUTE 读取 |
| **multiArmExecTrajHolder** | EVALUATE | 14DOF 融合执行轨迹 | EVALUATE 清空→写入, EXECUTE 读取 |
| **traj_execute_holder_** | EXECUTE | 排序后的 6 段/3 段轨迹数组 | trajSegmentParser 组装, Phase 1-5 消费 |

### 2.1 linearTrajHolder 条目字段

```cpp
TrajHolderEntry {
    info.object_info        // 物体信息
    info.action_info        // stage_id=1 (INIT)
    info.action_comp.type   // "GRASP" 或 "PLACE"
    info.action_comp.arm    // "LEFT" 或 "RIGHT"
    comp.traj_segment.segment_type  // LINEAR_SEG1=1 或 LINEAR_SEG2=2
    data                    // TrajData (轨迹点序列)
    data.q_traj_end         // 轨迹终点关节角
    pose_type               // "target" (SEG1) 或 "offset" (SEG2)
    pose_variant            // "target_variant_offset_variant" (例如 "original_original")
}
```

### 2.2 ikJointsHolder 条目字段

```cpp
IKJointsHolderEntry {
    stage_id, object_id, action_type, arm  // 检索键
    pose_type               // "target" (V4.0 只存 target)
    pose_variant            // "original" 或 "symmetric"
    data.positions           // 7DOF 关节角
    cost                    // IK 求解代价
}
```

### 2.3 pose_variant 格式规范

- **cartesianApproachOngoing** 存储时: 从 `segment_name` 解析
  - `segment_name` = `"grasp_ongoing_original_original"` → `pose_variant = "original_original"`
  - `segment_name` = `"place_ongoing_symmetric_symmetric"` → `pose_variant = "symmetric_symmetric"`
- **planEvaluate** 检索时: 构造 `expected_variant = target_variant + "_" + offset_variant`
  - 正确: `"original" + "_" + "original"` = `"original_original"` ✅ 匹配
  - **BUG**: `"" + "_" + ""` = `"_"` ❌ 不匹配任何条目

---

## 3. 完整执行流程

### 3.1 六段轨迹链 (BOTH 模式)

```
traj_execute_holder_[0]: GRASP_FREE    (q_current → q_grasp_offset) [RRT*]
traj_execute_holder_[1]: GRASP_LINEAR_SEG1 (q_grasp_offset → q_grasp_target) [Cartesian]
    ─── Phase 2: GRIPPER CLOSE ───
traj_execute_holder_[2]: GRASP_LINEAR_SEG2 (q_grasp_target → q_grasp_offset) [Cartesian]
traj_execute_holder_[3]: PLACE_FREE    (q_grasp_offset → q_place_offset) [RRT*]
traj_execute_holder_[4]: PLACE_LINEAR_SEG1 (q_place_offset → q_place_target) [Cartesian]
    ─── Phase 4: GRIPPER OPEN ───
traj_execute_holder_[5]: PLACE_LINEAR_SEG2 (q_place_target → q_place_offset) [Cartesian]
```

### 3.2 五阶段执行 (executeSingleArmPhases)

| Phase | FULL(6段) | GRASP-only(3段) | PLACE-only(3段) |
|---|---|---|---|
| Phase 1 | merge(traj[0]+traj[1]) | merge(traj[0]+traj[1]) | merge(traj[0]+traj[1]) |
| Phase 2 | GRIPPER CLOSE | GRIPPER CLOSE | GRIPPER OPEN |
| Phase 3 | merge(traj[2]+traj[3]+traj[4]) | traj[2] | traj[2] |
| Phase 4 | GRIPPER OPEN | skip | skip |
| Phase 5 | traj[5] | skip | skip |

---

## 4. PlanMotion — INIT 阶段详细流程

### 4.1 入口: `executePlanMotion()` (line 355)

```
Goal 接收 → stage="INIT" → processInitStage()
```

### 4.2 `processInitStage()` (line 631)

```
1. waitForJointStates() → q_current (7DOF or 14DOF)

2. 根据 action_comp.type 分支:
   ├── "GRASP"  → grasp_module_->init()
   ├── "PLACE"  → place_module_->init()
   └── "BOTH"   → grasp_module_->init()
                   → 构建 grasp_offset_map (从 grasp 结果提取 q_grasp_offset)
                   → 过滤 place_targets (只保留 grasp 成功的 object)
                   → place_module_->init(grasp_offset_map)

3. 输出: publishDebugInit(), exportIKInfoCSV(), exportInitHolderCSV()
```

### 4.3 `GraspModule::init()` (line 36)

```
Step 1: ik_optimal_->solveAllGraspCombos()
    输入: plan_targets, q_current, ik_solve_mode
    输出: all_combos (每个 object 的所有 pose variant 组合)
    副作用: 将 target IK 存入 ikJointsHolder

Step 2: 对每个 combo 进行 Cartesian + Free 规划
    对每个 collision-free combo:
    ├── cartesianApproachOngoing("GRASP", q_target, approach_distance)
    │   输出: q_offset, linear_pair (SEG1+SEG2)
    │   副作用: SEG1/SEG2 存入 linearTrajHolder
    │           pose_variant = "target_variant_offset_variant"
    └── quickPlanningValidate(q_current → q_offset) [RRT_CONNECT]
        输出: free_plan_success

Step 3: 选择最佳 combo (collision_free + linear_ok + free_ok + min cost)
    ├── 选中: 保留 linearTrajHolder 中对应的 SEG1/SEG2
    └── 未选中: 从 linearTrajHolder 删除对应的 SEG1/SEG2

Step 4: 构建 ObjectIKSorted 结果
    ik_sorted.grasp_target_variant = best_combo->target_variant  ← ✅ 正确设置
    ik_sorted.grasp_offset_variant = best_combo->offset_variant  ← ✅ 正确设置
    ik_sorted.q_grasp_target = best_combo->q_target
    ik_sorted.q_grasp_offset = best_combo->q_offset

返回: GraspModuleResult { object_ik_sorted, plan_msgs }
```

### 4.4 `PlaceModule::init()` (line 36)

```
与 GraspModule::init() 对称:

Step 1: ik_optimal_->solveAllPlaceCombos(plan_targets, grasp_offset_map)
Step 2: cartesianApproachOngoing("PLACE", ...) + quickPlanningValidate(grasp_offset → place_offset)
Step 3: 选择最佳 combo
Step 4: 构建 ObjectIKSorted
    ik_sorted.place_target_variant = best_combo->target_variant  ← ✅ 正确设置
    ik_sorted.place_offset_variant = best_combo->offset_variant  ← ✅ 正确设置

返回: PlaceModuleResult { object_ik_sorted, plan_msgs }
```

---

## 5. PlanMotion — EVALUATE 阶段详细流程

### 5.1 `processEvaluateStage()` (line 804)

```
1. waitForJointStates() → q_current

2. 清空执行轨迹缓存 (oneArmExecTrajHolder 或 multiArmExecTrajHolder)

3. 根据 action_comp.type 分支:
   ├── "GRASP"  → grasp_module_->evaluate()
   ├── "PLACE"  → place_module_->evaluate()
   └── "BOTH"   → grasp_module_->evaluate(q_current)
                   → getGraspExpectedQFinal() → q_for_place
                   → place_module_->evaluate(q_for_place)

4. 构建 PlanOneInfo 汇总 (每个 object 一个 summary)
5. 输出: publishDebugEvaluate(), exportTrajInfoCSV(), exportEvaluateHolderCSV()
```

### 5.2 `GraspModule::evaluate()` (line 313) — ✅ 正常工作

```
Step 1: 提取 target_object_ids 和 object_arm_map

Step 2: 从 Holder 检索 IK 解
    ├── 2a. 扫描 linearTrajHolder 提取 selected_variants + traj_q_offsets
    │   for (entry in linearTrajHolder):
    │       if entry.type == "GRASP":
    │           if SEG1 → selected_variants[obj_id] = entry.pose_variant  ← ✅ 提取
    │           if SEG2 → traj_q_offsets[obj_id] = entry.data.q_traj_end  ← ✅ 提取
    │
    ├── 2b. 解析 variant: "original_original" → target="original", offset="original"
    │
    ├── 2c. 从 ikJointsHolder 获取匹配 selected_target_variant 的 target IK
    │   ik_sorted.grasp_target_variant = ik_entry.pose_variant  ← ✅ 设置
    │
    └── 2d. 从 traj_q_offsets 获取 q_offset
        ik_sorted.grasp_offset_variant = selected_offset_variant  ← ✅ 设置

Step 3: Single-arm 规划
    path_planning_->planEvaluate(
        "GRASP", arm, stage, q_current, q_offset, q_target,
        object_info, action_info, arm_num,
        ik_sorted.grasp_target_variant,   ← ✅ "original"
        ik_sorted.grasp_offset_variant    ← ✅ "original"
    )
    
    planEvaluate 内部:
    ├── stagePre(): RRT* q_current → q_offset → 存入 oneArmExecTrajHolder (FREE_SPACE)
    └── 从 linearTrajHolder 复制 LINEAR:
        expected_variant = "original" + "_" + "original" = "original_original"  ✅ 匹配
        → 复制 SEG1 + SEG2 到 oneArmExecTrajHolder
```

### 5.3 `PlaceModule::evaluate()` (line 312) — ❌ BUG

```
Step 1: 提取 target_object_ids 和 object_arm_map  (与 grasp 相同)

Step 2: 从 Holder 检索 IK 解
    ├── 2a. 扫描 linearTrajHolder (但 ⚠️ 只提取 q_offset, 不提取 variant)
    │   for (entry in linearTrajHolder):
    │       if entry.type == "PLACE":
    │           if SEG2 → traj_q_offsets[obj_id] = entry.data.q_traj_end  ← ✅ 提取
    │           ⚠️ 没有提取 selected_variants!  ← ❌ 缺失
    │
    ├── 2b. ❌ 没有 variant 解析步骤
    │
    ├── 2c. 从 ikJointsHolder 获取 target IK
    │   ik_sorted.place_target_variant = ""   ← ❌ 从未设置，保持默认空串
    │
    └── 2d. 从 traj_q_offsets 获取 q_offset
        ik_sorted.place_offset_variant = ""   ← ❌ 从未设置，保持默认空串

Step 3: Single-arm 规划
    path_planning_->planEvaluate(
        "PLACE", arm, stage, q_for_place, q_offset, q_target,
        object_info, action_info, arm_num,
        ik_sorted.place_target_variant,   ← ❌ ""
        ik_sorted.place_offset_variant    ← ❌ ""
    )
    
    planEvaluate 内部:
    ├── stagePre(): RRT* q_for_place → q_offset → 存入 oneArmExecTrajHolder (FREE_SPACE)  ✅
    └── 从 linearTrajHolder 复制 LINEAR:
        expected_variant = "" + "_" + "" = "_"  ← ❌ 不匹配 "symmetric_symmetric"
        → Copied 0 linear trajectories  ← ❌ PLACE_LINEAR_SEG1/SEG2 缺失!
```

### 5.4 `getGraspExpectedQFinal()` (line 2465)

```
目的: 获取 GRASP 完成后的预期位置 (q_grasp_offset)，作为 PLACE evaluate 的起点

检索路径:
1. 优先从 oneArmExecTrajHolder 查找 GRASP_LINEAR SEG2 的 q_traj_end
2. 后备从 linearTrajHolder 查找 GRASP SEG2 的 q_traj_end

返回: q_grasp_offset (GRASP 结束位置 = PLACE 起始位置)
```

---

## 6. ExecutionMotion — EXECUTE 阶段详细流程

### 6.1 `executeExecutionMotion()` (line 489)

```
Goal 接收 → arm_num 判断:
├── "single" → executeSingleArmPhases(arm, plan_info_a)
└── "multi"  → executeDualArmPhases(plan_info_a, plan_info_b)
```

### 6.2 `executeSingleArmPhases()` (line 1342)

```
1. trajSegmentParser(plan_info)
   → 从 oneArmExecTrajHolder/multiArmExecTrajHolder 组装 traj_execute_holder_
   → 返回 segments 数量 (3 或 6)

2. 判断模式:
   ├── GRASP-only: segments=3, type 含 GRASP
   ├── PLACE-only: segments=3, type 含 PLACE  
   └── FULL: segments=6

3. Phase 1-5 执行 (见 §3.2 表)
```

### 6.3 `trajSegmentParser()` (line 1128)

```
清空 traj_execute_holder_

根据 action_type 确定需要的段:
├── need_grasp = (BOTH || GRASP)
└── need_place = (BOTH || PLACE)

查找轨迹 (findExecTrajBySegmentType):
├── GRASP_FREE (FREE_SPACE=0) → traj_execute_holder_[0]
├── GRASP_LINEAR (LINEAR_SEG1=1) → traj_execute_holder_[1]
├── GRASP_LINEAR (LINEAR_SEG2=2) → traj_execute_holder_[2]
├── PLACE_FREE (FREE_SPACE=0) → traj_execute_holder_[3]
├── PLACE_LINEAR (LINEAR_SEG1=1) → traj_execute_holder_[4]  ← ❌ 当前找不到
└── PLACE_LINEAR (LINEAR_SEG2=2) → traj_execute_holder_[5]  ← ❌ 当前找不到

如果任何必需段缺失 → 返回 0 (失败)
```

---

## 7. planEvaluate() 详细流程 (semantic_modules.cpp:2657)

```
输入: action_type, arm, stage, q_start, q_offset, q_target,
      object_info, action_info, arm_num,
      target_variant, offset_variant

Step 1: stagePre (FREE_SPACE)
    RRT* 规划 q_start → q_offset
    → 存入 oneArmExecTrajHolder (或 multiArmExecTrajHolder)

Step 2: 从 linearTrajHolder 复制 LINEAR 轨迹
    检索条件: stage_id=1, object_id, action_type(GRASP/PLACE), arm
    
    构造匹配键: expected_variant = target_variant + "_" + offset_variant
    
    遍历 linearTrajHolder:
        if entry matches (obj, action, arm, expected_variant):
            复制到 execHolder
            更新 action_comp.type = action_upper + "_LINEAR"
    
    输出日志: "Copied N linear trajectories"
```

---

## 8. cartesianApproachOngoing() 详细流程 (semantic_modules.cpp:2416)

```
输入: action_type, arm, stage, q_target, approach_distance,
      object_info, action_info, segment_name, q_offset_out

Step 1: planner_->planCartesianApproach(arm, q_target, approach_distance)
    FK(q_target) → TCP pose → 沿 Z 后退 approach_distance → computeCartesianPath
    输出: q_offset, seg1_trajectory, seg2_trajectory, fraction

Step 2: 输出 q_offset_out = approach_result.q_offset

Step 3: 解析 variant (从 segment_name)
    "grasp_ongoing_original_original" → target_variant="original", offset_variant="original"

Step 4: 存储 SEG1 (offset → target)
    entry_seg1.pose_variant = target_variant + "_" + offset_variant  (如 "original_original")
    → addWithStats to linearTrajHolder

Step 5: 存储 SEG2 (target → offset)
    entry_seg2.pose_variant = target_variant + "_" + offset_variant
    entry_seg2.data.q_traj_end = q_offset  (SEG2 终点 = offset 位)
    → addWithStats to linearTrajHolder
```

---

## 9. 当前 BUG 根因分析

### 问题

运行时日志:
```
[planEvaluate] Looking for LINEAR trajectories with pose_variant='_'
[planEvaluate] Copied 0 linear trajectories
[trajSegmentParser] Missing: PLACE_LINEAR_SEG1 PLACE_LINEAR_SEG2
```

### 根因

**`place_module.cpp::evaluate()` 第 362-380 行**：扫描 linearTrajHolder 时只提取 `traj_q_offsets`，但不提取 `selected_variants`。

对比 `grasp_module.cpp::evaluate()` 第 359-405 行：同时提取了 `selected_variants` 和 `traj_q_offsets`。

### 数据流断裂点

```
INIT 阶段: cartesianApproachOngoing → linearTrajHolder 存入 pose_variant="symmetric_symmetric" ✅
                                                             ↓
EVALUATE 阶段: PlaceModule::evaluate() 扫描 linearTrajHolder  
    → 只取 traj_q_offsets (SEG2 endpoint)                    ✅
    → ⚠️ 不取 selected_variants (SEG1 pose_variant)          ❌ 缺失
                                                             ↓
    → ik_sorted.place_target_variant = ""                     ❌
    → ik_sorted.place_offset_variant = ""                     ❌
                                                             ↓
planEvaluate(target_variant="", offset_variant="")           ❌
    → expected_variant = "" + "_" + "" = "_"                  ❌
    → 0 matches in linearTrajHolder                           ❌
```

### 修复方案

在 `place_module.cpp::evaluate()` 中，模仿 `grasp_module.cpp::evaluate()` 的做法：

1. 在扫描 linearTrajHolder 的循环中，同时提取 SEG1 的 `pose_variant` 到 `selected_variants` map
2. 解析 `"target_offset"` 格式为 `selected_target_variant` 和 `selected_offset_variant`
3. 在构建 `ik_sorted` 时设置 `place_target_variant` 和 `place_offset_variant`

---

## 10. Holder 写入/读取时序总览

```
时间 →  INIT                     EVALUATE                    EXECUTE
        ════                     ════════                    ═══════
   
   ikJointsHolder:
     [写入] solveAllGraspCombos    [读取] grasp evaluate
     [写入] solveAllPlaceCombos    [读取] place evaluate
   
   linearTrajHolder:
     [写入] cartesianApproachOngoing (GRASP SEG1/SEG2)
     [写入] cartesianApproachOngoing (PLACE SEG1/SEG2)
     [清理] 删除未选中 combo 的轨迹
                                  [读取] grasp evaluate 提取 variant + q_offset
                                  [读取] place evaluate 提取 q_offset (variant缺失!)
                                  [复制] planEvaluate → execHolder

   oneArmExecTrajHolder:
                                  [清空] processEvaluateStage 开始时
                                  [写入] planEvaluate stagePre (GRASP FREE)
                                  [写入] planEvaluate 复制 GRASP LINEAR SEG1/SEG2
                                  [写入] planEvaluate stagePre (PLACE FREE)
                                  [写入] planEvaluate 复制 PLACE LINEAR SEG1/SEG2 (目前失败!)
                                                            [读取] trajSegmentParser
                                                            [读取] findExecTrajBySegmentType

   traj_execute_holder_:
                                                            [组装] trajSegmentParser
                                                            [消费] Phase 1-5
```

---

## 11. 方法索引 (g1_motion_executor.cpp ~3213 行)

| 方法 | 行号 | 用途 |
|---|---|---|
| `initialize()` | ~100 | 节点初始化, 创建 Action Server/Client |
| `handlePlanMotionGoal()` | 313 | PlanMotion 目标验证 |
| `executePlanMotion()` | 355 | PlanMotion 执行入口, 分派 INIT/EVALUATE |
| `handleExecutionMotionGoal()` | 410 | ExecutionMotion 目标验证 |
| `executeExecutionMotion()` | 489 | ExecutionMotion 执行入口, 分派 single/multi |
| `jointStateCallback()` | 615 | joint_states 订阅回调 |
| `processInitStage()` | 631 | INIT 阶段主处理 |
| `processEvaluateStage()` | 804 | EVALUATE 阶段主处理 |
| `findExecTrajByTrajId()` | 1035 | 按 traj_id 查找 execHolder |
| `findExecTraj()` | 1041 | 按 stage_id+obj_id+type 查找 |
| `findExecTrajBySegmentType()` | 1047 | 按 obj_id+type+seg_type 查找 |
| `eraseExecTrajByTrajId()` | 1110 | 删除 execHolder 条目 |
| `clearExecHolderStage()` | 1117 | 清空 stage 的所有条目 |
| `trajSegmentParser()` | 1128 | 组装 6 段/3 段执行轨迹 |
| `parseDualArmTrajectories()` | 1293 | 14DOF 轨迹组装 |
| `executeSingleArmPhases()` | 1342 | 单臂 5 阶段执行 |
| `executeDualArmPhases()` | 1660 | 双臂 5 阶段执行 |
| `getGraspExpectedQFinal()` | 2465 | 获取 GRASP 结束位置 |
| `validatePlaceStart()` | 2548 | 验证 PLACE 起点 |
| `publishDebugInit()` | ~2600 | Debug 话题发布 |
| `publishDebugEvaluate()` | ~2650 | Debug 话题发布 |
| `exportIKInfoCSV()` | ~2700 | CSV 导出 |
| `exportTrajInfoCSV()` | ~2750 | CSV 导出 |
| `exportInitHolderCSV()` | ~2800 | CSV 导出 |
| `exportEvaluateHolderCSV()` | ~2850 | CSV 导出 |

## 12. 方法索引 (grasp_module.cpp ~928 行)

| 方法 | 行号 | 用途 |
|---|---|---|
| `GraspModule()` | 20 | 构造函数, 创建 ik_optimal_ + path_planning_ |
| `init()` | 36 | INIT 阶段: IK→Cartesian→Free→选最佳 |
| `initMultiArm()` | ~670 | INIT 阶段 multi 模式 |
| `evaluate()` | 313 | EVALUATE 阶段: 提取 variant+IK→planEvaluate |
| `sendFeedback()` | ~650 | 发布反馈 |

## 13. 方法索引 (place_module.cpp ~887 行)

| 方法 | 行号 | 用途 |
|---|---|---|
| `PlaceModule()` | 20 | 构造函数 |
| `init()` | 36 | INIT 阶段 (与 GraspModule 对称) |
| `initMultiArm()` | ~670 | INIT 阶段 multi 模式 |
| `evaluate()` | 312 | EVALUATE 阶段 (**BUG: 不提取 variant**) |
| `sendFeedback()` | ~590 | 发布反馈 |

## 14. 方法索引 (semantic_modules.cpp ~3117 行)

| 方法 | 行号 | 用途 |
|---|---|---|
| `cartesianApproachOngoing()` | 2416 | V4.0: computeCartesianPath 生成 SEG1+SEG2 |
| `stagePre()` | 2550 | EVALUATE 用: RRT* q_start→q_offset |
| `planEvaluate()` | 2657 | EVALUATE 用: FREE + 复制 LINEAR |
| `planEvaluateDualArm()` | 2810 | EVALUATE 用: 14DOF 融合 |
| `quickPlanningValidate()` | ~1500 | INIT 用: 快速验证路径可行性 |
| `solveAllGraspCombos()` | ~1300 | 所有 GRASP combo IK 求解 |
| `solveAllPlaceCombos()` | ~1400 | 所有 PLACE combo IK 求解 |
