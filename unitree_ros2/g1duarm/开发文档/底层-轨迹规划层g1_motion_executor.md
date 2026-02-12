# 底层-轨迹规划层 Executor 框架

**Version**: V 2.3

**Type**: c++, `g1_motion_executor.cpp`

# 0. 数据和结构体定义

> 说明：本章节用于定义**本文档涉及的全部数据体**（字段语义 + 在 C++/ROS 消息层的常见类型形态）。

### **0.1 基础字段类型**

- `object_id`: `int32`/`uint32`（同一 work zone 内唯一即可）
- `class<name, type>`: `str`, 物体名字，物体种类
- `pose`: `geometry_msgs::msg::Pose`（包含 `position` + `orientation`）
- `header`: `std_msgs::msg::Header`
- `err_code`: `int32`
- `err_msg`: `string`

### **0.2 `action_COMP[]<type, stage, arm>`（枚举/字符串均可）**

- `type`: `GRASP` / `PLACE` / `BOTH`
    - 关于目前是执行的抓取/放置/抓取然后放置的任务
- `stage`: `INIT` / `EVALUATE` / `EXECUTE`
    - 关于目前是在规划阶段（INIT / EVALUATE）还是执行阶段 （EXECUTE）
- `arm`: `LEFT` / `RIGHT` / `DUAL`
    - 关于目前是只用一条手臂（LEFT/RIGHT）还是同时用两条手臂（DUAL）

### **0.3 `action_INFO[]<scene_id, stage_id, op_id>`**

- `stage_id`: 当前 Stage 的编号（由 Task 维护，并在 Task↔Executor 通信中携带）
    - 每个 Stage 有专属编号（例如 Stage1/2/3…），Task 在进入 Stage 时更新
    - `traj_Holder` 的清空/导出以 `stage_id` 为粒度：切换 Stage 时导出 `.csv` 并清理该 `stage_id` 的轨迹缓存
- `op_id`: Executor 内部维护的请求编号（每次 Task 调用一次 Action，就生成一个新的 `op_id`）
    - 目的：让日志/回放能精确定位到“某次调用/某次规划/某次执行”
    - Stage 结束后 `op_id` 计数可清零；`stage_id` 保留
- `scene_id`: 上层传递的场景版本号（对齐 PlanningScene 的版本）

### **0.4 `scene_token` PlanMotion 物体抓放标记 

- 用于描述 attach/detach 造成的 PlanningScene 内部状态差异
    - 例如 grasp 后“物体已附着到末端”
- 可根据 `action_COMP.type` 推导本次规划应采用的场景状态
    - 规划 `GRASP`: 默认 `scene_token = 0`（未附着）
    - 规划 `PLACE`: 默认 `scene_token = 1`（视为“已完成 grasp、物体附着”）

### **0.5 `ikJoints_Holder(ikJoints_INFO, ikJoints_COMP, q_sol_data)` PlanMotion ik Joints姿态储存 
- 储存ik Joints姿态，不需要向 **高层任务决策节点 Task** 发送整段Joints就能知道每个物体Joints的排序
- `ikJoints_Holder` 的生命周期与 `stage_id` 绑定
    - 切换 Stage 时导出 `ikJoints_Stage $stage_id$.csv`
    - 清空该 `stage_id` 的全部 Joints
        - 以 `stage_id` 分桶；桶内按 `op_id` 区分每次调用
        - 触发清空：Task 切换 Stage（`stage_id` 变化）时，Executor 输出该 `stage_id` 的全部轨迹 `.csv` 并清理
        - 设置上限：按当前 stage 中抓取和放置点数量设置Joints条数，上限是 **50条**
        - 索引化：用 SQLite（或 LMDB）做 key-value 存储，key 使用<stage_id, op_id, traj_id>，必要时加<action_COMP.type, action_COMP.tage>
        - 查找顺序：先查内存 cache miss 再查 SQLite，避免扫文件
        - 淘汰策略：Stage 切换后输出与清理
- `ikJoints_Holder` 只写入成功ik solve的Joints；失败只在 `object_iKSorted` 里体现
- `ikJoints_Holder(ikJoints_INFO, ikJoints_COMP, q_sol_data)`
    - `ikJoints_INFO<object_INFO, action_INFO, action_COMP, q_sol_id>`: 轨迹基础信息 
        - `object_INFO<object_id, class>`
            - `class<name, type>`
        - `action_INFO<scene_id, stage_id, op_id>`
        - `action_COMP<type, stage, arm>`: GRASP/PLACE/BOTH, init/evaluate/execute, LEFT/RIGHT/DUAL
        - `q_sol_id`: Joints 标号（**stage_id 作用域内唯一**）
            - 分配规则：对同一 `stage_id` 下成功写入 `ikJoints_Holder` 的轨迹按写入顺序单调递增
            - 允许复用：不同 `stage_id` 的 `q_sol_id` 可重复
    - `ikJoints_COMP<Cost_Displ, Cost_Limit, Cost_Manip, Cost_Flip, Cost_Total, action_COMP>`: 轨迹详情
        - `Cost_Displ, Cost_Limit, Cost_Manip, Cost_Flip, Cost_Total`: 来自`ik_jointCostFunction()`
    - `q_sol_data`: Joints数据
        - `joint_names`: 关节名称列表
        - `positions`: 对应关节的解 (7 DOF values)
- **IK 成功判定规则（4 条件必须全部满足）**
    > 对于每个物体，**以下 4 个条件必须全部满足**才算 IK 求解成功：
    >
    > | 条件 | 描述 | 判定逻辑 |
    > |------|------|----------|
    > | `grasp_target_ok` | Grasp Target 可达 | `orig.success \|\| sym.success` |
    > | `grasp_offset_ok` | Grasp Offset 可达 | `orig.success \|\| sym.success` |
    > | `place_target_ok` | Place Target 可达 | `success == true` |
    > | `place_offset_ok` | Place Offset 可达 | `success == true` |
    >
    > ```cpp
    > bool ik_success = grasp_target_ok && grasp_offset_ok && place_target_ok && place_offset_ok;
    > ```
    >
    > **任意一个条件失败，该物体标记为 `ik_success = false`。**

    > **IK 组合选择逻辑**
    > 
    > 在 4 条件都满足的前提下，Executor 需要选择最优组合：
    > 
    > **Grasp 部分** (4 种组合):
    > - 组合1: `cost_grasp_target_orig + cost_grasp_offset_orig`
    > - 组合2: `cost_grasp_target_orig + cost_grasp_offset_sym`
    > - 组合3: `cost_grasp_target_sym + cost_grasp_offset_orig`
    > - 组合4: `cost_grasp_target_sym + cost_grasp_offset_sym`
    > 
    > 选择 4 个组合中 cost 最小的作为 `grasp_total_cost`
    > 
    > **Place 部分** (无 symmetric):
    > - `place_total_cost = cost_place_target + cost_place_offset`
    > 
    > **总排序代价**:
    > - `sort_cost = grasp_total_cost + place_total_cost`



**Grasp 部分**:
- `grasp_target_variant`: 选中的 target 变体 (`"original"` 或 `"symmetric"`)
- `grasp_offset_variant`: 选中的 offset 变体 (`"original"` 或 `"symmetric"`)
- `q_grasp_target[]`: grasp target 位姿的关节角
- `q_grasp_offset[]`: grasp offset 位姿的关节角
- `ik_grasp_target_comp`: grasp target IK 代价
- `ik_grasp_offset_comp`: grasp offset IK 代价
- `grasp_total_cost`: grasp 部分总代价

**Place 部分**:
- `q_place_target[]`: place target 位姿的关节角
- `q_place_offset[]`: place offset 位姿的关节角
- `ik_place_target_comp`: place target IK 代价
- `ik_place_offset_comp`: place offset IK 代价
- `place_total_cost`: place 部分总代价

**排序代价**:
- `sort_cost`: grasp + place 总代价

### **0.6 `object_iKSorted[]<bool success, object_INFO, action_INFO, action_COMP, object_ikINFO>` IK 排序结果

- 专门返回给Task Layer的信息
- `bool success`
- `object_ikINFO[]<iksolve_time, q_sol_id, total_cost>`
    - `iksolve_time`: time used for ik solving 
    - `q_sol_id`: joints 标识
    - `total_cost`: 执行这个物体的ik cost



### **0.7 `linear_traj_Holder[](traj_INFO, traj_COMP, traj_data)` PlanMotion.init() 轨迹储存 

- 用于quick规划时，储存 linear 轨迹
- `linear_traj_Holder` 只写入成功规划的轨迹；失败在 `plan_linear_Msg` 里体现，不落盘轨迹数据
- `linear_traj_Holder` 的生命周期与当前执行的点绑定
    - 完成当前所有物体抓放任务后，将 `plan_linear_Msg` 导出 `Trajectory_InitialStage.csv`
    - 清空所有轨迹
