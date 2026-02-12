# Task Layer 与 Executor Layer 完整数据流

> 版本: V4.1  
> 日期: 2026-02-03  
> 基于真实代码接口分析 + 用户校验 + 代码实现验证

---

## 一、接口总览

### 1.1 Action 接口

| Action | 方向 | 功能 |
|--------|------|------|
| `/plan_motion_action` (PlanMotion) | Task → Executor | IK求解 / 轨迹规划 |
| `/execution_motion_action` (ExecutionMotion) | Task → Executor | 轨迹执行 |

### 1.2 Service 接口

| Service | 方向 | 功能 |
|---------|------|------|
| `/back_to_gp` (Back2GPState) | Task → Executor | 复位到 General Pose |

---

## 二、PlanMotion Action 数据流

### 2.1 PlanMotion.Goal (Task → Executor)

```
PlanMotionAction_Client_.goal(header, action_INFO, action_COMP, plan_target[])
```

**消息结构 (PlanMotion.action):**
```
PlanMotion.Goal
├── header (std_msgs/Header)
├── action_info (ActionInfo)
│   ├── scene_id: int32
│   ├── stage_id: int32
│   └── op_id: int32
├── action_comp (ActionComp)
│   ├── type: string      # "GRASP" / "PLACE" / "BOTH"
│   ├── stage: string     # "INIT" / "EVALUATE"
│   └── arm: string       # "LEFT" / "RIGHT" / "DUAL"
└── plan_target[] (PlanTarget[])   ⬅️ 统一数组，包含 grasp + place
```

**重要:** `plan_target[]` 是**单一数组**，通过 `action_type` 字段区分 grasp/place。

### 2.2 PlanTarget 结构

```
PlanTarget
├── object_info (ObjectInfo)
│   ├── object_id: int32
│   └── object_class (ObjectClass)
│       ├── name: string
│       └── type: string
├── object_pose: geometry_msgs/PoseStamped
├── pose_type: string           # "target" / "offset"
├── action_type: string         # "grasp" / "place"
├── pose_variant: string        # "original" / "symmetric"
├── arm: string                 # "LEFT" / "RIGHT"
├── h_offset_enable: bool
└── h_offset_distance: float64
```

### 2.3 Stage 1 INIT 阶段的 plan_target[] 分块结构

```
plan_target[]:
├── Block 1: Grasp Target Poses
│   └── (orig_1, sym_1, orig_2, sym_2, ...)  成对排列
├── Block 2: Grasp Offset Poses
│   └── (orig_1, sym_1, orig_2, sym_2, ...)  成对排列
├── Block 3: Place Target Poses
│   └── (target_1, target_2, ...)  无 symmetric
└── Block 4: Place Offset Poses
    └── (offset_1, offset_2, ...)  无 symmetric
```

### 2.4 Stage 2 EVALUATE 阶段的 plan_target[] 结构

**单臂模式 (arm="LEFT" 或 "RIGHT"):**
```
plan_target[] (单物体 4 点):
├── grasp_target     (action_type="grasp", pose_type="target")
├── grasp_target_sym (action_type="grasp", pose_type="target", pose_variant="symmetric") [可选]
├── grasp_offset     (action_type="grasp", pose_type="offset")
├── grasp_offset_sym (action_type="grasp", pose_type="offset", pose_variant="symmetric") [可选]
├── place_target     (action_type="place", pose_type="target")
└── place_offset     (action_type="place", pose_type="offset")
```

**双臂模式 (arm="DUAL"):**
```
plan_target[] (2个物体共 8 点):
├── [物体A - 左臂] grasp_target, grasp_offset, place_target, place_offset
└── [物体B - 右臂] grasp_target, grasp_offset, place_target, place_offset
```

**Executor 处理流程:**
1. 用 grasp_target/grasp_target_sym 和 place_target 做 Free Space 规划
2. 用 object_id 和其他信息定位 INIT 阶段规划好的 offset 相关 Pilz Linear 轨迹
3. 准备好当前物体的完整轨迹

### 2.5 PlanMotion.Result (Executor → Task)

```
PlanMotion.Result
├── header (std_msgs/Header)
├── action_info (ActionInfo)
├── object_ik_sorted[] (ObjectIKSorted[])  # INIT 阶段返回
├── plan_msg[] (PlanMsg[])                 # 两个阶段都返回
└── plan_info[] (PlanOneInfo[])            # EVALUATE 阶段返回
```

