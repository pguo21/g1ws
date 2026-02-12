# 底层-轨迹规划层 Executor 框架

**Version**: V1.2
**Type**: c++, `g1_motion_executor.cpp`

# 0. 数据和结构体定义

> 说明：本章节用于定义**本文档涉及的全部数据体**（字段语义 + 在 C++/ROS 消息层的常见类型形态）。
> 某些“只在某个接口字段里出现、且强依赖该接口语义”的结构体（例如 `related_planINFO`）会放在对应接口小节里定义，增强可读性。

### **0.1 基础字段类型**

- `object_id`: `int32`/`uint32`（同一 work zone 内唯一即可）
- `class<name, type>`: `str`, 物体名字，物体种类
- `pose`: `geometry_msgs::msg::Pose`（包含 `position` + `orientation`）
- `header`: `std_msgs::msg::Header`
- `err_code`: `int32`
- `err_msg`: `string`

### **0.2 `action_COMP<type, stage, arm>`（枚举/字符串均可）**

- `type`: `GRASP` / `PLACE`
- `stage`: `INIT` / `EVALUATE` / `EXECUTE`
- `arm`: `LEFT` / `RIGHT` / `DUAL`

### **0.3 `action_INFO<scene_id, stage_id, op_id>`**

- `stage_id`: 当前 Stage 的编号（由 Task 维护，并在 Task↔Executor 通信中携带）
    - 每个 Stage 有专属编号（例如 Stage1/2/3…），Task 在进入 Stage 时更新
    - `traj_Holder` 的清空/导出以 `stage_id` 为粒度：切换 Stage 时导出 `.csv` 并清理该 `stage_id` 的轨迹缓存
- `op_id`: Executor 内部维护的请求编号（每次 Task 调用一次 Action，就生成一个新的 `op_id`）
    - 目的：让日志/回放能精确定位到“某次调用/某次规划/某次执行”
    - Stage 结束后 `op_id` 计数可清零；`stage_id` 保留
- `scene_id`: 上层传递的场景版本号（对齐 PlanningScene 的版本）

### **0.4 `execute_status(success, execute_arm, arm_status, gp_sub_state, err_code, err_msg, retryable)`**

- **调度字段**：
    - `arm_status`: Busy/Ready（上层调度仅依赖此字段）
- **诊断字段**：
 - **诊断字段**：
    - `gp_sub_state`: GP_HOLD/GP_TRANSITION/GP_PLANEXE/...
    - `err_code`: 错误码
    - `err_msg`: 错误信息
    - `retryable`: 是否可重试

### **0.5 PlanMotion 物体抓放标记 `scene_token`

- 用于描述 attach/detach 造成的 PlanningScene 内部状态差异
    - 例如 grasp 后“物体已附着到末端”
- 可根据 `action_COMP.type` + `related_planINFO` 推导本次规划应采用的场景状态
    - 规划 `GRASP`: 默认 `scene_token = 0`（未附着）
    - 规划 `PLACE`: 默认 `scene_token = 1`（视为“已完成 grasp、物体附着”）
- 只有在“跨 stage 异常恢复/中断续跑/外部修改 PlanningScene 状态”的场景才把 `scene_token` 提为接口字段

### **0.6 PlanMotion ik Joints姿态储存 `ikJoints_Holder`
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
    - `object_iKSorted[i]<object_INFO, action_COMP, bool success, q_sol_id, Cost_IK>`
        - `Cost_IK == Cost_Total`
        - `q_sol_id == ikJoints_Holder.ikJoints_INFO.q_sol_id`
- `ikJoints_Holder(ikJoints_INFO, ikJoints_COMP, q_sol_data)`
    - `ikJoints_INFO<object_INFO, action_INFO, q_sol_id>`: 轨迹基础信息 
        - `object_INFO<object_id, class>`
            - `class<name, type>`
        - `action_INFO<scene_id, stage_id, op_id>`
        - `q_sol_id`: Joints 标号（**stage_id 作用域内唯一**）
            - 分配规则：对同一 `stage_id` 下成功写入 `ikJoints_Holder` 的轨迹按写入顺序单调递增
            - 允许复用：不同 `stage_id` 的 `q_sol_id` 可重复
    - `ikJoints_COMP<Cost_Displ, Cost_Limit, Cost_Manip, Cost_Flip, Cost_Total, action_COMP>`: 轨迹详情
        - `Cost_Displ, Cost_Limit, Cost_Manip, Cost_Flip, Cost_Total`: 来自`ik_jointCostFunction()`
        - `action_COMP<type, stage, arm>`: grasp/place, init/evaluate/execute, LEFT/RIGHT/DUAL
    - `q_sol_data`: Joints数据
        - `joint_names`: 关节名称列表
        - `positions`: 对应关节的解 (7 DOF values)