- `linear_traj_Holder(traj_INFO, traj_COMP, traj_data)`
    - `traj_INFO<object_INFO, action_INFO, action_COMP, traj_id>`: 轨迹基础信息 
        - `object_INFO<object_id, class>`
            - `class<name, type>`
        - `action_INFO<scene_id, stage_id, op_id>`
        - `action_COMP<type, stage, arm>`: GRASP/PLACE/BOTH, init, LEFT/RIGHT/DUAL
        - `traj_id`: 轨迹标号
    - `traj_COMP<traj_planner, plan_time, traj_distance>`: 轨迹详情
        - `traj_planner`: 规划器名称
        - `plan_time`: 规划时间
        - `traj_distance`: 调用`traj_INFO_Evaluator`求解
    - `traj_data`: 轨迹
        - `joint_names`: 关节名称列表
        - `q_trajStart`: 轨迹起点
        - `q_trajEnd`: 轨迹终点
        - `points[]`: 包含 `positions`, `velocities`, `accelerations`, `time_from_start` 的轨迹点序列

### **0.8 `plan_linear_Msg[]<success, object_INFO, action_INFO, action_COMP, planLinearINFO>`

- `bool success`
- `planLinearINFO[]<traj_planner, plan_time, traj_distance, traj_id>`
    - 储存 init() 阶段所有轨迹的消息
    - 规划失败话:
        -  `traj_distance` 为 `nan`
        -  `traj_id` 为 `nan`

### **0.9 `free_traj_Holder[](traj_INFO, traj_COMP, traj_data)` PlanMotion.init() 轨迹储存 

- 用于精细规划时，储存 free space 轨迹
- `free_traj_Holder` 只写入成功规划的轨迹；失败在 `plan_free_Msg` 里体现，不落盘轨迹数据
- `free_traj_Holder` 的生命周期与当前执行的点绑定
    - 完成当前所有物体抓放任务后，将 `plan_free_Msg` 导出 `Trajectory_EvaluationStage.csv`
    - 清空所有轨迹
- `free_traj_Holder(traj_INFO, traj_COMP, traj_data)`
    - `traj_INFO<object_INFO, action_INFO, action_COMP, traj_id>`: 轨迹基础信息 
        - `object_INFO<object_id, class>`
            - `class<name, type>`
        - `action_INFO<scene_id, stage_id, op_id>`
        - `action_COMP<type, stage, arm>`: GRASP/PLACE/BOTH, init, LEFT/RIGHT/DUAL
        - `traj_id`: 轨迹标号
    - `traj_COMP<traj_planner, plan_time, traj_distance>`: 轨迹详情
        - `traj_planner`: 规划器名称
        - `plan_time`: 规划时间
        - `traj_distance`: 调用`traj_INFO_Evaluator`求解
    - `traj_data`: 轨迹
        - `joint_names`: 关节名称列表
        - `q_trajStart`: 轨迹起点
        - `q_trajEnd`: 轨迹终点
        - `points[]`: 包含 `positions`, `velocities`, `accelerations`, `time_from_start` 的轨迹点序列

### **0.10 `plan_free_Msg[]<success, object_INFO, action_INFO, action_COMP, planFreeINFO>`

- `bool success`
- `planFreeINFO[]<traj_planner, plan_time, traj_distance, traj_id>`
    - 储存 evaluate() 阶段所有轨迹的消息
    - 规划失败话:
        -  `traj_distance` 为 `nan`
        -  `traj_id` 为 `nan`

### **0.11 `traj_Holder[](traj_INFO, traj_COMP, traj_segment, traj_data)` 面向ExecutionMotion 轨迹储存 

- `traj_Holder` 写入 `linear_traj_Holder[]` && `free_traj_Holder[]` 的轨迹和信息
- `traj_Holder` 的生命周期与当前执行的点绑定
    - 完成当前所有物体抓放任务后，将 `plan_Msg` 导出 `Trajectory_ExecutionStage.csv`
    - 清空所有轨迹
- `traj_Holder(traj_INFO, traj_COMP, traj_segment, traj_data)`
    - `traj_INFO<object_INFO, action_INFO, action_COMP, traj_id>`: 轨迹基础信息 
        - `object_INFO<object_id, class>`
            - `class<name, type>`
        - `action_INFO<scene_id, stage_id, op_id>`
        - `action_COMP<type, stage, arm>`: GRASP/PLACE/BOTH, init/evaluate/execute, LEFT/RIGHT/DUAL
        - `traj_id`: 轨迹标号
    - `traj_COMP<traj_planner, plan_time, traj_distance>`: 轨迹详情
        - `traj_planner`: 规划器名称
        - `plan_time`: 规划时间
        - `traj_distance`: 调用`traj_INFO_Evaluator`求解
    - `traj_segment<segment_type, boundary_index>`: 轨迹分段信息（用于 ExecutionMotion 分段执行）
        - `segment_type`: `FREE_SPACE` / `LINEAR_SEG1` / `LINEAR_SEG2`
            - `FREE_SPACE`: 自由空间轨迹（从当前位置到 offset 或 offset 之间的轨迹）
            - `LINEAR_SEG1`: 线性轨迹第一段（offset → target）
            - `LINEAR_SEG2`: 线性轨迹第二段（target → offset）
        - `boundary_index`: 轨迹分段边界索引
            - 对于 `FREE_SPACE`：`boundary_index = -1`（无分段）
            - 对于 `LINEAR_SEG1` 和 `LINEAR_SEG2`：记录在原始融合轨迹中的 points[] 边界索引
    - `traj_data`: 轨迹
        - `joint_names`: 关节名称列表
        - `q_trajStart`: 轨迹起点
        - `q_trajEnd`: 轨迹终点
        - `points[]`: 包含 `positions`, `velocities`, `accelerations`, `time_from_start` 的轨迹点序列

### **0.12 `plan_Msg[]<bool success, object_INFO, action_INFO, action_COMP, planINFO>`

- `bool success`
- `planINFO[]<traj_planner, plan_time, traj_distance, traj_id>`
    - 储存 execution() 阶段所有轨迹的消息
    - 规划失败话:
        -  `traj_distance` 为 `nan`
        -  `traj_id` 为 `nan`


### **0.13 `plan_target[]<object_INFO, object_pose, pose_type, pose_variant, h_offset>` PlanMotion 待处理目标列表

> **Stage 1 (init) 阶段的分块结构** plan_target[]<object_INFO, object_pose, h_offset>
> 
> `plan_target[]` 是**分块的一维数组**，按以下顺序排列：
> ```
> Block 1: Grasp Target Poses (成对: original + symmetric)
>   - grasp_target_1_orig, grasp_target_1_sym, grasp_target_2_orig, grasp_target_2_sym, ...
> Block 2: Grasp Offset Poses (成对: original + symmetric)
>   - grasp_offset_1_orig, grasp_offset_1_sym, grasp_offset_2_orig, grasp_offset_2_sym, ...
> Block 3: Place Target Poses (无 symmetric)
>   - place_target_1, place_target_2, ...
> Block 4: Place Offset Poses (无 symmetric)
>   - place_offset_1, place_offset_2, ...
> ```

- `object_INFO<object_id, class>`: 物体id、物体类别
    - `class<name, type>`
- `object_pose`: 物体目标位姿，包含单个物体的 `position` 和 `orientation`
- `pose_type`: `"target"` 或 `"offset"` - 标识是目标点还是预备点
- `pose_variant`: `"original"` 或 `"symmetric"` - 标识是原始姿态还是对称姿态
    - Place 部分始终为 `"original"`（无对称变体）
- `h_offset<bool enable, float64 distance>`: offset 控制
    - `enable`: 仅当 `pose_type="offset"` 时为 true
    - `distance`: offset 距离 (meters)


### **0.14 `plan_Status<object_INFO, string>` PlanMotion 反馈轨迹规划情况

- `object_INFO<object_id, class>`: 物体id、物体类别
    - `class<name, type>`
- `string`: 反馈的信息 INFO

### **0.15 `execute_Msg[]<success, planINFO>` ExecuteMotion 反馈轨迹执行情况

- `success`: bool
- `planINFO[]<traj_Holder.traj_INFO, traj_Holder.traj_COMP>`
    - 对全部位姿规划后的轨迹索引与轨迹信息
    - `traj_INFO<object_INFO, action_INFO, action_COMP, traj_id>`
    - `traj_COMP<traj_planner, plan_time, traj_distance>`

- 消息结构继承自 **低层轨迹执行层 Controlros**，包括消息内容
- `arm_States<arm_model, arm_status>`
    - `arm_model`: `string GP_HOLD/GP_EXECUTE` or `string GP_TRANSITION`
    - `arm_status<left, right>`
        - `arm_status.left = Ready/Busy`
        - `arm_status.right = Ready/Busy`
- `bool retryable`:
    - 如果 `err_msg.err_code = 0`, `retryable` 是 false，输出 `string none`
    - 如果 `err_msg.err_code` 是 [1, 2, 3], `retryable` 是 true, 输出 `string retryable`
    - 如果 `err_msg.err_code` 是其他情况，`retryable` 是 false，输出 `string cannot retry`

### **0.16 `execute_Status<object_INFO, timeUSE, string>` ExecuteMotion 反馈轨迹执行情况