**阶段返回内容:**

| 阶段 | object_ik_sorted[] | plan_msg[] | plan_info[] |
|------|-------------------|------------|-------------|
| INIT | ✅ IK排序结果 | ✅ 快速规划信息 | ❌ 空 |
| EVALUATE | ❌ 空 | ✅ 精细规划信息 | ✅ 轨迹索引信息 |

**DUAL 模式 EVALUATE 返回:**
- 返回两个物体的信息
- 返回一段 14DOF 的轨迹信息

### 2.6 ObjectIKSorted 结构

**Task Layer 只关心的字段:**
- `ik_success`: bool - IK 是否成功
- `object_info.object_id`: 物体 ID
- `sort_cost`: float64 - **排序代价 (grasp + place 总代价)**
- `grasp_target_variant`: string - 选中的 grasp target 变体
- `grasp_offset_variant`: string - 选中的 grasp offset 变体

**Task Layer 不处理:**
- 所有 `q_*` 关节角数据 (存储在 Executor 的 `ikJoints_Holder`)
- 所有 `ik_*_comp` 代价分量 (只用 `sort_cost`)

### 2.7 PlanMsg 结构

```
PlanMsg
├── success: bool
├── object_info (ObjectInfo)
├── action_info (ActionInfo)
├── action_comp (ActionComp)
└── plan_info
    ├── traj_planner: string
    ├── plan_time: float64
    ├── traj_distance: float64
    └── traj_id: int32
```

### 2.8 PlanOneInfo 结构

```
PlanOneInfo
├── object_info (ObjectInfo)
├── action_info (ActionInfo)
├── action_comp (ActionComp)
├── traj_id: int32              # Executor 内部轨迹缓存 ID
├── traj_planner: string
├── plan_time: float64
└── traj_distance: float64
```

**Task Layer 只是传递 `PlanOneInfo`，不解析内部数据**

### 2.9 数据记录与调试输出

#### 2.9.1 Task Layer CSV 输出

**轨迹信息存储 (`trajInfo_saver()`):**
- 触发时机: 接收到 `PlanMsg` & `PlanOneInfo` 后 (INIT 和 EVALUATE 阶段都需要)
- 输出文件: `trajectory_task_information.csv`
- 内容: 分不同 stage 和不同物体的轨迹信息
- 行为: 输出 CSV 后清空内部缓存

**IK 信息存储 (`ikInfo_saver()`):**
- 触发时机: 接收到 `object_ik_sorted[]` 后 (INIT 阶段)
- 输出文件: `iksolve_task_information.csv`
- 内容: 每个物体的 IK 求解信息
- 行为: 输出 CSV 后清空内部缓存

#### 2.9.2 Executor Layer CSV 输出

**触发时机:** 
- Task Layer 输出最后一条 `PlanOneInfo` (通过检索 Task 发布的物体数量判定)
- 且 ControlROS 反馈执行完毕后

**输出文件:**
- `trajectory_executor_information.csv`: traj_Holder 中的轨迹信息 (不含 traj_data)
- `iksolve_executor_information.csv`: ikJoints_Holder 中的 IK 信息 (不含 q_* 数据)

#### 2.9.3 CSV 输出路径

```
g1duarm/src/output/
├── trajectory_task_information_YYYY-MM-DD_HH-MM-SS.csv
├── iksolve_task_information_YYYY-MM-DD_HH-MM-SS.csv
├── trajectory_executor_information_YYYY-MM-DD_HH-MM-SS.csv
└── iksolve_executor_information_YYYY-MM-DD_HH-MM-SS.csv
```

#### 2.9.4 Debug Topic

**Task Layer Debug Topics:**
- `/task_debug/plan_motion_goal` - PlanMotion.Goal 发送时
- `/task_debug/plan_motion_result` - PlanMotion.Result 接收时
- `/task_debug/execution_motion_goal` - ExecutionMotion.Goal 发送时
- `/task_debug/execution_motion_result` - ExecutionMotion.Result 接收时

**Executor Layer Debug Topics:**
- `/executor_debug/init_stage` - INIT 阶段处理数据
- `/executor_debug/evaluate_stage` - EVALUATE 阶段处理数据
- `/executor_debug/execution` - 执行阶段数据