### **0.7 PlanMotion 轨迹储存 `traj_Holder`

- 储存轨迹，不需要向 **高层任务决策节点 Task** 发送整条轨迹就能决策用哪条轨迹去执行
- `traj_Holder` 的生命周期与 `stage_id` 绑定
    - 切换 Stage 时导出 `Trajectory_Stage $stage_id$.csv`
    - 清空该 `stage_id` 的全部轨迹
        - 以 `stage_id` 分桶；桶内按 `op_id` 区分每次调用
        - 触发清空：Task 切换 Stage（`stage_id` 变化）时，Executor 输出该 `stage_id` 的全部轨迹 `.csv` 并清理
        - 设置上限：按当前 stage 中抓取和放置点数量设置轨迹条数，上限是 **50条**
        - 索引化：用 SQLite（或 LMDB）做 key-value 存储，key 使用<stage_id, op_id, traj_id>，必要时加<action_COMP.type, action_COMP.tage>
        - 查找顺序：先查内存 cache miss 再查 SQLite，避免扫文件
        - 淘汰策略：Stage 切换后输出与清理
- `traj_Holder` 只写入成功规划的轨迹；失败只在 `plan_Msg` 里体现，不落盘轨迹数据
    - `plan_Msg[i]<bool success, action_COMP, int32 err_code, string err_msg>`
- `traj_Holder(traj_INFO, traj_COMP, action_COMP, traj_data)`
    - `traj_INFO<object_INFO, action_INFO, traj_id>`: 轨迹基础信息 
        - `object_INFO<object_id, class>`
            - `class<name, type>`
        - `action_INFO<scene_id, stage_id, op_id>`
        - `traj_id`: 轨迹标号（**stage_id 作用域内唯一**）
            - 分配规则：对同一 `stage_id` 下成功写入 `traj_Holder` 的轨迹按写入顺序单调递增
            - 允许复用：不同 `stage_id` 的 `traj_id` 可重复
    - `traj_COMP<traj_planner, plan_time, traj_distance, action_COMP>`: 轨迹详情
        - `traj_planner`: 规划器名称
        - `plan_time`: 规划时间
        - `traj_distance`: 调用`traj_INFO_Evaluator`求解
        - `action_COMP<type, stage, arm>`: grasp/place, init/evaluate/execute, LEFT/RIGHT/DUAL
    - `traj_data`: 轨迹
        - `joint_names`: 关节名称列表
        - `q_trajStart`: 轨迹起点
        - `q_trajEnd`: 轨迹终点
        - `points`: 包含 `positions`, `velocities`, `accelerations`, `time_from_start` 的轨迹点序列


# 1. 接口定义

## Action Clients 接口定义

### **1. `\PlanMotionAction_Service`**（Task - Executor）

#### Goal 输入：`planMotion.goal(header, action_INFO, action_COMP, plan_target[i])`
1. **定义**: Task → Executor
    - **高层任务决策节点 Task** 给出当前物体的抓放任务的全部信息，包含执行的手臂、抓取点、放置点等  