- `object_INFO<object_id, class>`: 物体id、物体类别
    - `class<name, type>`
- `timeUSE`： 轨迹开始执行了多久，second
- `string`: 反馈的信息 INFO

### **0.17 `traj_execute_Holder[](traj_INFO, traj_COMP, traj_segment, traj_data)` ExecutionMotion 分段执行轨迹储存

- 用于 ExecutionMotion 执行阶段，将 `traj_Holder` 按语义分解为可执行的轨迹段
- `traj_execute_Holder` 的生命周期与当前执行的 Goal 绑定
    - 完成当前 Goal 后清空
- `traj_execute_Holder(traj_INFO, traj_COMP, traj_segment, traj_data)`：结构与 `traj_Holder` 相同
- 分解规则（以单臂 GRASP+PLACE 为例）：
    - `traj_execute_Holder[0]`: grasp FREE_SPACE 轨迹
    - `traj_execute_Holder[1]`: grasp LINEAR_SEG1 轨迹（offset → target）
    - `traj_execute_Holder[2]`: grasp LINEAR_SEG2 轨迹（target → offset）
    - `traj_execute_Holder[3]`: place FREE_SPACE 轨迹
    - `traj_execute_Holder[4]`: place LINEAR_SEG1 轨迹（offset → target）
    - `traj_execute_Holder[5]`: place LINEAR_SEG2 轨迹（target → offset）

### **0.18 `gripper_CMD<arm, command>` Gripper 控制指令

- `arm`: `LEFT` / `RIGHT`
    - 指定操作的夹爪
- `command`: `OPEN` / `CLOSE`
    - `OPEN`: 打开夹爪（释放物体）
    - `CLOSE`: 关闭夹爪（抓取物体）


# 1. 接口定义

## Action Clients 接口定义

### **1. `\PlanMotionAction`**（Task - Executor）

#### `\PlanMotionAction_Client_`（Task - Executor）

#### Goal 输入：`PlanMotionAction_Client_.goal(header, action_INFO, action_COMP, plan_target[])`
1. **定义**: Task → Executor
    - **高层任务决策节点 Task** 给出当前物体的抓放任务的全部信息，包含执行的手臂、抓取点、放置点等  
2. **场景信息**：`action_INFO<scene_id, stage_id, op_id>`
3. **操作信息**: `action_COMP<type, stage, arm>`
4. **物体信息**：`plan_target(object_INFO, h_offset)`
5. **接口具体定义**：
    - `header`: 标准 ROS Header，含时间戳 Stamp 与坐标系 frame_id
    - `action_INFO<scene_id, stage_id, op_id>`: 
    - `action_COMP<type, stage, arm>`: GRASP/PLACE/BOTH, init/evaluate/execute, LEFT/RIGHT/DUAL
    - `plan_target[]<object_INFO, object_pose, h_offset>`: 待处理目标列表

#### `\PlanMotionAction_Service_`（Executor - Task）

#### Feedback 输出：`PlanMotionAction_Service_.feedback(header, action_INFO, action_COMP, plan_Status[])`
1. **定义**：Executor → Task
    - 向 **高层任务决策节点 Task** 发送当前 Goal 执行状态
2. **场景信息**：`action_INFO[]<scene_id, stage_id, op_id>`
3. **操作信息**: `action_COMP[]<type, stage, arm>`
4. **规划反馈**：`plan_Status[]<object_INFO[], string>`
5. **接口具体定义**：
    - `header`: 标准 ROS Header，含时间戳
    - `action_INFO<scene_id, stage_id, op_id>`
    - `action_COMP<type, stage, arm>`
    - `plan_Status<object_INFO[], string>`
        - `object_INFO<object_id, class>`

#### Result 输出：`PlanMotionAction_Service_.result(header, action_INFO, object_iKSorted[], plan_Msg[])`
1. **定义**：Executor → Task
    - 向 **高层任务决策节点 Task** 发送当前物体抓放任务全部信息
2. **场景信息**：`action_INFO<scene_id, stage_id, op_id>`
3. **IK重排序**：`object_iKSorted[]<bool success, object_ikINFO>`
4. **规划反馈**：`plan_Msg[]<bool success, object_INFO, action_INFO, action_COMP, planINFO>`
5. **接口具体定义**：
    - `header`: 标准 ROS Header，含时间戳
    - `action_INFO<scene_id, stage_id, op_id>`
    - `object_iKSorted[]<bool success, object_INFO, action_INFO, action_COMP, object_ikINFO>`
        - 排序后的物体id、物体类别、bool(true)是求解成功，目标位姿对应关节角id、IK求解代价
        - `object_ikINFO<iksolve_time, q_sol_id, total_cost>`
        - `object_INFO<object_id, class>`
            - `class<name, type>`
    - `plan_Msg[]<bool success, object_INFO, action_INFO, action_COMP, planINFO>`
        - `planINFO[]<traj_planner, plan_time, traj_distance, traj_id>`


### **2.`\ExecutionMotionAction`**（Task - Executor）

#### `\ExecutionMotionAction_Client_`（Task - Executor）

#### Goal 输入：`ExecutionMotionAction_Client_.goal(type_A, type_B)`

> 输入 1:
- `ExecutionMotionAction_Client_.goal.type_A(header[A], planINFO[A]])`
- `ExecutionMotionAction_Client_.goal.type_B(nan, nan)`
> 输入 2: 
- `ExecutionMotionAction_Client_.goal.type_A(header[A], planINFO[A]])`
- `ExecutionMotionAction_Client_.goal.type_B(header[B], planINFO[B]])`

1. **定义**: Task → Executor
    - **高层任务决策节点 Task** 给出当前需要执行的轨迹全部信息 
2. **执行信息**：`planINFO[]<traj_Holder.traj_INFO, traj_Holder.traj_COMP>`
5. **接口具体定义**：
    - `type_A`: 专门储存左臂的`planINFO[]`； `type_B`: 专门储存右臂的`planINFO[]`：
        - 如果只有左/右手臂的信息，则另外一个type为nan
        - 如果同时发布的左臂和右臂的信息，则 `type_A` 和 `type_B` 都有`planINFO[]`
    - `header`: 标准 ROS Header，含时间戳 Stamp 与坐标系 frame_id
    - `planINFO[]<traj_Holder.traj_INFO, traj_Holder.traj_COMP>`
        - 对全部位姿规划后的轨迹索引与轨迹信息
        - `traj_Holder.traj_INFO<object_INFO, action_INFO, action_COMP, traj_id>`
            - `action_COMP<type, stage, arm>`: BOTH, execute，LEFT/RIGHT/DUAL
        - `traj_Holder.traj_COMP<traj_planner, plan_time, traj_distance, action_COMP>`

#### `\ExecutionMotionAction_Service_`（Executor - Task）

#### Feedback 输出：`ExecutionMotionAction_Service_.feedback(type_A, type_B)`

> 输出 1:
- `ExecutionMotionAction_Service_.feedback.type_A(header[A], action_INFO[A], action_COMP[A], execute_Status[A])`
- `ExecutionMotionAction_Service_.feedback.type_B(nan, nan)`
> 输出 2: 
- `ExecutionMotionAction_Service_.feedback.type_A(header[A], action_INFO[A], action_COMP[A], execute_status[A])`
- `ExecutionMotionAction_Service_.feedback.type_B(header[B], action_INFO[B], action_COMP[B], execute_status[B])`

1. **定义**：Executor → Task
    - 向 **高层任务决策节点 Task** 发送当前 Goal 执行状态
2. **场景信息**：`action_INFO<scene_id, stage_id, op_id>`
3. **操作信息**: `action_COMP<type, stage, arm>`
4. **执行信息**：`execute_Status<object_INFO, timeUSE, string>`
5. **接口具体定义**：
    - `header`: 标准 ROS Header，含时间戳
    - `action_INFO<scene_id, stage_id, op_id>`
    - `action_COMP<type, stage, arm>`
    - `execute_Status<object_INFO[], timeUSE, string>`
        - `object_INFO<object_id, class>`

#### Result 输出：`ExecutionMotionAction_Service_.result(type_A, type_B)`

> 输出 1:
- `ExecutionMotionAction_Service_.result.type_A(header[A], execute_Msg[A])`
- `ExecutionMotionAction_Service_.result.type_B(nan, nan)`
> 输出 2: 
- `ExecutionMotionAction_Service_.result.type_A(header[A], execute_Msg[A])`
- `ExecutionMotionAction_Service_.result.type_B(header[B], execute_Msg[B])`

1. **定义**：Executor → Task
    - 向 **高层任务决策层 Task** 反馈当前物体轨迹执行任务全部信息
4. **执行信息**：`execute_Msg`
5. **接口具体定义**：
        - `header`: 标准 ROS Header，含时间戳
        - `execute_Msg[]<success, planINFO>`
            - `success`: bool
            - `planINFO[]<traj_Holder.traj_INFO, traj_Holder.traj_COMP>`


### **3. `\LeftArmAction`** （Executor - Controlros）