**特点:**
- 不在 Terminal 显示输出
- 由专门的 test 文件订阅采集数据
- 用于观察数据流和调试

---

## 三、ExecutionMotion Action 数据流

### 3.1 ExecutionMotion.Goal (Task → Executor)

```
ExecutionMotion.Goal
├── header[i]
└── plan_info[i] (PlanOneInfo)
```

**关键理解:**
- 每个 `plan_info` 包含**一个物体的完整抓放任务** (grasp + place)
- Executor 根据 `traj_id` 从 `traj_Holder` 提取轨迹
- `type_A` / `type_B` 用于区分单臂和双臂执行，检查 14DOF 或 7DOF/8DOF:
  - 单臂: 只有 7/8DOF
  - 双臂: 14DOF 起步

### 3.2 ExecutionMotion.Result (Executor → Task)

```
ExecutionMotion.Result
├── header[i]
└── execute_msg[i] (ExecuteMsg)
    ├── success: bool
    └── plan_info
```

---

## 四、Executor 内部数据存储 (Task 不接触)

### 4.1 Holder 体系

| Holder | 用途 | 生命周期 |
|--------|------|----------|
| `ikJoints_Holder` | IK 关节角存储 | stage_id 绑定 |
| `linear_traj_Holder` | INIT 阶段线性轨迹 | 当前物体任务 |
| `free_traj_Holder` | EVALUATE 阶段自由空间轨迹 | 当前物体任务 |
| `traj_Holder` | 面向 ExecutionMotion 的轨迹 | 当前物体任务 |
| `traj_execute_Holder` | 分段执行轨迹 | 当前 Goal |

### 4.2 Task Layer 的数据边界

**Task Layer 完全不接触:**
1. ❌ 关节角数据 (`q_*`) - 全在 Executor Holder
2. ❌ 轨迹点数据 (`traj_data`) - 全在 Executor Holder
3. ❌ IK 代价分量 - 只用 `sort_cost`
4. ❌ 轨迹分段信息 (`traj_segment`) - Executor 内部处理

**Task Layer 只传递不处理:**
1. `PlanOneInfo` - 原样从 EVALUATE 结果传给 ExecutionMotion
2. `traj_id` - 不解析，只作为 Executor 内部索引

---

## 五、完整执行流程

### Stage 1: Points Allocation + IK Sorting

```
┌─────────────────────────────────────────────────────────────────────┐
│ Task Layer                                                           │
│                                                                      │
│  1. handlePTS(): 构建 glist/plist (含 symmetric, offset)            │
│  2. assignedPTS(): 分配到 LEFT_ZONE / RIGHT_ZONE                    │
│                                                                      │
│  3. 对每个 Zone 调用 _plan_motion_init_zone():                      │
│     ┌──────────────────────────────────────────────────────────┐    │
│     │ 构建 targets[] (4 个 Block):                             │    │
│     │  Block 1: glist_target (orig_1, sym_1, orig_2, sym_2...) │    │
│     │  Block 2: glist_offset (orig_1, sym_1, orig_2, sym_2...) │    │
│     │  Block 3: plist_target (target_1, target_2, ...)         │    │
│     │  Block 4: plist_offset (offset_1, offset_2, ...)         │    │
│     └──────────────────────────────────────────────────────────┘    │
│                              ↓                                       │
│     _convert_to_plan_targets(): targets[] → PlanTarget[]             │
└─────────────────────────────────────────────────────────────────────┘
                               ↓
                    PlanMotion.Goal
                    ├── action_comp.stage = "INIT"
                    ├── action_comp.type = "BOTH"
                    ├── action_comp.arm = "LEFT"/"RIGHT"
                    └── plan_target[] (4 Blocks, grasp+place 通过 action_type 区分)
                               ↓
┌─────────────────────────────────────────────────────────────────────┐
│ Executor Layer (g1_motion_executor.cpp)                             │
│                                                                      │
│  processInitStage():                                                │
│    1. 根据 action_comp.type 调用对应模块                            │
│       - type="BOTH": graspModule.init() + placeModule.init()        │
│       - type="GRASP": 只调用 graspModule.init()                     │
│       - type="PLACE": 只调用 placeModule.init()                     │
│    2. 计算每个 object 的 sort_cost = grasp_cost + place_cost        │
│    3. IK 解存入 ikJoints_Holder (内部缓存)                         │
│    4. 快速规划结果存入 linear_traj_Holder                          │
│    5. 返回:                                                         │
│       - object_ik_sorted[]: IK 排序结果                            │
│       - plan_msg[]: 快速规划信息 (plan_linear_Msg)                 │
└─────────────────────────────────────────────────────────────────────┘
                               ↓
                    PlanMotion.Result
                    ├── object_ik_sorted[] (ObjectIKSorted[])
                    └── plan_msg[] (PlanMsg[])
                               ↓
┌─────────────────────────────────────────────────────────────────────┐
│ Task Layer                                                           │
│                                                                      │
│  4. reorder_by_ik_cost():                                           │
│     - 按 sort_cost 升序排列                                        │
│     - 根据 grasp_target_variant/grasp_offset_variant               │
│       保留选中变体，移除未选中变体                                  │
│     - 同步过滤 glist_target, glist_offset, plist_target, plist_offset│
│                                                                      │
│  5. IK 失败的物体移到 double_check zone                            │
└─────────────────────────────────────────────────────────────────────┘
```