2. **场景信息**：`action_INFO<scene_id, stage_id, op_id>`
3. **操作信息**: `action_COMP<type, stage, arm>`
4. **物体信息**：`plan_target(object_INFO, h_offset, related_planINFO)`
5. **接口具体定义**：
    - `planMotion.goal(header, action_INFO, action_COMP, plan_target)`
    - `header`: 标准 ROS Header，含时间戳 Stamp 与坐标系 frame_id
    - `action_INFO<scene_id, stage_id, op_id>`: 
        - `stage_id`: Task 维护的 Stage 编号
        - `op_id`: 为本次执行请求生成的请求编号
        - `scene_id`: 场景版本号，上层传递下来
    - `action_COMP<type, stage, arm>`: grasp/place, init/evaluate/execute, LEFT/RIGHT/DUAL
    - `plan_target[i]<object_INFO, object_pose, h_offset, related_planINFO>`: 待处理目标列表
        - `object_INFO<object_id, class>`: 物体id、物体类别
            - `class<name, type>`
        - `object_pose`: 物体目标位姿 & 多维数组，包含单个物体的 `position` 和 `orientation`
        - `h_offset<bool success, action_COMP.type>`: true/false, true话按 `h_offset.grasp` 或 `h_offset.place` 生成offset距离
    - `related_planINFO[i]<related_op_id, related_traj_id>`
        - `struct related_planINFO { std::string related_op_id; int32_t related_traj_id; };`
        - 仅`action_COMP.type=PLACE` 有效，放在接口处定义增强可读性
        - 用于 `place` 规划/执行时引用关联的 `grasp` 轨迹（让 place 的 `q_start/q_current` 绑定 grasp 轨迹终点）
        - `related_op_id`: 被引用的 `grasp` 规划结果对应的 `planINFO.op_id`
        - `related_traj_id`: 对应被引用的 `grasp` 轨迹 `planINFO.traj_id`
        - **约束**：
            - Executor 需根据 `related_planINFO` 从 `traj_Holder` 中调取对应 grasp 的 `q_trajEnd`，作为本次 Place 规划的 `q_start`
            - 若缺失/无效：place 规划必须直接报错（例如 `PLAN_NOT_FOUND` / `INVALID_GOAL`），禁止退化为“用当前状态当起点”

#### Feedback 输出：`planMotion.feedback(header, action_INFO, action_COMP, plan_Msg)`
1. **定义**：Executor → Task
    - 向 **高层任务决策节点 Task** 发送当前 Goal 执行状态
2. **场景信息**：`action_INFO<scene_id, stage_id, op_id>`
3. **操作信息**: `action_COMP<type, stage, arm>`
4. **规划反馈**：`plan_Msg<bool, action_COMP, int32 err_code, string err_msg>` 
5. **接口具体定义**：
    - `header`: 标准 ROS Header，含时间戳
    - `action_INFO<scene_id, stage_id, op_id>`
    - `plan_Msg[i]<bool success, action_COMP, int32 err_code, string err_msg>`
        - `bool success`: 动作成功规划 → true 
        - `action_COMP<type, stage, arm>`
        - `int32 err_code`：动作成功规划 → 1；IK没解 → -1; 碰撞检测有问题 → -2 
        - `string err_ms`：错误信息; 动作成功规划 → None; 失败则例如 "Planning failed" 或 "IK not found"

#### Result 输出：`planMotion.result(header, action_INFO, object_iKSorted, plan_Msg[i], planINFO[i])`
1. **定义**：Executor → Task
    - 向 **高层任务决策节点 Task** 发送当前物体抓放任务全部信息
2. **场景信息**：`action_INFO<scene_id, stage_id, op_id>`
3. **IK重排序**：`object_iKSorted[i]<object_INFO, action_COMP, bool success, q_sol_id, Cost_IK>`
4. **规划反馈**：`plan_Msg<bool, action_COMP, int32 err_code, string err_msg>` 
5. **轨迹信息**：`planINFO<traj_Holder.traj_INFO, traj_Holder.traj_COMP>`
6. **接口具体定义**：
    - `header`: 标准 ROS Header，含时间戳
    - `action_INFO<scene_id, stage_id, op_id>`
    - `object_iKSorted[i]<object_INFO, action_COMP, bool success, q_sol_id, Cost_IK>`
        - 排序后的物体id、物体类别、bool(true)是求解成功，目标位姿对应关节角id、IK求解代价
        - `object_INFO<object_id, class>`
            - `class<name, type>`
    - `plan_Msg[i]<bool success, action_COMP, int32 err_code, string err_msg>`
    - `planINFO[i]<traj_Holder.traj_INFO, traj_Holder.traj_COMP>`
        - 对全部位姿规划后的轨迹索引与轨迹信息
        - `traj_Holder.traj_COMP<traj_planner, plan_time, traj_distance, action_COMP>`
        - `traj_COMP<traj_planner, plan_time, traj_distance, action_COMP>`