### `LeftArmAction_client_` （Executor - Controlros）
- GOAL: `LeftArmAction_client_.goal(header, action_INFO, action_COMP, traj_Holder.traj_data)` 

### `LeftArmAction_server_` （Controlros - Executor）
- Feedback：`LeftArmAction_server_.feedback(header, action_INFO, action_COMP, traj_status)`
- Result: `LeftArmAction_server_.result(header, action_INFO, action_COMP, execute_status)`


### **4.`\RightArmAction`**（Executor - Controlros）

### `RightArmAction_client_` （Executor - Controlros）
- GOAL: `RightArmAction_client_.goal(header, action_INFO, action_COMP, traj_Holder.traj_data)` 

### `RightArmAction_server_` （Controlros - Executor）
- Feedback：`RightArmAction_server_.feedback(header, action_INFO, action_COMP, traj_status)`
- Result: `RightArmAction_server_.result(header, action_INFO, action_COMP, execute_status)`


### **5.`\DualArmAction`**（Executor - Controlros）

### `DualArmAction_client_` （Executor - Controlros）
- GOAL: `DualArmAction_client_.goal (header, action_INFO, action_COMP, traj_Holder.traj_data)`

### `DualArmAction_server_` （Controlros - Executor）
- Feedback：`DualArmAction_server_.feedback(header, action_INFO, action_COMP, traj_status)`
- Result: `DualArmAction_server_.result(header, action_INFO, action_COMP, execute_status)`


## Service 接口定义

### **6. `\set_gripper`**（Executor - gripper_controller）

> 使用标准 ROS2 服务 `std_srvs/srv/SetBool`，由外部 `gripper_controller` 节点提供

#### 服务名称：`/set_gripper`
- **类型**：`std_srvs/srv/SetBool`
- **提供者**：`gripper_controller` 节点 (外部节点，通过 `gripper.launch.py` 启动)

#### Request：`SetBool_Request(data)`
1. **定义**：Executor → gripper_controller
    - **底层轨迹规划层 Executor** 调用此服务控制夹爪
2. **接口具体定义**：
    - `data`: `bool`
        - `true`: 打开夹爪（释放物体）
        - `false`: 关闭夹爪（抓取物体）

#### Response：`SetBool_Response(success, message)`
1. **定义**：gripper_controller → Executor
2. **接口具体定义**：
    - `success`: `bool`，夹爪操作是否成功
    - `message`: `string`，操作结果描述

#### 调用示例
```bash
# 打开夹爪
ros2 service call /set_gripper std_srvs/srv/SetBool "{data: true}"

# 关闭夹爪
ros2 service call /set_gripper std_srvs/srv/SetBool "{data: false}"
```


## Action Service 接口逻辑