### Stage 2: Arms Execution

```
┌─────────────────────────────────────────────────────────────────────┐
│ Task Layer                                                           │
│                                                                      │
│  1. _arm_single() 或 _arm_dual():                                   │
│     从 Zone 按排序顺序取出 (grasp_item, place_item) 配对            │
│                                                                      │
│  2. 构建 EVALUATE 请求 (单物体 4 点):                              │
│     ┌──────────────────────────────────────────────────────────┐    │
│     │ 单臂模式:                                                │    │
│     │   - grasp_target / grasp_target_sym                      │    │
│     │   - grasp_offset / grasp_offset_sym                      │    │
│     │   - place_target                                         │    │
│     │   - place_offset                                         │    │
│     │                                                          │    │
│     │ 双臂模式 (DUAL):                                         │    │
│     │   - 输入 2 个物体的信息                                  │    │
│     │   - Executor 做 14DOF 规划                               │    │
│     └──────────────────────────────────────────────────────────┘    │
│                              ↓                                       │
│     _convert_to_plan_targets(): 转换为 PlanTarget[]                 │
└─────────────────────────────────────────────────────────────────────┘
                               ↓
                    PlanMotion.Goal
                    ├── action_comp.stage = "EVALUATE"
                    ├── action_comp.type = "BOTH"
                    ├── action_comp.arm = "LEFT"/"RIGHT"/"DUAL"
                    └── plan_target[] (4 点或 8 点)
                               ↓
┌─────────────────────────────────────────────────────────────────────┐
│ Executor Layer                                                       │
│                                                                      │
│  processEvaluateStage():                                            │
│    1. 检查 action_comp.arm:                                         │
│       - SINGLE (LEFT/RIGHT): 单点输入                               │
│       - DUAL: 需要 2 个物体的输入                                  │
│    2. 用 grasp_target/grasp_target_sym + place_target 做 Free Space │
│    3. 用 object_id 定位 INIT 阶段的 Pilz Linear 轨迹               │
│    4. 轨迹存入:                                                     │
│       - free_traj_Holder: 精细规划轨迹                             │
│       - traj_Holder: 面向执行的融合轨迹                            │
│    5. 返回:                                                         │
│       - plan_msg[]: 规划结果信息                                   │
│       - plan_info[]: 轨迹索引 (含 traj_id)                         │
│       - DUAL: 返回两个物体的信息 + 14DOF 轨迹信息                  │
└─────────────────────────────────────────────────────────────────────┘
                               ↓
                    PlanMotion.Result
                    ├── plan_msg[] (PlanMsg[])
                    └── plan_info[] (PlanOneInfo[])
                               ↓
┌─────────────────────────────────────────────────────────────────────┐
│ Task Layer                                                           │
│                                                                      │
│  3. 验证 plan_info 中的 object_id 等信息                           │
│                                                                      │
│  4. 调用 _execute_motion_async():                                   │
│     ┌──────────────────────────────────────────────────────────┐    │
│     │ 输入: plan_info[i]                                       │    │
│     │ 单臂: 只有 7/8DOF                                        │    │
│     │ 双臂: 14DOF                                              │    │
│     └──────────────────────────────────────────────────────────┘    │
└─────────────────────────────────────────────────────────────────────┘
                               ↓
                    ExecutionMotion.Goal
                    ├── header[i]
                    └── plan_info[i]
                               ↓
┌─────────────────────────────────────────────────────────────────────┐
│ Executor Layer                                                       │
│                                                                      │
│  executeExecutionMotion():                                          │
│    1. 根据 plan_info.traj_id 从 traj_Holder 提取轨迹               │
│    2. 融合成 3 段轨迹:                                              │
│       - 段1: grasp approach (FREE_SPACE + LINEAR to target)         │
│       - 段2: transfer (离开 + 运输 + 接近)                          │
│       - 段3: place retreat (LINEAR from target)                     │
│    3. 串行输出给 ControlROS                                         │
│    4. 循环调用直到完成当前点的轨迹执行                             │
│    5. 返回执行结果                                                  │
└─────────────────────────────────────────────────────────────────────┘
                               ↓
                    ExecutionMotion.Result
                    ├── header[i]
                    └── execute_msg[i]
                               ↓
┌─────────────────────────────────────────────────────────────────────┐
│ Task Layer                                                           │
│                                                                      │
│  5. 处理结果:                                                       │
│     - 成功: 从 Zone 移除该物体，计数+1                             │
│     - 失败: 移到 double_check zone                                  │
│                                                                      │
│  6. 精细规划下一个物体                                              │
│                                                                      │
│  7. 直到把所有 workzone 执行完毕:                                   │
│     - Single arm: L & R workzone                                    │
│     - Multi arm:  L & R + SHARED + SWITCH workzone                  │
│                                                                      │
│  8. 反馈给 Interface Layer 执行结束                                │
└─────────────────────────────────────────────────────────────────────┘
```