### **2.`\ExecutionMotionAction_Service`**（Task - Executor）

#### Goal 输入：`executeMotion.goal(type_A, type_B)`

> 输入 1:
- `executeMotion.goal.type_A(header[A], action_INFO[A], action_COMP[A], planINFO[A], planINFO[A]])`
- `executeMotion.goal.type_B(nan, nan, nan, nan, nan)`
> 输入 2: 
- `executeMotion.goal.type_A(header[A], action_INFO[A], action_COMP[A], planINFO[A], planINFO[A]])`
- `executeMotion.goal.type_B(header[B], action_INFO[B], action_COMP[B], planINFO[B], planINFO[B]])`

1. **定义**: Task → Executor
    - **高层任务决策节点 Task** 给出当前需要执行的轨迹全部信息 
2. **场景信息**：`action_INFO<scene_id, stage_id, op_id>`
3. **操作信息**: `action_COMP<type, stage, arm>`
4. **执行信息**：`planINFO[i]<traj_Holder.traj_INFO, traj_Holder.traj_COMP>`
5. **接口具体定义**：
    - `header`: 标准 ROS Header，含时间戳 Stamp 与坐标系 frame_id
    - `action_INFO<scene_id, stage_id, op_id>`: 
        - `stage_id`: Task 维护的 Stage 编号
        - `op_id`: 为本次执行请求生成的请求编号
        - `scene_id`: 场景版本号，上层传递下来
    - `action_COMP<type, stage, arm>`: grasp/place, init/evaluate/execute
        - `arm == LEFT/RIGHT`: 只有
        - `arm == DUAL`: 
    - `planINFO[i]<traj_Holder.traj_INFO, traj_Holder.traj_COMP>`
        - 对全部位姿规划后的轨迹索引与轨迹信息
        - `traj_Holder.traj_COMP<traj_planner, plan_time, traj_distance, action_COMP>`
        - `traj_COMP<traj_planner, plan_time, traj_distance, action_COMP>`

#### Feedback 输出：`executenMotion.feedback(type_A, type_B)`

> 输出 1:
- `executeMotion.feedback.type_A(header[A], action_INFO[A], action_COMP[A], execute_status[A])`
- `executeMotion.feedback.type_B(nan, nan, nan, nan)`
> 输出 2: 
- `executeMotion.feedback.type_A(header[A], action_INFO[A], action_COMP[A], execute_status[A])`
- `executeMotion.feedback.type_B(header[B], action_INFO[B], action_COMP[B], execute_status[B])`

1. **定义**：Executor → Task
    - 向 **高层任务决策节点 Task** 发送当前 Goal 执行状态
2. **场景信息**：`action_INFO<scene_id, stage_id, op_id>`
3. **操作信息**: `action_COMP<type, stage, arm>`
4. **执行信息**：`execute_status[i](success, execute_arm, arm_States, err_code, err_msg, retryable)`
5. **接口具体定义**：
    - `header`: 标准 ROS Header，含时间戳 Stamp 与坐标系 frame_id
    - `action_INFO<scene_id, stage_id, op_id>`: 
    - `action_COMP<type, stage, arm>`: grasp/place, init/evaluate/execute, LEFT/RIGHT/DUAL
    - `execute_status[i](success, execute_arm, arm_States, err_code, err_msg, retryable)`
        - `arm_States<arm_model, arm_status>`
        - `success`: true 执行成功, false 执行失败
        - `execute_arm`: 执行的手臂, left/right/dual
        - `err_code`: 错误码（如 INVALID_GOAL, PATH_TOLERANCE_VIOLATED, GOAL_TOLERANCE_VIOLATED, HARDWARE_TIMEOUT, CANCELLED, PREEMPTED, PLAN_NOT_FOUND, SAFETY_ABORT）
        - `err_msg`: 错误信息（可包含超限关节、最大误差、超时来源等）
        - `retryable`: 是否可重试

#### Result 输出：`executenMotion.result(type_A, type_B)`