### **1. `\PlanMotionAction`**
1. 输入 Goal `PlanMotionAction_Client_.goal``
2. 获取 Goal 的 `action_COMP.stage`，判断：
    - `action_COMP.stage == init`
        - 调用 `graspModule.init()`, 在 `PlanMotionAction_Service_.feedback` 的 `plan_Status.string` 输出：
            - `string 'INFO: Start Grasping Initialization Module'`
            - 等待 `graspModule.init()` 完成，在 `PlanMotionAction_Service_.feedback` 的 `plan_Status.string` 输出：
                - `string 'INFO: Completed Grasping Initialization Module'`
        - 调用 `placeModule.init()`, 在 `PlanMotionAction_Service_.feedback` 的 `plan_Status.string` 输出：
            - `string 'INFO: Start Placing Initialization Module'`
            - 等待 `graspModule.init()` 完成，在 `PlanMotionAction_Service_.feedback` 的 `plan_Status.string` 输出：
                - `string 'INFO: Completed Grasping Initialization Module'`
    - `action_COMP.stage == evaluate`
        - 调用 `graspModule.evaluate()`, 在 `PlanMotionAction_Service_.feedback` 的 `plan_Status.string` 输出：
            - `string 'INFO: Start Grasping Evaluation Module'`
            - 等待 `graspModule.init()` 完成，在 `PlanMotionAction_Service_.feedback` 的 `plan_Status.string` 输出：
                - `string 'INFO: Completed Grasping Evaluation Module'`
        - 调用 `placeModule.evaluate()`, 在 `PlanMotionAction_Service_.feedback` 的 `plan_Status.string` 输出：
            - `string 'INFO: Start Placing Evaluation Module'`
            - 等待 `graspModule.init()` 完成，在 `PlanMotionAction_Service_.feedback` 的 `plan_Status.string` 输出：
                - `string 'INFO: Completed Grasping Evaluation Module'`
3. 输出 Result `PlanMotionAction_Service_.result` 给 **高层任务决策层 Task**

### **2. `\ExecutionMotionAction`**
1. 输入 Goal `ExecutionMotionAction_Client_.goal`
    - `type_A`: 专门储存左臂的`planINFO[]`； `type_B`: 专门储存右臂的`planINFO[]`：
        - 如果只有左/右手臂的信息，则另外一个type为nan
        - 如果同时发布的左臂和右臂的信息，则 `type_A` 和 `type_B` 都有`planINFO[]`
        - 内部处理时，先处理`type_A` 然后处理 `type_B`
    - `action_COMP.arm == LEFT`：用左手臂执行一条轨迹
        - 在 `ExecutionMotionAction_Service_.feedback` 的 `execute_Status.string` 输出：`string 'INFO: Start Arm Execution Module - LEFT Arm'`
    - `action_COMP.arm == RIGHT`：用右手臂执行一条轨迹
        - 在 `ExecutionMotionAction_Service_.feedback` 的 `execute_Status.string` 输出：`string 'INFO: Start Arm Execution Module - RIGHT Arm'`
    - `action_COMP.arm == DUAL`：用两条手臂分别执行两条轨迹
        - 在 `ExecutionMotionAction_Service_.feedback` 的 `execute_Status.string` 输出：`string 'INFO: Start Arm Execution Module - DUAL Arm'`

2. 调用 `traj_segmentParser()` 分解轨迹
    - 在 `ExecutionMotionAction_Service_.feedback` 的 `execute_Status.string` 输出：`string 'INFO: Start Trajectory Segment Parsing'`
    - 根据 `traj_Holder.traj_INFO[i]` 和 `traj_Holder.traj_segment` 将融合轨迹分解为可执行段：
        - `traj_execute_Holder[0]`: grasp FREE_SPACE
        - `traj_execute_Holder[1]`: grasp LINEAR_SEG1 (offset → target)
        - `traj_execute_Holder[2]`: grasp LINEAR_SEG2 (target → offset)
        - `traj_execute_Holder[3]`: place FREE_SPACE
        - `traj_execute_Holder[4]`: place LINEAR_SEG1 (offset → target)
        - `traj_execute_Holder[5]`: place LINEAR_SEG2 (target → offset)
    - 在 `ExecutionMotionAction_Service_.feedback` 的 `execute_Status.string` 输出：`string 'INFO: Completed Trajectory Segment Parsing'`

3. 分段执行轨迹（以 `action_COMP.arm == LEFT/RIGHT` 单臂为例）：
    - **执行阶段 1**：Grasp 接近阶段
        - 在 `execute_Status.string` 输出：`string 'INFO: Execute Phase 1 - Grasp Approach'`
        - 融合并下发轨迹：`traj_execute_Holder[0]` (grasp FREE_SPACE) + `traj_execute_Holder[1]` (grasp LINEAR_SEG1)
        - 调用 `\LeftArmAction_client_` or `\RightArmAction_client_`，执行轨迹
        - 等待 **低层轨迹执行层 Controlros** 返回 Result
        - 检查 `execute_status.success`：
            - 若 `false`，进入错误处理流程
            - 若 `true`，继续执行下一阶段
    
    - **执行阶段 2**：Gripper 关闭（抓取）
        - 在 `execute_Status.string` 输出：`string 'INFO: Execute Phase 2 - Gripper Close'`
        - 调用 `/set_gripper` 服务：
            - `std_srvs/srv/SetBool`
            - `data = false`（关闭夹爪）
        - 等待 Service Response，检查 `success`：
            - 若 `false`，进入错误处理流程
            - 若 `true`，更新 PlanningScene（attach 物体到末端），继续执行下一阶段（暂时不管这个逻辑）
    
    - **执行阶段 3**：Grasp 离开 + Place 接近阶段
        - 在 `execute_Status.string` 输出：`string 'INFO: Execute Phase 3 - Grasp Retreat & Place Approach'`
        - 融合并下发轨迹：`traj_execute_Holder[2]` (grasp LINEAR_SEG2) + `traj_execute_Holder[3]` (place FREE_SPACE) + `traj_execute_Holder[4]` (place LINEAR_SEG1)
        - 调用 `\LeftArmAction_client_` or `\RightArmAction_client_`，执行轨迹
        - 等待 **低层轨迹执行层 Controlros** 返回 Result
        - 检查 `execute_status.success`：
            - 若 `false`，进入错误处理流程
            - 若 `true`，继续执行下一阶段
    
    - **执行阶段 4**：Gripper 打开（释放）
        - 在 `execute_Status.string` 输出：`string 'INFO: Execute Phase 4 - Gripper Open'`
        - 调用 `/set_gripper` 服务：
            - `std_srvs/srv/SetBool`
            - `data = true`（打开夹爪）
        - 等待 Service Response，检查 `success`：
            - 若 `false`，进入错误处理流程
            - 若 `true`，更新 PlanningScene（detach 物体），继续执行下一阶段（暂时不管这个逻辑）
    
    - **执行阶段 5**：Place 离开阶段
        - 在 `execute_Status.string` 输出：`string 'INFO: Execute Phase 5 - Place Retreat'`
        - 下发轨迹：`traj_execute_Holder[5]` (place LINEAR_SEG2)
        - 调用 `\LeftArmAction_client_` or `\RightArmAction_client_`，执行轨迹
        - 等待 **低层轨迹执行层 Controlros** 返回 Result
        - 检查 `execute_status.success`：
            - 若 `false`，进入错误处理流程
            - 若 `true`，当前手臂 GRASP+PLACE 任务完成

4. 分段执行轨迹（`action_COMP.arm == DUAL` 双臂）：
    - 双臂执行时，左右臂的执行阶段进行：（允许异步执行）
        - 执行阶段 1：左臂 & 右臂执行 Grasp 接近阶段
        - 执行阶段 2：左臂 & 右臂调用 `/set_gripper` (data=false)
        - 执行阶段 3：左臂 & 右臂执行 Grasp 离开 + Place 接近阶段
        - 执行阶段 4：左臂 & 右臂调用 `/set_gripper` (data=true)
        - 执行阶段 5：左臂 & 右臂执行 Place 离开阶段
    - 调用 `\DualArmAction_client_` 执行双臂轨迹
    - 双臂 Gripper 操作可并行调用两次 `/set_gripper` 服务

5. 错误处理流程：
    - 得到 **低层轨迹执行层 Controlros** 给的 Result 后：
        - 检查 `execute_status<success, arm_States, retryable>`:
            - 如果 `execute_status.success == true`, 执行下一个阶段；
            - 如果 `execute_status.success == false`：
                - 若 `execute_status.arm_States.retryable == retryable`：
                    - **低层轨迹规划层 Executor** 再次发送同一条轨迹段给 Controlros
                    - 直到 **低层轨迹执行层 Controlros** RESULT：
                        - `execute_status.success == true`
                        - `execute_status.success == false` && `execute_status.arm_States.retryable == cannot retry`
                - 若 `execute_status.arm_States.retryable == cannot retry`：
                    - 在 **低层轨迹规划层 Executor** result 里给出失败
                - 若 `execute_status.arm_States.retryable == none`：
                    - 在 **低层轨迹规划层 Executor** result 里给出成功

6. 输出 Result `ExecutionMotionAction_Service_.result.type_A` / `ExecutionMotionAction_Service_.result.type_A` && `ExecutionMotionAction_Service_.result.type_B` 给 **高层任务决策层 Task**

## Topic 接口
- `Arm_State_Sub`：通过 `\Arm_States_Pub` 向 **低层轨迹执行层 Controlros** 获取当前手臂状态

## Controlros需要的逻辑：

### 状态观测与同步
1. **Executor 必须能观测 Controlros 状态**：
   - Controlros 增加只读 Topic 输出当前 `robot_state` / `gp_sub_state` 状态快照
   - Executor 通过订阅该 Topic 实时获取 Controlros 的执行状态
   - 状态包括：`GP_HOLD`（空闲/保持）、`GP_EXECUTE`（执行中）、`GP_TRANSITION`（切换中）

### 轨迹接收与拒收机制
2. **GP_TRANSITION 期间拒收轨迹**：
   - 当 Controlros 处于 `GP_TRANSITION` 状态时，拒绝接收新轨迹
   - Executor 需等待 Controlros 完成 transition 并回到 `GP_HOLD` 后，才能发送轨迹
   - 拒收响应：返回 `REJECTED_TRANSITION` 状态给 Executor

### 重试机制与错误处理
3. **执行重试最大次数上限**：
   - 设置重试上限（如 MAX_RETRY = 3）
   - 超限后返回 `REJECTED_TRANSITION` 给 Task 层
   - Task 收到后需等待当前 Controlros 执行完毕
   - **重要约束**：轨迹任务必须完成完整的 grasp → place 流程后，才能开始新的 grasp → place 任务

### 夹爪控制
4. **Gripper 服务 `/set_gripper`**：
   - 由外部节点 `gripper_controller` 提供（在 G1 内部 PC 192.168.123.164 启动）
   - 服务类型：`std_srvs/srv/SetBool`
   - Executor 通过 Service Client 调用该服务控制夹爪开合
   - 夹爪操作在轨迹段之间执行（不与轨迹执行并行）


# 2. 模块、语义、函数的定义

## A. 函数定义

### A.1 面向关节求解的函数 `ik_kinematicFunction()`：

- `ik_nullSpaceSeeding()`：用于优化7dof手臂关节表现，给求解器提供合理的Joint Position
    - 需封装到 **底层轨迹规划层 Executor** 外部
    - 输入：
        - `q_current`: 当前机器人关节角
        - `Target_Pose`: 末端想要去的位姿 (T_target)
        - $L_{upper}$: 从 `left_shoulder_pitch_link` 到 `left_elbow_link` 的距离
        - $L_{fore}$: 从 `left_elbow_link` 到 `left_wrist_roll_link` 的距离
    - 计算理想肘部位置：
        - 确定手腕点 $P_W$：根据 Target_Pose 和工具坐标系偏移，算出 $P_W$ 在基座下的坐标
        - 提取当前臂角 $\psi$：
            - 根据 `q_current`，算出当前肘部相对于“零位平面”的旋转角 $\psi_{start}$
            - 如果为了保持姿态，就直接用 $\psi_{start}$；如果是为了避障，这里可以加减偏移量
        - 计算肘关节弯曲角 $q_4$
            - 利用余弦定理：
                - $D_{SW} = ||P_W - P_S||$
                - $q_4 = \pi - \arccos(\frac{L_{upper}^2 + L_{fore}^2 - D_{SW}^2}{2 \cdot L_{upper} \cdot L_{fore}})$
            - G1 的 elbow joint left_elbow_joint 是 revolute，$q_4$ 直接对应 URDF 里的 joint value
        - 计算肘部空间坐标 $P_E$：以 S 为原点， $\vec{SW}$ 为轴，根据臂角 $\psi$ 和边长 $L_{upper}$，算出肘部在 3D 空间中的坐标 $P_E$
    - 反解出种子关节角
        - 有了 $P_E$ 和 $P_W$，算出出一组关节角 $q_{cal}$
        - 肩膀 $q_1, q_2, q_3$
            - G1 机器人肩膀是 pitch-roll-yaw 结构，求一组 $q_1, q_2, q_3$ 使得手臂指向 $P_E$
            - 用 atan2 算出 Pitch 和 Yaw 大概指向的方向
        - 肘部 $q_4$：直接用上面算出来的 q_4
        - 手腕 $q_5, q_6, q_7$：直接填 0 或者填 `q_current` 的值
            - TRAC-IK 对手腕的收敛能力极强，不需要 Seed 很准
    - 输出：根据**N个臂角角度**，得到**N**个包含7个关节的Joint Position种子 `q_seedJoints[N]`
- `ik_solveJoints()`：调用moveit里面的ik求解器
    - 输入：**N**个关节种子 `q_seedJoints[N]`
    - 调用`move_cpp`里面`robot_state::RobotState`的`setFromIK()`，得到 **N** 个7dof关节解 `q_sol[N]`
    - 输出：`q_sol[N]`
- `ik_jointCostFunction()`：代价函数，用于种子关节角在IK求解后找出最优解
    - 需封装到 **底层轨迹规划层 Executor** 外部
    - 输入：`q_seedJoints[N]`、`q_sol[N]`，`q_current[N]`
        - `q_current[N]` 的基准必须与 `action_COMP.type` 对齐：
            - `action_COMP.type == grasp`：`q_current` 取机器人当前 `CurrentState`（来自 `/joint_states` 的测量值，或 MoveIt CurrentState 映射值）
            - `action_COMP.type == place`：`q_current` 取 grasp offset 之后的位姿
                - 该基准用于 `C_{flip}` / 连续性成本与位移成本的计算，避免出现“相对当前姿态连续，但相对 grasp_end 发生跳变”的错误最优解
    - 计算成本（对每个`q_sol[N]`按顺序评估）：
        1. 连续性成本：检查  (Redundancy Angle) 差异（**$q_3$ 肩部旋转** 和 **$q_4$ 肘部** ）
            - 检查**当前解`q_sol[N]`** 与 **种子解`q_seedJoints[N]`** 里面的冗余角（**$q_3$ 肩部旋转** 和 **$q_4$ 肘部** ）是否出现符号突变（正变负）：
                - 如果发生了 Flip，直接标注该解被遗弃，不再用 **评价函数** 评估
                - 如果`q_sol[N]`只有一个解，则pass，继续检查是否在关节跳变范围
                - 如果没发生，继续检查全部关节是否在跳变范围
            - 检查全部关节是否在跳变范围：
                - $||q_{sol} - q_{curr}||_\infty < Threshold$
                - 如果小于 Threshold，不给予惩罚成本， $C_{flip}$ 为 0
                - 如果等于或大于 Threshold(i.e. 1.5rad) 
                    - 按照梯度给予惩罚成本，$C_{flip}$ 从 1.0 到 5.0
                    - 每增加 0.5rad，$C_{flip}$ 增加 1
        2. 加权关节位移成本：机械臂根部关节（Shoulder/Base）承载了整个臂的转动惯量，能耗大，速度慢；而末端关节（Wrist）惯量小，响应快
            - $C_{displ} = \sum_{i=1}^{7} w_i (q_{sol, i} - q_{curr, i})^2$
                - 权重矩阵 $W = diag(w_1, ..., w_7)$
                - $w_1, w_2, w_3$（大臂）较大，例如 `1.0`
                - $w_5, w_6, w_7$ （手腕）较小，例如 `0.2`
            - 鼓励机器多动手腕，少动大臂，这样看起来更灵巧，且能耗更低
        3. 关节限位成本：保持关节在 Joint limit 的舒适区（中间位置），远离死角
            - 调用 MoveIt 的运动学模型 来获取每个关节的物理限位 ($q_min$, $q_max$)
                - `moveit::core::JointModelGroup`, `moveit::core::JointModel`
                - `robot_state->getJacobian(jmg,`
                         `robot_state->getLinkModel(jmg->getLinkModelNames().back()), // 末端 Link`
                         `Eigen::Vector3d::Zero(), // 参考点偏移`
                         `J);`
            - $C_{limit} = \sum_{i=1}^{7} \frac{1}{(q_{max, i} - q_{sol, i})^2} + \frac{1}{(q_{sol, i} - q_{min, i})^2}$
            - U 型函数：当 $q_{sol}$ 接近 $q_{max}$ 或 $q_{min}$ 时，成本会趋向无穷大
            - 排除“虽然可达，但姿态极度扭曲”的解
        4. 可操作度成本：计算该构型下的雅可比矩阵 $J(q)$，Yoshikawa Index
            - 调用：`moveit::core::RobotState`,`Eigen`
                - `robot_state->setJointGroupPositions(jmg, q_sol)`
            - $w = \sqrt{\det(J(q) J(q)^T)}$
            - J 描述 **当前这组关节角 q** 下，关节速度 $\dot{q}$ 和末端速度 $\dot{x}$ 的线性关系
            - 成本定义： 
                - $C_{mani} = \frac{1}{w + \epsilon} \quad (\epsilon \text{ 防止分母为0})$
                - $\epsilon$ 为 1

    - 用评价函数计算每个`q_sol`的代价，排序并选出最优的那个
        - **评价函数**：$$C_{total} = \lambda_1 C_{displ} + \lambda_2 C_{limit} + \lambda_3 C_{mani} + \lambda_4 C_{flip}$$
        - 权重配置策略：
            - **$\lambda_4$ (Flip):** 4.0
            - **$\lambda_1$ (Joint Displacement):** 3.0，优先保证动作幅度小，响应快
            - **$\lambda_2$ (Joint Limit):** 2.0，作为安全偏置项
            - **$\lambda_3$ (Joint Manipulability):** 1.0，选更灵活的那个

## B. 子模块定义

### B.1 IK求最优解：`semantic_ikOptimalJoints()`

#### 工作逻辑
1. 输入：`plan_target[i]` 列表，包含不同物体的 `object_pose`, `h_offset` 等
2. 循环调用：`ik_kinematicFunction()`
    - 对每个 target:
        - 若 `h_offset` 有效，计算预备点 (Pre-Pose) 的 IK，得到 `q_offset` (作为 `stagePre` 的目标)
        - 调用 `ik_nullSpaceSeeding()` 计算目标点 `object_pose` 的种子关节
        - 调用 `ik_solveJoints()` 计算目标关节 `q_target`
        - 调用 `ik_jointCostFunction()` 计算每个关节的代价
    - 输出每个物体的 `q_target` (及 `q_offset`) 和代价 `Cost_IK`
3. **IK 成功判定**：对每个物体检查 4 个条件
    - `grasp_target_ok`：grasp target 的 original 或 symmetric 至少一个成功
    - `grasp_offset_ok`：grasp offset 的 original 或 symmetric 至少一个成功
    - `place_target_ok`：place target 成功
    - `place_offset_ok`：place offset 成功
    - **4 条件全部满足 → `ik_success = true`**
    - **任意条件失败 → `ik_success = false`，移动到 OOB/SWITCH zone**
4. 根据代价函数，对 IK 成功的物体进行排序
5. 输出：`ikJoints_Holder`, `object_iKSorted`


### B.2 轨迹规划: `semantic_pathPlanning(action_COMP.stage, action_COMP.type, traj_id_prev, q_start, q_offset, q_target)`

#### 工作逻辑
1. 输入：`action_COMP.stage, action_COMP.type, q_start, q_offset, q_target`
2. `action_COMP.stage`：根据不同情况，分配不同的规划器：
    - `action_COMP.stage == init`: `planer_alg == string RRTConnect` (默认 RRTConnect)
        - `action_COMP.type == grasp`：
            - 建立 `traj_id`，贯穿当前流程 
            - 首先调用`semantic_pathPlanning.stagePre()`, 得到从当前位置到 grasp offset 位姿的轨迹
                - 输出轨迹信息 `plan_free_Msg[]`
                - 设置 `traj_segment.segment_type = FREE_SPACE`
                - 设置 `traj_segment.boundary_index = -1`
            - 第一次调用`semantic_pathPlanning.stageOngoing()`, 得到接近 grasp target 位姿的轨迹
                - 完成后，当前机械臂末端位姿应该是 target 的位姿
                - 拿到当前步骤的 `plan_linear_Msg_cache[i]`, `linear_traj_Holder_cache[i]`
                    - 临时存放，结构和`plan_linear_Msg[]` & `linear_traj_Holder[]` 一样
                - 记录 `linear_traj_Holder_cache[i].traj_data.points.size()` 作为 `boundary_index`
            - 模拟调用 `gripper_execution()` 模块打开夹抓：
                - 1.5秒
                - 关闭夹抓，对 planning scene 暂时更新，给末端加上物体
                    - 此时不更新 `scene_id`, 因为给末端加物体只是暂时的，等完成place之后就恢复原状了
                - 更新 `scene_token` (0 -> 1)，标记当前scene有物体附着
            - 第二次调用`semantic_pathPlanning.stageOngoing()`, 得到接近 target 位姿的轨迹
                - 完成后，当前机械臂末端位姿应该是 offset 的位姿
                - 拿到当前步骤的 `plan_linear_Msg_cache[j]`, `linear_traj_Holder_cache[j]`
            - 将 `linear_traj_Holder_cache[i]` 和 `linear_traj_Holder_cache[j]` 按顺序融合成一条轨迹，输入到 `linear_traj_Holder[]`
                - 设置 `traj_segment.segment_type = LINEAR_SEG1` (标识整段包含 SEG1 + SEG2)
                - 设置 `traj_segment.boundary_index` = 前面记录的分割点索引
            - 将 `plan_linear_Msg_cache[i]` 和 `plan_linear_Msg_cache[j]` 合并，输入到 `plan_linear_Msg[]`
            - 清空 `linear_traj_Holder_cache[], plan_linear_Msg_cache[]`

        - `action_COMP.type == place`：
            - 建立 `traj_id`，贯穿当前流程 
            - 首先调用`semantic_pathPlanning.stagePre()`, 得到从上一段 grasp 到 place 的 offset 位姿的轨迹
                - 输出轨迹信息 `plan_free_Msg[]`
                - 设置 `traj_segment.segment_type = FREE_SPACE`
                - 设置 `traj_segment.boundary_index = -1`
            - 第一次调用`semantic_pathPlanning.stageOngoing()`, 得到接近 place target 位姿的轨迹
                - 完成后，当前机械臂末端位姿应该是 target 的位姿
                - 拿到当前步骤的 `plan_linear_Msg_cache[i]`, `linear_traj_Holder_cache[i]`
                    - 临时存放，结构和`plan_linear_Msg[]` & `linear_traj_Holder[]` 一样
                - 记录 `linear_traj_Holder_cache[i].traj_data.points.size()` 作为 `boundary_index`
            - 模拟调用 `gripper_execution()` 模块关闭夹抓：
                - 1.5秒
                - 对 planning scene 暂时更新，给末端加上物体
                    - 此时不更新 `scene_id`, 因为给末端加物体只是暂时的，等完成place之后就恢复原状了
                - 更新 `scene_token` (1 -> 0)，标记当前scene物体分离
            - 第二次调用`semantic_pathPlanning.stageOngoing()`, 得到接近 target 位姿的轨迹
                - 完成后，当前机械臂末端位姿应该是 offset 的位姿
                - 拿到当前步骤的 `plan_linear_Msg_cache[j]`, `linear_traj_Holder_cache[j]`
            - 将 `linear_traj_Holder_cache[i]` 和 `linear_traj_Holder_cache[j]` 按顺序融合成一条轨迹，输入到 `linear_traj_Holder[]`
                - 设置 `traj_segment.segment_type = LINEAR_SEG1` (标识整段包含 SEG1 + SEG2)
                - 设置 `traj_segment.boundary_index` = 前面记录的分割点索引
            - 将 `plan_linear_Msg_cache[i]` 和 `plan_linear_Msg_cache[j]` 合并，输入到 `plan_linear_Msg[]`
            - 清空 `linear_traj_Holder_cache[]` 和 `plan_linear_Msg_cache[]`
        - init()阶段输出：`plan_free_Msg[]`, `linear_traj_Holder[]`, `plan_linear_Msg[]`

    - `action_COMP.stage == evaluate`: `planer_alg == string RRTStar` (默认 RRTStar)
        - `action_COMP.type == grasp`：
            - 建立 `traj_id[]`，贯穿当前流程 
            - 首先调用`semantic_pathPlanning.stagePre()`, 得到从当前位置到 grasp offset 位姿的轨迹
                - 输出轨迹信息和轨迹： `free_traj_Holder[]` & `plan_free_Msg[]`
            - 索引 `linear_traj_Holder[]`, 找到在 init stage 得到的 grasp offset 到 target 再回到 offset 位姿的轨迹
                - `action_INFO[]<scene_id, stage_id, op_id>`
                - `object_INFO<object_id, class<name, type>>`
                - `action_COMP.type == GRASP`
                - `action_COMP.stage == INIT`
            - 进行轨迹融合，分别将轨迹放到 `traj_Holder[]`，轨迹信息融合后放到 `plan_Msg[]`

        - `action_COMP.type == place`：
            - 建立 `traj_id[]`，贯穿当前流程 
            - 首先调用`semantic_pathPlanning.stageOngoing()`, 得到从上一段 grasp 到 place 的 offset 位姿的轨迹
                - 输出轨迹信息和轨迹： `free_traj_Holder[]` & `plan_free_Msg[]`
            - 索引 `linear_traj_Holder[]`, 找到在 init stage 得到的 place offset 到 target 再回到 offset 位姿的轨迹
                - `action_INFO[]<scene_id, stage_id, op_id>`
                - `object_INFO<object_id, class<name, type>>`
                - `action_COMP.type == PLACE`
                - `action_COMP.stage == INIT`
            - 进行轨迹融合，分别将轨迹放到 `traj_Holder[]`，轨迹信息融合后放到 
        - evaluate()阶段输出：`free_traj_Holder[]`, `plan_free_Msg[]`, `linear_traj_Holder[]`, `plan_linear_Msg[]`, `traj_Holder[]`, `plan_Msg[]`
4. 输出：
    - `init()`: `plan_free_Msg[]`, `linear_traj_Holder[]`, `plan_linear_Msg[]`
    - `evaluate()`: 
        - `free_traj_Holder[]`, `plan_free_Msg[]`, `linear_traj_Holder[]`, `plan_linear_Msg[]`
        - 可执行轨迹信息 `traj_Holder[]`, `plan_Msg[]`

### B.2.1 轨迹规划：`semantic_pathPlanning.stagePre(action_COMP.type, planer_alg, q_start, q_offset)`

#### 工作逻辑
1. 输入：`action_COMP.type, q_start, q_offset`
    - `action_COMP.type`: 
        - `action_COMP.type == grasp`, `q_start` 从 `object_iKSorted` 取得手臂当前的位置
            - 检查：若 `object_iKSorted` 标记 IK 失败，停止当前流程，报错
        - `action_COMP.type == place`, `q_start` 当前物体在grasp offset 的位姿，也就是grasp下的q_sol
    - `q_offset`： 手臂目标位置，是offset之后的点
2. 调用 `semantic_planner(planner, planer_alg, q_init, q_final)`:
    - 输入：
        - `planner = string FREE_SPACE`
        - `q_init == q_start`, `q_final == q_offset`
    - 计算轨迹
        - 规划不成功： 
            - 输出 `plan_linear_Msg[]<success, object_INFO, action_INFO, action_COMP, planLinearINFO>`
            - 标注失败
        - 规划成功：
            - 输出 `plan_linear_Msg[]<success, object_INFO, action_INFO, action_COMP, planLinearINFO>`
            - 标注成功
3. 输出：轨迹信息 `plan_linear_Msg[]`

### B.2.2 轨迹规划：`semantic_pathPlanning.stageOngoing(action_COMP.type, planer_alg, q_start, q_end)`

#### 工作逻辑
1. 输入：`action_COMP.type, q_offset`
    - `action_COMP.type`: 
        - `action_COMP.type == grasp`, 当前任务下的 offset Joints `q_offset`
        - `action_COMP.type == place`, 当前任务下的 offset Joints `q_offset` 
    - `q_target`：物体 Target Pose 的 Joints
2. 调用 `semantic_planner(planner, planer_alg, q_init, q_final)`:
        - 输入：
            - `planner = string LINEAR`
            - `q_init == q_start`, `q_final == q_end`
        - 计算轨迹
        - 规划成功：
            - 输出 `traj_result()`
            - 在 `plan_cache_Msg[].success` 标注 Success
                - 结构格式和 `plan_Msg[]`一样，但只能存2条轨迹信息
                - 完成当前调用后清零
            - 从 `traj_result()` 提取轨迹信息，储存在 `traj_cache[](traj_INFO, traj_COMP, action_COMP, traj_data)`
                - 格式和 `traj_Holder` 一样，但只能存2条轨迹
                - 完成当前调用后清零
        - 规划不成功： 在 `plan_Msg.success` 标注 Failure，不再执行下面的流程，直接输出
3. 输出：轨迹信息 `plan_Msg_cache[]`, `traj_Holder_cache[]`


### B.3 轨迹规划器的选择：`semantic_planner(planner, planer_alg, q_init, q_final)`

- 输入：`string planner, q_init, q_final`
- 检查 `planner`:
    - `planner = FREE_SPACE`: 执行基于OMPL的 Joint Space 规划：
        - `planer_alg` 来决定用什么规划器
        - 调用 ROS 2 Service: /plan_kinematic_path (moveit_msgs/srv/GetMotionPlan)
        - 接收响应: MotionPlanResponse
        - 检查 error_code.val：
            - 若为 SUCCESS (1): 进入下一步
            - 若失败: 抛出异常或返回空轨迹，并记录具体错误码 (如 INVALID_MOTION_PLAN 或 PLANNING_FAILED)。
    - `planner = LINEAR`: 执行基于 Pilz 的 Cartesian Space 规划：
        - 调用 ROS 2 Service: /plan_kinematic_path (moveit_msgs/srv/GetMotionPlan)
        - 接收响应: MotionPlanResponse
        - 检查 error_code.val：
            - 若为 SUCCESS (1): 进入下一步
            - 若失败: 抛出异常或返回空轨迹，并记录具体错误码 (如 INVALID_MOTION_PLAN 或 PLANNING_FAILED)。
- 调用`traj_INFO_Evaluator()`, 计算轨迹信息：
    - 遍历 joint_trajectory.points
    - 计算相邻路点间的欧几里得距离 或 关节空间范数 (L2 Norm)
    - 赋值给 `traj_distance`
- 将结果写入： `traj_result()`
    - `traj_result.trajectory`: 原始轨迹数据。
    - `traj_result.traj_distance`: 计算出的长度
    - `traj_result.planning time`: 计算规划用时
- 输出：`traj_result()`


### B.4 轨迹分段解析：`traj_segmentParser(traj_Holder[], plan_Msg[])`

#### 目标
- 将 PlanMotion 阶段输出的融合轨迹 `traj_Holder[]` 分解为 ExecutionMotion 可分段执行的轨迹
- 根据 `traj_segment` 信息，将 GRASP 和 PLACE 的轨迹按语义分离

#### 工作逻辑
1. 输入：`traj_Holder[]`, `plan_Msg[]`
    - `traj_Holder[]`: 融合后的轨迹数据
    - `plan_Msg[]`: 融合后的轨迹信息
2. 遍历 `traj_Holder[]`，按 `action_COMP.type` 和 `traj_segment.segment_type` 分解轨迹：
    - 对于 `action_COMP.type == GRASP`：
        - 提取 `segment_type == FREE_SPACE` → `traj_execute_Holder[grasp_free]`
        - 提取 `segment_type == LINEAR_SEG1` → `traj_execute_Holder[grasp_linear1]`
        - 提取 `segment_type == LINEAR_SEG2` → `traj_execute_Holder[grasp_linear2]`
    - 对于 `action_COMP.type == PLACE`：
        - 提取 `segment_type == FREE_SPACE` → `traj_execute_Holder[place_free]`
        - 提取 `segment_type == LINEAR_SEG1` → `traj_execute_Holder[place_linear1]`
        - 提取 `segment_type == LINEAR_SEG2` → `traj_execute_Holder[place_linear2]`
3. 对于融合轨迹（如 linear 轨迹包含 SEG1 + SEG2），使用 `boundary_index` 分割：
    - 从 `traj_data.points[]` 中根据 `boundary_index` 切分为两段
    - SEG1: `points[0]` ~ `points[boundary_index]`
    - SEG2: `points[boundary_index]` ~ `points[end]`
4. 组装 `traj_execute_Holder[]` 数组：
    - `traj_execute_Holder[0]`: grasp FREE_SPACE 轨迹
    - `traj_execute_Holder[1]`: grasp LINEAR_SEG1 轨迹
    - `traj_execute_Holder[2]`: grasp LINEAR_SEG2 轨迹
    - `traj_execute_Holder[3]`: place FREE_SPACE 轨迹
    - `traj_execute_Holder[4]`: place LINEAR_SEG1 轨迹
    - `traj_execute_Holder[5]`: place LINEAR_SEG2 轨迹
5. 输出：`traj_execute_Holder[]`

#### 轨迹融合规则（用于 ExecutionMotion 分阶段下发）
- **阶段 1 融合**：`traj_execute_Holder[0]` + `traj_execute_Holder[1]` (grasp FREE_SPACE + grasp LINEAR_SEG1)
- **阶段 3 融合**：`traj_execute_Holder[2]` + `traj_execute_Holder[3]` + `traj_execute_Holder[4]` (grasp LINEAR_SEG2 + place FREE_SPACE + place LINEAR_SEG1)
- **阶段 5 单独**：`traj_execute_Holder[5]` (place LINEAR_SEG2)


## C. 模块定义

### C.1 抓取模块：`graspModule(init, evaluate)`

### C.1.1  `graspModule.init(action_INFO, action_COMP, plan_target[])`

#### 工作逻辑
1. 输入：`action_INFO, action_COMP, plan_target[]`
    - `action_INFO<scene_id, stage_id, op_id>`
    - `action_COMP<type, stage, arm>`: GRASP, init, LEFT/RIGHT/DUAL
    - `plan_target[]<object_INFO, object_pose, h_offset>`: 待处理目标列表
2. 评估 IK：
    - 调用 `semantic_ikOptimalJoints(plan_target)` 对所有目标进行 IK 求解与排序
        - 在 `PlanMotionAction_Service_.feedback` 的 `plan_Status.string` 输出：
            - `string 'INFO - Grasping Initialization Module: Start IK Solving'`
    - 将结果写入 `ikJoints_Holder`
    - 更新 `object_iKSorted`
    - 在 `PlanMotionAction_Service_.feedback` 的 `plan_Status.string` 输出：
        - `string 'INFO - Grasping Initialization Module: Complete IK Solving'`
3. 快速规划 (Plan Quick)：
    - 对每个求解成功的物体调用 `semantic_pathPlanning(action_COMP.stage, action_COMP.type, q_start, q_offset, q_target)`
        - 输入：
            - `action_COMP.stage == init`
            - `action_COMP.type == GRASP`
        - 在 `PlanMotionAction_Service_.feedback` 的 `plan_Status.string` 输出：
            - `string 'INFO - Grasping Initialization Module: Start Quick Planning'`
        - 输出： 轨迹信息 `plan_free_Msg[]`, `linear_traj_Holder[]`, `plan_linear_Msg[]`
    - 在 `PlanMotionAction_Service_.feedback` 的 `plan_Status.string` 输出：
        - `string 'INFO - Grasping Initialization Module: Complete Quick Planning'`
4. 输出：`plan_free_Msg[]`, `linear_traj_Holder[]`, `plan_linear_Msg[]`

### C.1.2 `graspModule.evaluate()`

#### 工作逻辑
1. 输入：`action_INFO, action_COMP, plan_target[]`
    - `action_INFO<scene_id, stage_id, op_id>`
    - `action_COMP<type, stage, arm>`: GRASP, evaluate, LEFT/RIGHT/DUAL
    - `plan_target[i]<object_INFO, object_pose, h_offset>`: 待处理目标
2. IK 检查：
    - 检查 `object_iKSorted` 是否已有有效解
        - 在 `PlanMotionAction_Service_.feedback` 的 `plan_Status.string` 输出：
            - `string 'INFO - Grasping Evaluation Module: Start IK Check'`
        - 若无，跳过当前的点
3. 精细规划 (Plan Final)：
    - 调用 `semantic_pathPlanning(action_COMP.stage, action_COMP.type, q_start, q_offset, q_target)`
        - 输入：
            - `action_COMP.stage == evaluate`
            - `action_COMP.type == GRASP`
        - 在 `PlanMotionAction_Service_.feedback` 的 `plan_Status.string` 输出：
            - `string 'INFO - Grasping Initialization Module: Start Final Planning'`
        - 输出： 
            - `free_traj_Holder[]`, `plan_free_Msg[]`, `linear_traj_Holder[]`, `plan_linear_Msg[]`
            - 可执行轨迹信息 `traj_Holder[]`, `plan_Msg[]`
    - 在 `PlanMotionAction_Service_.feedback` 的 `plan_Status.string` 输出：
        - `string 'INFO - Grasping Evaluation Module: Complete Final Planning'`
4. 输出：
    - `free_traj_Holder[]`, `plan_free_Msg[]`, `linear_traj_Holder[]`, `plan_linear_Msg[]`
    - 可执行轨迹信息 `traj_Holder[]`, `plan_Msg[]`


### C.2 放置模块：`placeModule(init, evaluate)`

### C.2.1 `placeModule.init()`

#### 工作逻辑
1. 输入：`action_INFO, action_COMP, plan_target[]`
    - `action_INFO<scene_id, stage_id, op_id>`
    - `action_COMP<type, stage, arm>`: PLACE, init, LEFT/RIGHT/DUAL
    - `plan_target[]<object_INFO, object_pose, h_offset>`: 待处理目标列表
2. 评估 IK：
    - 调用 `semantic_ikOptimalJoints(plan_target)` 对所有目标进行 IK 求解与排序
        - 在 `PlanMotionAction_Service_.feedback` 的 `plan_Status.string` 输出：
            - `string 'INFO - Placing Initialization Module: Start IK Solving'`
    - 将结果写入 `ikJoints_Holder`
    - 更新 `object_iKSorted`
    - 在 `PlanMotionAction_Service_.feedback` 的 `plan_Status.string` 输出：
        - `string 'INFO - Placing Initialization Module: Complete IK Solving'`
3. 快速规划 (Plan Quick)：
    - 对每个求解成功的物体调用 `semantic_pathPlanning(action_COMP.stage, action_COMP.type, q_start, q_offset, q_target)`
        - 输入：
            - `action_COMP.stage == init`
            - `planer_alg == string RRTConnect`
            - `action_COMP.type == PLACE`
        - 在 `PlanMotionAction_Service_.feedback` 的 `plan_Status.string` 输出：
            - `string 'INFO - Placing Initialization Module: Start Quick Planning'`
        - 输出： 轨迹信息 `plan_Msg[], traj_Holder[]`
    - 在 `PlanMotionAction_Service_.feedback` 的 `plan_Status.string` 输出：
        - `string 'INFO - Placing Initialization Module: Complete Quick Planning'`
4. 输出：`plan_free_Msg[]`, `linear_traj_Holder[]`, `plan_linear_Msg[]`

### C.2.2 `placeModule.evaluate()`

#### 工作逻辑
1. 输入：`action_INFO, action_COMP, plan_target[]`
    - `action_INFO<scene_id, stage_id, op_id>`
    - `action_COMP<type, stage, arm>`: Place, evaluate, LEFT/RIGHT/DUAL
    - `plan_target[i]<object_INFO, object_pose, h_offset>`: 待处理目标
2. IK 检查：
    - 检查 `object_iKSorted` 是否已有有效解
        - 在 `PlanMotionAction_Service_.feedback` 的 `plan_Status.string` 输出：
            - `string 'INFO - Placing Evaluation Module: Start IK Check'`
        - 若无，跳过当前的点
3. 精细规划 (Plan Final)：
    - 调用 `semantic_pathPlanning(action_COMP.stage, action_COMP.type, q_start, q_offset, q_target)`
        - 输入：
            - `action_COMP.stage == evaluate`
            - `action_COMP.type == PLACE`
        - 在 `PlanMotionAction_Service_.feedback` 的 `plan_Status.string` 输出：
            - `string 'INFO - Placing Initialization Module: Start Final Planning'`
        - 输出： 
            - `free_traj_Holder[]`, `plan_free_Msg[]`, `linear_traj_Holder[]`, `plan_linear_Msg[]`
            - 可执行轨迹信息 `traj_Holder[]`, `plan_Msg[]`
    - 在 `PlanMotionAction_Service_.feedback` 的 `plan_Status.string` 输出：
        - `string 'INFO - Placing Evaluation Module: Complete Final Planning'`
4. 输出：
    - `free_traj_Holder[]`, `plan_free_Msg[]`, `linear_traj_Holder[]`, `plan_linear_Msg[]`
    - 可执行轨迹信息 `traj_Holder[]`, `plan_Msg[]`