---

## 六、关键代码对照：

### 6.1 Task Layer 关键函数

| 文件 | 函数 | 功能 | 状态 |
|------|------|------|--------|
| `task_stages.py` | `_plan_motion_init_zone()` | 构建 Stage 1 INIT targets (4 Blocks) | ✅ 已实现 |
| `task_stages.py` | `_arm_single()` | Stage 2 单臂执行 | ✅ 已实现 |
| `task_stages.py` | `_arm_dual()` | Stage 2 双臂执行 | ✅ 已实现 (含 Phase 1/2) |
| `g1_strategy_task.py` | `_plan_motion_async()` | 调用 PlanMotion | ✅ 已实现 + Debug |
| `g1_strategy_task.py` | `_execute_motion_async()` | 调用 ExecutionMotion | ✅ 已实现 + Debug |
| `g1_strategy_task.py` | `_convert_to_plan_targets()` | 格式转换 | ✅ 已实现 (格式1/2) |
| `task_functions.py` | `reorder_by_ik_cost()` | IK 结果排序 + 变体过滤 | ✅ 已实现 |
| `g1_strategy_task.py` | `TrajInfoSaver` | 轨迹信息存储 + CSV 输出 | ✅ 已实现 |
| `g1_strategy_task.py` | `IKInfoSaver` | IK 信息存储 + CSV 输出 | ✅ 已实现 |
| `g1_strategy_task.py` | `_publish_*_debug()` | Debug Topic 发布 | ✅ 已实现 (4 Topics) |

### 6.2 Executor Layer 关键函数