> 输出 1:
- `executeMotion.result.type_A(header[A], action_INFO[A], action_COMP[A], execute_status[A])`
- `executeMotion.result.type_B(nan, nan, nan, nan)`
> 输出 2: 
- `executeMotion.result.type_A(header[A], action_INFO[A], action_COMP[A], execute_status[A])`
- `executeMotion.result.type_B(header[B], action_INFO[B], action_COMP[B], execute_status[B])`

1. **定义**：Executor → Task
    - 向 **高层任务决策层 Task** 反馈当前物体轨迹执行任务全部信息
2. **场景信息**：`action_INFO<scene_id, stage_id, op_id>`
3. **操作信息**: `action_COMP<type, stage, arm>`
4. **执行信息**：`execute_status[i](success, execute_arm, arm_States, err_code, err_msg, retryable)`
5. **接口具体定义**：
    - `header`: 标准 ROS Header，含时间戳 Stamp 与坐标系 frame_id
    - `action_INFO<scene_id, stage_id, op_id>`
    - `action_COMP<type, stage, arm>`
    - `traj_Holder.traj_data`：轨迹数据
    - `execute_status[i](success, execute_arm, arm_States, err_code, err_msg, retryable)`
        - `arm_States<arm_model, arm_status>`
        - `success`: true 执行成功, false 执行失败
        - `execute_arm()`: 执行的手臂, left/right/dual
        - `err_code`: 错误码（如 INVALID_GOAL, PATH_TOLERANCE_VIOLATED, GOAL_TOLERANCE_VIOLATED, HARDWARE_TIMEOUT, CANCELLED, PREEMPTED, PLAN_NOT_FOUND, SAFETY_ABORT）
        - `err_msg`: 错误信息（可包含超限关节、最大误差、超时来源等）
        - `retryable`: 是否可重试

### **3.`\left_arm_client_`** （Executor - Controlros）

- GOAL: `left_arm_client_.goal(header, action_INFO, action_COMP, traj_Holder.traj_data)` 
- Feedback：`left_arm_client_.feedback(header, action_INFO, action_COMP, arm_States)`
- Result: `left_arm_client_.result(header, action_INFO, action_COMP, execute_status)`

### **4.`\right_arm_client_`**（Executor - Controlros）

- GOAL: `right_arm_client_.goal(header, action_INFO, action_COMP, traj_Holder.traj_data)` 
- Feedback：`right_arm_client_.feedback(header, action_INFO, action_COMP, arm_States)`
- Result: `right_arm_client_.result(header, action_INFO, action_COMP, execute_status)`

### **5.`\dual_arm_client_`**（Executor - Controlros）

- GOAL: `dual_arm_client_.goal (header, action_INFO, action_COMP, traj_Holder.traj_data)` 
- Feedback：`dual_arm_client_.feedback(header, action_INFO, action_COMP, arm_States)`
- Result: `dual_arm_client_.result(header, action_INFO, action_COMP, execute_status)`


## Action Service 接口逻辑

### **1. `\PlanMotionAction`**
1. 输入 Goal `planMotion.goal`
2. 获取 Goal 的 `action_COMP.stage`，判断：
    - `action_COMP.stage == init`
        - 调用 `graspModule.init()` && `placeModule.init()`
    - `action_COMP.stage == evaluate`
        - 调用 `graspModule.evaluate()` && `placeModule.evaluate()`
3. 执行过程中，反馈 `planMotion.feedback` 给 **高层任务决策层 Task**
4. 输出 Result `planMotion.result` 给 **高层任务决策层 Task**

### **2. `\ExecutionMotionAction`**
1. 输入 Goal `executeMotion.goal`
    - `action_COMP.arm == LEFT/RIGHT`：用一条手臂执行一条轨迹
    - `action_COMP.arm == DUAL`：用两条手臂分别执行两条轨迹
2. 调用 `traj_Holder[i](traj_INFO, traj_COMP, action_COMP, traj_data)` ，提取、融合、发布轨迹
    - `action_COMP.arm == LEFT/RIGHT`：
        - 根据 `traj_Holder.traj_INFO[i]`将当前物体的 grasp 和 place 的轨迹提取出来
        - 按时序合并，储存到`traj_Holder_execute[i](traj_INFO, traj_COMP, action_COMP, traj_data)`
            - `traj_Holder_execute[i]` 与 `stage_id` 绑定
            - Stage 未切换前不清空；切换 Stage 时随 `traj_Holder` 一起导出并清理
        - 调用 `\left_arm_client_` or `\right_arm_client_`，执行单条轨迹
        - 反馈 `left_arm_client_.feedback` or `right_arm_client_.feedback`
        - 获得 Result: `left_arm_client_.result` or `right_arm_client_.result`
    - `action_COMP.arm == DUAL`：
        - 根据 `traj_Holder.traj_INFO[i]`将当前物体的 grasp 和 place 的轨迹提取出来
        - 按时序合并，储存到`traj_Holder_execute[i](traj_INFO, traj_COMP, action_COMP, traj_data)`
            - `traj_Holder_execute[i]` 与 `stage_id` 绑定
            - Stage 未切换前不清空；切换 Stage 时随 `traj_Holder` 一起导出并清理
        - 调用 `\dual_arm_client_` or `\right_arm_client_`，执行两条轨迹
        - 反馈 `dual_arm_client_.feedback`
        - 获得 Result: `dual_arm_client_.result`
    - 执行过程中，得到 **低层轨迹执行层 Controlros** 反馈 Feedback话，反馈 `executeMotion.feedback` 给 **高层任务决策层 Task**
    - Task 的“是否允许发送下一条执行请求”以 `execute_status.arm_status (Busy/Ready)` 为准
        - 若 `execute_status.arm_status == Busy`：
            - Executor 持续在 feedback 里上报 `execute_status.arm_status=Busy`
            - 此时，Task 不应持续发送新的 `\ExecutionMotionAction` goal，不重发同一条 goal，也不发送新 goal；它只等待该 goal 的 result（期间根据 feedback 做 UI/超时监控）
            - Task 应等待 Busy→Ready（通过 action feedback/result 获得信息）后，再决定是否重试
        - 当 `execute_status.arm_status == Ready` , 推进执行，并最终在 result 里给出成功/失败
            - 若 `success=false` 且 `retryable=true`：
                - Task 允许对“同一 `execute_target`”发起重试
                - 重试产生新的 `op_id`，但复用同一 `planINFO` 索引
                - 只重试2次
            - 若 `success=false` 且 `retryable=false`：
                - Task 将该点放入 `workZone.doubleCheck()`，并继续处理其它点（避免被单点卡死）
                - 若需要更细粒度诊断，可订阅/查询 Controlros 的 `gp_sub_state`（例如 `robot_state/gp_sub_state`）
3. 输出 Result `executeMotion.result` 给 **高层任务决策层 Task**

## Service 接口
- gp_sub_state_subscriber：通过 robot_state/gp_sub_state 向 **低层轨迹执行层 Controlros** 获取当前手臂状态

## Controlros需要的逻辑：
1. executor 必须能观测 controlros 当前 robot_state/gp_sub_state，controlros 增加一个只读 topic/service 输出状态快照
2. 执行端处于 GP_TRANSITION 拒收轨迹，需等待controlros完成transition并回到GP_HOLD后才执行轨迹
3. 设置执行重试最大次数上限，超限后返回 REJECTED_TRANSITION给 task，task 收到后需要等待当前controlros执行完毕后，继续执行下一条轨迹（这里要注意的是，输出的轨迹任务必须是先grasp然后place之后，才能重新进行grasp和place，否则无效）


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
            - `action_COMP.type == place`：`q_current` 必须取 **关联 grasp 轨迹的终点** `q_grasp_end`
                - `q_grasp_end` 由 `plan_target.related_planINFO` 在 `traj_Holder` 中查找得到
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


### A.2 面向规划 `joint_planningFunction()`

- `plan_Joint`：执行jointspace规划
    - 调用moveit的核心函数`planning_interface::MotionPlanResponse`输出信息
- `plan_Cart`: 执行笛卡尔规划
    - 调用moveit的核心函数`planning_interface::MotionPlanResponse`输出信息
- `traj_INFO_Evaluator()`: 用于计算轨迹信息：
    - 轨迹长度：`traj_distance`
        - 将结果写入 `traj_Holder.traj_COMP.traj_distance`