| 文件 | 函数 | 功能 | 状态 |
|------|------|------|--------|
| `g1_motion_executor.cpp` | `processInitStage()` | INIT 阶段: IK + 快速规划 | ✅ 已实现 |
| `g1_motion_executor.cpp` | `processEvaluateStage()` | EVALUATE 阶段: 精细规划 | ✅ 已实现 |
| `g1_motion_executor.cpp` | `executeExecutionMotion()` | 轨迹执行 (5阶段) | ✅ 已实现 |
| `g1_motion_executor.cpp` | `executeSingleArmPhases()` | 单臂 7/8DOF 执行 | ✅ 已实现 |
| `g1_motion_executor.cpp` | `executeDualArmPhases()` | 双臂 14DOF 执行 | ✅ 已实现 |
| `grasp_module.cpp` | `init()` / `evaluate()` | Grasp 相关处理 | ✅ 已实现 |
| `place_module.cpp` | `init()` / `evaluate()` | Place 相关处理 | ✅ 已实现 |
| `g1_motion_executor.cpp` | `exportIKInfoCSV()` | IK 信息 CSV 输出 | ✅ 已实现 |
| `g1_motion_executor.cpp` | `exportTrajInfoCSV()` | 轨迹信息 CSV 输出 | ✅ 已实现 |
| `g1_motion_executor.cpp` | `publishDebugInit()` | INIT 阶段 Debug 发布 | ✅ 已实现 |
| `g1_motion_executor.cpp` | `publishDebugEvaluate()` | EVALUATE 阶段 Debug 发布 | ✅ 已实现 |
| `g1_motion_executor.cpp` | `publishDebugExecution()` | 执行阶段 Debug 发布 | ✅ 已实现 |

### 6.3 消息定义位置

| 消息 | 文件 | 状态 |
|------|------|------|
| `PlanMotion.action` | `g1_interfaces/action/PlanMotion.action` | ✅ 已验证 |
| `ExecutionMotion.action` | `g1_interfaces/action/ExecutionMotion.action` | ✅ 已验证 (header_a/b + plan_info_a/b) |
| `PlanTarget.msg` | `g1_interfaces/msg/PlanTarget.msg` | ✅ 已验证 |
| `ObjectIKSorted.msg` | `g1_interfaces/msg/ObjectIKSorted.msg` | ✅ 已验证 (含 variant 字段) |
| `PlanMsg.msg` | `g1_interfaces/msg/PlanMsg.msg` | ✅ 已验证 |
| `PlanOneInfo.msg` | `g1_interfaces/msg/PlanOneInfo.msg` | ✅ 已验证 (含统计字段 v2.0) |
| `ExecuteMsg.msg` | `g1_interfaces/msg/ExecuteMsg.msg` | ✅ 已验证 |

---

## 七、数据流边界总结

### Task Layer 处理的数据 ✅ 已验证

| 数据 | 用途 |
|------|------|
| `object_ik_sorted[].ik_success` | 判断 IK 是否成功 |
| `object_ik_sorted[].object_info` | 识别物体 |
| `object_ik_sorted[].sort_cost` | 排序依据 |
| `object_ik_sorted[].grasp_target_variant` | 选中的 target 变体 |
| `object_ik_sorted[].grasp_offset_variant` | 选中的 offset 变体 |
| `plan_info[]` (整体) | 验证后传递给 ExecutionMotion |
| `execute_msg.success` | 执行结果判断 |

### Task Layer 不处理的数据 ✅ 已验证

| 数据 | 原因 |
|------|------|
| `q_grasp_target[]`, `q_grasp_offset[]` 等关节角 | 存储在 Executor ikJoints_Holder |
| `ik_grasp_target_comp` 等代价分量 | 只用 sort_cost |
| `traj_data` 轨迹点数据 | 存储在 Executor traj_Holder |
| `traj_id` 内部含义 | 只作为索引传递 |
| `traj_segment` 分段信息 | Executor 内部使用 |

---

## 八、代码检查结果 (2026-02-03 更新):


1. **PlanMotion.action Result**  ✅ 已验证
   - [x] INIT 返回 `object_ik_sorted[]` + `plan_msg[]`
   - [x] EVALUATE 返回 `plan_msg[]` + `plan_info[]`

2. **task_stages.py `_plan_motion_init_zone()`**  ✅ 已验证
   - [x] 4 个 Block 顺序: glist_target → glist_offset → plist_target → plist_offset
   - [x] `pose_variant` 对于 grasp 是 "original"/"symmetric"，place 是 "original"

3. **g1_strategy_task.py `_convert_to_plan_targets()`** ✅ 已验证
   - [x] 格式1 (Stage 1 INIT) 转换正确
   - [x] 格式2 (Stage 2 EVALUATE) 已实现 (grasp_item + place_item)
   - [x] 支持 arm 字段标识

4. **task_functions.py `reorder_by_ik_cost()`** ✅ 已验证
   - [x] 使用 `sort_cost` 排序
   - [x] 根据 `grasp_target_variant` / `grasp_offset_variant` 过滤变体
   - [x] 同步过滤 4 个列表
   - [x] 失败物体移动到 double_check

5. **g1_strategy_task.py `_execute_motion_async()`** ✅ 已实现
   - [x] 当前实现: 使用 `plan_info_left` / `plan_info_right` 参数 (header_a/b + plan_info_a/b)
   - [x] Debug Topic 发布 (execution_motion_goal/result)
   - [x] CSV 数据记录 (TrajInfoSaver)
   - [x] 执行计数追踪

6. **g1_strategy_task.py CSV 导出功能** ✅ 已实现
   - [x] `TrajInfoSaver` 类实现 (含 success 字段)
   - [x] `IKInfoSaver` 类实现
   - [x] 输出目录: `g1duarm/src/output/`
   - [x] 文件命名: `trajectory_task_information_YYYY-MM-DD_HH-MM-SS.csv`
   - [x] 文件命名: `iksolve_task_information_YYYY-MM-DD_HH-MM-SS.csv`
   - [x] 在 `_grasp_place_module` 完成后统一导出

7. **g1_strategy_task.py Debug Topics** ✅ 已实现
   - [x] `task_debug` - 轻量级事件通知
   - [x] `task_debug/bulk_data` - 大数据 (gTi[], workzone poses)
   - [x] `task_debug/plan_motion_goal` - PlanMotion.Goal 发送前
   - [x] `task_debug/plan_motion_result` - PlanMotion.Result 收到后
   - [x] `task_debug/execution_motion_goal` - ExecutionMotion.Goal 发送前
   - [x] `task_debug/execution_motion_result` - ExecutionMotion.Result 收到后

8. **task_stages.py `_arm_dual()`** ✅ 已实现
   - [x] Phase 1: LEFT & RIGHT zone 14DOF 融合执行
   - [x] Phase 2: SHARED/SWITCH zone 7DOF 串行执行
   - [x] 使用 `assigned_arm` 标识物体分配的手臂

9. **Executor Layer g1_motion_executor.cpp** ✅ 已实现
   - [x] `processInitStage()` - IK 求解 + 快速规划
   - [x] `processEvaluateStage()` - 精细规划 + PlanOneInfo 构建
   - [x] `executeExecutionMotion()` - 5阶段执行流程
   - [x] `executeSingleArmPhases()` / `executeDualArmPhases()` - 单/双臂执行
   - [x] `publishDebugInit()` - INIT 阶段 Debug Topic 发布
   - [x] `publishDebugEvaluate()` - EVALUATE 阶段 Debug Topic 发布
   - [x] `publishDebugExecution()` - 执行阶段 Debug Topic 发布
   - [x] `exportIKInfoCSV()` - IK 信息 CSV 导出
   - [x] `exportTrajInfoCSV()` - 轨迹信息 CSV 导出

10. **debug_publishers.py 模块** ✅ 已实现
    - [x] `DebugPublisherManager` - 统一管理 Debug 数据发布
    - [x] `DebugDataBuilder` - 构建 Debug 数据格式
    - [x] `pose_stamped_to_dict()` - PoseStamped 转字典
    - [x] `target_item_to_dict()` - GraspTarget/PlaceTarget 转字典
    - [x] `zone_data_to_dict()` - WorkZone 数据转字典

11. **环境变量控制** ✅ 已实现
    - [x] `G1_DEBUG_VERBOSE=1` - 控制 console DEBUG 输出
    - [x] 在 `task_functions.py` 和 `work_zone.py` 中实现

---

## 九、待实现功能清单

### 9.1 Executor Layer CSV 输出 ✅ 已实现

**实现函数:**
```cpp
void G1MotionExecutor::exportIKInfoCSV();      // IK 信息导出
void G1MotionExecutor::exportTrajInfoCSV();    // 轨迹信息导出
```

**输出文件:**
- `trajectory_executor_information_YYYY-MM-DD_HH-MM-SS.csv`: traj_Holder 信息
- `iksolve_executor_information_YYYY-MM-DD_HH-MM-SS.csv`: ikJoints_Holder 信息

**输出路径:** `g1duarm/src/output/`

### 9.2 Executor Layer Debug Topics ✅ 已实现