## B. 语义定义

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
3. 根据代价函数，对物体的 `plan_target` 列表进行排序
    - 求解失败的标记 `success=false`
4. 输出：`object_iKSorted` (包含排序后的 IK 解与索引)

### B.2 轨迹规划: `semantic_pathPlanning(action_COMP.stage, action_COMP.type, q_start, q_offset, q_target)`

#### 工作逻辑
1. 输入：
    - `action_COMP.stage` 规划参数：
        - `action_COMP.stage(init)` == `string plan_quick` (默认 RRTConnect)
        - `action_COMP.stage(evaluate)` == `string plan_final` (默认 RRTStar)
    - `action_COMP.type, q_start, q_offset, q_target` 规划阶段数据
2. 根据 stage `action_COMP.stage` 来分别调用 `semantic_pathPlanning.stagePre()` 或 `semantic_pathPlanning.stageOngoing()`
3. 结果储存在 `traj_Holder(traj_INFO, traj_COMP, action_COMP, traj_data)`
4. 输出：轨迹信息 `plan_Msg[i]` && `planINFO[i]`

### B.2.1 轨迹规划：`semantic_pathPlanning.stagePre(q_start, q_offset，action_COMP.type)`

#### 工作逻辑
1. 输入：`q_start, q_offset，action_COMP.type`
    - `q_start`：Joints 位置
    - `q_offset`：物体 Pre-Pose 的 Joints，从 `object_iKSorted` 取得
    - `action_COMP.type`: 
        - `action_COMP.type == grasp`, `q_start` 是当前 Joints 位置
        - `action_COMP.type == place`, `q_start` 关联 grasp 轨迹的终点 `related_grasp_end`
    - 检查：若 `object_iKSorted` 标记 IK 失败，直接跳过
2. 调用 `plan_Joint` (MoveIt Joint Space) 计算轨迹 `q_start` -> `q_offset`
    - 规划成功的，储存轨迹在 `traj_Holder`
    - 规划不成功的，在 `plan_Msg.success` 标注 false
3. 输出：轨迹信息 `plan_Msg[i]` && `planINFO[i]`

### B.2.2 轨迹规划：`semantic_pathPlanning.stageOngoing(q_start, q_offset，action_COMP.type)`

#### 工作逻辑
1. 输入：`q_start, q_offset，action_COMP.type`
    - `q_offset`：物体 Pre-Pose 的 Joints
    - `q_target`：物体 Target Pose 的 Joints
    - `action_COMP.type`: 
        - `action_COMP.type == grasp`, `q_offset` 物体 Pre-Pose 的 Joints
        - `action_COMP.type == place`, `q_offset` 关联 grasp 轨迹的终点 `related_grasp_end`
2. 调用 `plan_Cart` (MoveIt Cartesian Space) 计算轨迹：
    - **Approach 阶段**：从 `q_offset` 直线插补到 `q_target`
    - **Action 阶段** (Grasp/Place)：
        - 这里的“执行”指模拟状态变更，非物理执行
        - `scene_token`: 用于区分 attach/detach (Executor 内部状态)
            - Grasp: 更新 `scene_token` (0 -> 1)，模拟物体附着
            - Place: 更新 `scene_token` (1 -> 0)，模拟物体分离
    - **Retreat 阶段**：从 `q_target` 直线插补回 `q_offset`
    - 任意阶段失败则 `plan_Msg.success = false`
3. 整合成功规划的轨迹 (Approach + Retreat)，储存在：`traj_Holder`
4. 输出：轨迹信息 `plan_Msg[i]` && `planINFO[i]` (`scene_token` 内部更新)

### B.3 轨迹执行: `semantic_trajExecution()`

#### 工作逻辑
1. 输入：`executeMotion.goal` 包含的 `planINFO` (用于索引 `traj_Holder`)
2. 执行准备：提取对应的轨迹 `traj_data`
3. 执行派发：
    - 通过 `\left_arm_client_`, `\right_arm_client_`, `\dual_arm_client_` 发送 Action Goal 给 **低层轨迹执行层 Controlros**
        - 监控 Action Feedback
        - 检查 `arm_States<arm_model, arm_status>` 是否允许执行 (GP_HOLD)