```cpp
// 在 g1_motion_executor.cpp 中
debug_init_pub_ = create_publisher<String>("executor_debug/init_stage", 10);
debug_eval_pub_ = create_publisher<String>("executor_debug/evaluate_stage", 10);
debug_exec_pub_ = create_publisher<String>("executor_debug/execution", 10);
```

**特点:** 数据以 JSON 格式发布，便于 test 文件解析

### 9.3 Task Layer Bulk Data Topic ✅ 已实现

```python
# 在 g1_strategy_task.py 中
self._bulk_data_pub = self.create_publisher(String, 'task_debug/bulk_data', 10)
```

**用途:** 发布大数据 (gTi[], workzone poses)，不在 console 显示

### 9.4 联合测试文件 ✅ 已实现

**文件:** `g1_test/g1_test/test_full_dataflow.py`

**功能:**
1. 订阅所有 Debug Topics (Task + Executor)
2. 验证 Interface → Task → Executor 数据流
3. Mock ControlROS (LeftArm/RightArm/DualArm Action Server)
4. 输出完整数据流 CSV 报告

**Debug Topics 订阅:**
```
Task Layer:
  /task_debug                    - 轻量级事件通知
  /task_debug/bulk_data          - 大数据 (gTi[], workzone poses)
  /task_debug/plan_motion_goal
  /task_debug/plan_motion_result
  /task_debug/execution_motion_goal
  /task_debug/execution_motion_result

Executor Layer:
  /executor_debug/init_stage
  /executor_debug/evaluate_stage
  /executor_debug/execution
```

**使用方法:**
```bash
# Terminal 1: 启动 Executor (真实)
g1 start  # 或 ros2 run g1_motion g1_motion_executor

# Terminal 2: 启动 Task Layer (真实)
ros2 run g1_strategy g1_strategy_task

# Terminal 3: 启动 Interface Layer (真实)
ros2 run g1_strategy g1_strategy_interface

# Terminal 4: 启动联合测试节点
ros2 run g1_test test_full_dataflow

# 然后在 Interface 终端输入: AUTO, armNum=1, task=GRASP_PLACE
```

**命令:**
```
[P] Start YOLO publishing (1Hz)
[S] Stop YOLO publishing
[C] Export CSV report (all debug data)
[T] Print statistics
[D] Print last 10 debug events
[R] Reset all data
[Q] Quit
```

**输出文件:**
- `dataflow_debug_YYYYMMDD_HHMMSS.csv` - 所有 Debug 事件
- `dataflow_traj_YYYYMMDD_HHMMSS.csv` - 轨迹执行记录

---

## 十、实现状态总结

| 优先级 | 调整项 | 影响范围 | 状态 |
|--------|--------|----------|------|
| P0 | 确认 `ExecutionMotion.action` 消息结构 | 接口定义 | ✅ 已验证 (header_a/b + plan_info_a/b) |
| P1 | `_execute_motion_async()` 实现 | Task 节点 | ✅ 已实现 (含 Debug + CSV) |
| P1 | `_convert_to_plan_targets()` 格式支持 | Task 节点 | ✅ 已实现 (格式1/2) |
| P1 | `_arm_dual()` 双臂执行逻辑 | Stage 管理 | ✅ 已实现 (Phase 1/2) |
| P1 | `TrajInfoSaver` + `IKInfoSaver` | Task Layer CSV | ✅ 已实现 |
| P2 | Task Layer Debug Topics | Task 调试 | ✅ 已实现 (4 Topics) |
| P1 | Executor `processInitStage()` | Executor | ✅ 已实现 |
| P1 | Executor `processEvaluateStage()` | Executor | ✅ 已实现 |
| P1 | Executor `executeExecutionMotion()` | Executor | ✅ 已实现 (5阶段) |
| P2 | Executor CSV 输出 | Executor Layer CSV | ✅ 已实现 |
| P2 | Executor Debug Topics | Executor 调试 | ✅ 已实现 (3 Topics) |

### 下一步工作

1. ✅ **Executor Layer CSV 导出** - `exportIKInfoCSV()` 和 `exportTrajInfoCSV()` 已实现
2. ✅ **Executor Layer Debug Topics** - 3 个 JSON 格式的调试数据发布已实现
3. ✅ **联合测试文件** - `test_full_dataflow.py` 已创建，支持完整数据流验证
4. **实机测试** - 使用联合测试验证真实硬件数据流