4. 监控与反馈：
    - 转换 Action Feedback 为 `executeMotion.feedback` (包含 `execute_status`) 发送给 Task
    - 监听执行结果 `executeMotion.result` (包含 `execute_status`)
5. 输出：执行结果 `execute_status[i](success, execute_arm, arm_States, err_code, err_msg, retryable)`


## C. 模块定义

### C.1 抓取模块：`graspModule(init, evaluate)`

### C.1.1  `graspModule.init()`

#### 工作逻辑
1. 输入：`planMotion.goal`，包含 `plan_target` 列表
2. 评估 IK：
    - 调用 `semantic_ikOptimalJoints(plan_target)` 对所有目标进行 IK 求解与排序
    - 将结果写入 `ikJoints_Holder`
    - 更新 `object_iKSorted`
3. 快速规划 (Plan Quick)：
    - 对每个求解成功的物体调用 `semantic_pathPlanning(action_COMP.stage, action_COMP.type, q_start, q_offset, q_target)`
        - `action_COMP.stage == init`
        - `action_COMP.type == grasp`
    - 结果写入 `traj_Holder`
    - 更新 `plan_Msg` 和 `planINFO`
4. 输出：`planMotion.result` (包含 `planINFO` 索引)

### C.1.2 `graspModule.evaluate()`

#### 工作逻辑
1. 输入：`planMotion.goal`
2. IK 检查与重用：
    - 检查 `object_iKSorted` 是否已有有效解
    - 若无，调用 `semantic_ikOptimalJoints` 重新计算
    - 将结果写入 `ikJoints_Holder`
    - 更新 `object_iKSorted`
3. 精细规划 (Plan Final)：
    - 检查 `traj_Holder` 中是否有 `evaluate` 阶段的现有轨迹
    - 若无或需优化：
        - 调用 `semantic_pathPlanning(action_COMP.stage, action_COMP.type, q_start, q_offset, q_target)`
            - `action_COMP.stage == evaluate`
            - `action_COMP.type == grasp`
    - 结果写入 `traj_Holder`
    - 更新 `plan_Msg` 和 `planINFO`
4. 输出：`planMotion.result`


### C.2 放置模块：`placeModule(init, evaluate)`

### C.2.1 `placeModule.init()`

#### 工作逻辑
1. 输入：`planMotion.goal`，包含 `plan_target` 和 `related_planINFO`
2. 评估 IK：
    - 调用 `semantic_ikOptimalJoints(plan_target)` 对所有目标进行 IK 求解与排序
    - 将结果写入 `ikJoints_Holder`
    - 更新 `object_iKSorted`
3. 快速规划 (Plan Quick)：
    - 对每个求解成功的物体调用 `semantic_pathPlanning(action_COMP.stage, action_COMP.type, q_start, q_offset, q_target)`
        - `action_COMP.stage == init`
        - `action_COMP.type == place`
        - 根据 `related_planINFO` 索引 `traj_Holder`，获取关联 Grasp 轨迹的终点 `q_grasp_end` 作为 `q_start`
    - 结果写入 `traj_Holder`
    - 更新 `plan_Msg` 和 `planINFO`
    - 结果写入 `traj_Holder`
4. 输出：`planMotion.result` (包含 `planINFO` 索引)

### C.2.2 `placeModule.evaluate()`

#### 工作逻辑
1. 输入：`planMotion.goal`
2. IK 检查与重用：
    - 检查 `object_iKSorted` 是否已有有效解
    - 若无，调用 `semantic_ikOptimalJoints` 重新计算
    - 将结果写入 `ikJoints_Holder`
    - 更新 `object_iKSorted`
3. 精细规划 (Plan Final)：
    - 检查 `traj_Holder` 中是否有 `evaluate` 阶段的现有轨迹
    - 若无或需优化：
        - 调用 `semantic_pathPlanning(action_COMP.stage, action_COMP.type, q_start, q_offset, q_target)`
            - `action_COMP.stage == evaluate`
            - `action_COMP.type == place`
            - 根据 `related_planINFO` 索引 `traj_Holder`，获取关联 Grasp 轨迹的终点 `q_grasp_end` 作为 `q_start`
    - 结果写入 `traj_Holder`
    - 更新 `plan_Msg` 和 `planINFO`
4. 输出：`planMotion.result`

