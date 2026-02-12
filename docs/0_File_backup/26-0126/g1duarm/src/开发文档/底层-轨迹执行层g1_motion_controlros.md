# 底层-轨迹执行层 Controlros 框架

**Version**: V1.2
**Type**: c++, `g1_motion_controlros.cpp`

# 0. 数据和结构体定义

> 说明：本章节用于定义 **Controlros 侧会读写/会对外反馈** 的数据体（字段语义 + 在 C++/ROS 消息层的常见类型形态）。

### **0.1 基础字段类型（建议）**

- `header`: `std_msgs::msg::Header`
- `err_code`: `int32`
- `err_msg`: `std::string`

### **0.2 `action_COMP<type, stage, arm>`（枚举/字符串均可）**

- `type`: `GRASP` / `PLACE`
- `stage`: `INIT` / `EVALUATE` / `EXECUTE`
- `arm`: `LEFT` / `RIGHT` / `DUAL`

### **0.3 `action_INFO<scene_id, stage_id, op_id>`**

- `stage_id`: 由 Task 维护的 Stage 编号（Controlros 可忽略，仅用于链路追踪与日志归档）
- `op_id`: 由 Executor 为本次执行生成的请求编号（Controlros 用于日志追踪，可映射到 GoalID/uuid）
- `scene_id`: 上层传递的场景版本号（用于回放关联，不参与控制）

### **0.4 `execute_status(success, execute_arm, arm_status, gp_sub_state, err_code, err_msg, retryable)`**

- `arm_status`: Busy/Ready（Task 调度仅依赖该字段）
- `gp_sub_state`: GP_HOLD/GP_TRANSITION/GP_PLANEXE
- `retryable`: 是否可重试

### **0.5 `arm_States` 手臂信息
- `arm_model`
    - 调用 `gp_sub_state_`，检查当前左右臂的状态
    - 取值：GP_HOLD / GP_TRANSITION / GP_PLANEXE
- `arm_status<left, right>`
    - 调用 `left_trajectory_executing_` / `right_trajectory_executing_` / `dual_arm_trajectory_executing_` 
    - 当：
        - `left == Busy` 当且仅当 `left_trajectory_executing_ == true` 或 `dual_arm_trajectory_executing_ == true`
        - `right == Busy` 当且仅当 `right_trajectory_executing_ == true` 或 `dual_arm_trajectory_executing_ == true`
        - 其余为 Ready
    - 备注：C++ 中 `GP_PLANEXE` 可能在“轨迹刚完成但等待下一条 goal”的阶段保持一段时间（存在超时回 Ready Pose 的逻辑），因此 Ready/Busy 不应仅用 `gp_sub_state==GP_HOLD` 单条件推导。

# 1. 接口定义

### Action Clients 接口定义

### **1.`\left_arm_client_` **

#### Goal 输入：`left_arm_client_.goal(header, action_INFO, action_COMP, traj_Holder.traj_data)` 
1. **定义**: Executor → Controlros
    - dual_arm_client_ → /dual_arm_controller/follow_joint_trajectory
    - 输出给 **低层轨迹执行层 Controlros** 执行的信息
2. **场景信息**：`action_INFO`
3. **操作信息**: `action_COMP`
4. **轨迹信息**：`traj_Holder.traj_data`
5. **接口具体定义**：
    - `header`: 标准 ROS Header，含时间戳 Stamp 与坐标系 frame_id
    - `action_INFO<scene_id, stage_id, op_id>`: 
        - `stage_id`: Task 维护的 Stage 编号
        - `op_id`: 为本次执行请求生成的请求编号
        - `scene_id`: 场景版本号，上层传递下来
    - `action_COMP<type, stage, arm>`: grasp/place, execute, DUAL
    - `traj_Holder.traj_data`: 
        - `joint_names`: 关节名称列表
        - `points`: 包含 `positions`, `velocities`, `accelerations`, `time_from_start` 的轨迹点序列

#### Feedback 输出：`left_arm_client_.feedback(header, action_INFO, action_COMP, arm_States)`
1. **定义**：Controlros → Executor
    - 向 **低层轨迹规划层 Executor** 发送当前 Goal 执行状态
2. **手臂信息**：`arm_States`
2. **接口具体定义**：
    - `header`: 标准 ROS Header，含时间戳 Stamp 与坐标系 frame_id
    - `action_INFO<scene_id, stage_id, op_id>`
    - `action_COMP<type, stage, arm>`
    - `arm_States<arm_model, arm_status>`
        - `arm_model`: GP_HOLD/GP_TRANSITION/GP_EXECUTE
        - `arm_status<left, right>`
            - `arm_status.left = Ready` 当且仅当 `gp_sub_state == GP_HOLD`
            - `arm_status.right = Ready` 当且仅当 `gp_sub_state == GP_HOLD`
            - 其余状态均为 `arm_status.left = Busy` && `arm_status.right = Busy`

#### Result 输出：`left_arm_client_.result(header, action_INFO, action_COMP, execute_status)`
1. **定义**：Controlros → Executor
    - 向 **低层轨迹规划层 Executor** 反馈当前物体轨迹执行任务全部信息
2. **反馈信息**: `execute_status`
3. **接口具体定义**：
    - `header`: 标准 ROS Header，含时间戳 Stamp 与坐标系 frame_id
    - `action_INFO<scene_id, stage_id, op_id>`
    - `action_COMP<type, stage, arm>`
    - `traj_Holder.traj_data`：轨迹数据
    - `execute_status(success, execute_arm, arm_States, err_code, err_msg, retryable)`
        - `arm_States<arm_model, arm_status>`
        - `success`: true 执行成功, false 执行失败
        - `execute_arm()`: 执行的手臂, left/right/dual
        - `err_code`: 错误码（如 INVALID_GOAL, PATH_TOLERANCE_VIOLATED, GOAL_TOLERANCE_VIOLATED, HARDWARE_TIMEOUT, CANCELLED, PREEMPTED, PLAN_NOT_FOUND, SAFETY_ABORT）
        - `err_msg`: 错误信息（可包含超限关节、最大误差、超时来源等）
        - `retryable`: 是否可重试


### **2.`\right_arm_client_` **

#### Goal 输入：`right_arm_client_.goal(header, action_INFO, action_COMP, traj_Holder.traj_data)` 
1. **定义**: Executor → Controlros
    - dual_arm_client_ → /dual_arm_controller/follow_joint_trajectory
    - 输出给 **低层轨迹执行层 Controlros** 执行的信息
2. **场景信息**：`action_INFO`
3. **操作信息**: `action_COMP`
4. **轨迹信息**：`traj_Holder.traj_data`
5. **接口具体定义**：
    - `header`: 标准 ROS Header，含时间戳 Stamp 与坐标系 frame_id
    - `action_INFO<scene_id, stage_id, op_id>`: 
        - `stage_id`: Task 维护的 Stage 编号
        - `op_id`: 为本次执行请求生成的请求编号
        - `scene_id`: 场景版本号，上层传递下来
    - `action_COMP<type, stage, arm>`: grasp/place, execute, DUAL
    - `traj_Holder.traj_data`: 
        - `joint_names`: 关节名称列表
        - `points`: 包含 `positions`, `velocities`, `accelerations`, `time_from_start` 的轨迹点序列

#### Feedback 输出：`right_arm_client_.feedback(header, action_INFO, action_COMP, arm_States)`
1. **定义**：Controlros → Executor
    - 向 **低层轨迹规划层 Executor** 发送当前 Goal 执行状态
2. **手臂信息**：`arm_States`
2. **接口具体定义**：
    - `header`: 标准 ROS Header，含时间戳 Stamp 与坐标系 frame_id
    - `action_INFO<scene_id, stage_id, op_id>`
    - `action_COMP<type, stage, arm>`
    - `arm_States<arm_model, arm_status>`
        - `arm_model`: GP_HOLD/GP_TRANSITION/GP_EXECUTE
        - `arm_status<left, right>`
            - `arm_status.left = Ready` 当且仅当 `gp_sub_state == GP_HOLD`
            - `arm_status.right = Ready` 当且仅当 `gp_sub_state == GP_HOLD`
            - 其余状态均为 `arm_status.left = Busy` && `arm_status.right = Busy`

#### Result 输出：`right_arm_client_.result(header, action_INFO, action_COMP, execute_status)`
1. **定义**：Controlros → Executor
    - 向 **低层轨迹规划层 Executor** 反馈当前物体轨迹执行任务全部信息
2. **反馈信息**: `execute_status`
3. **接口具体定义**：
    - `header`: 标准 ROS Header，含时间戳 Stamp 与坐标系 frame_id
    - `action_INFO<scene_id, stage_id, op_id>`
    - `action_COMP<type, stage, arm>`
    - `traj_Holder.traj_data`：轨迹数据
    - `execute_status(success, execute_arm, arm_States, err_code, err_msg, retryable)`
        - `arm_States<arm_model, arm_status>`
        - `success`: true 执行成功, false 执行失败
        - `execute_arm()`: 执行的手臂, left/right/dual
        - `err_code`: 错误码（如 INVALID_GOAL, PATH_TOLERANCE_VIOLATED, GOAL_TOLERANCE_VIOLATED, HARDWARE_TIMEOUT, CANCELLED, PREEMPTED, PLAN_NOT_FOUND, SAFETY_ABORT）
        - `err_msg`: 错误信息（可包含超限关节、最大误差、超时来源等）
        - `retryable`: 是否可重试


### **3.`\dual_arm_client_` **

#### Goal 输入：`dual_arm_client_.goal (header, action_INFO, action_COMP, traj_Holder.traj_data)` 
1. **定义**: Executor → Controlros
    - dual_arm_client_ → /dual_arm_controller/follow_joint_trajectory
    - 输出给 **低层轨迹执行层 Controlros** 执行的信息
2. **场景信息**：`action_INFO`
3. **操作信息**: `action_COMP`
4. **轨迹信息**：`traj_Holder.traj_data`
5. **接口具体定义**：
    - `header`: 标准 ROS Header，含时间戳 Stamp 与坐标系 frame_id
    - `action_INFO<scene_id, stage_id, op_id>`: 
        - `stage_id`: Task 维护的 Stage 编号
        - `op_id`: 为本次执行请求生成的请求编号
        - `scene_id`: 场景版本号，上层传递下来
    - `action_COMP<type, stage, arm>`: grasp/place, execute, DUAL
    - `traj_Holder.traj_data`: 
        - `joint_names`: 关节名称列表
        - `points`: 包含 `positions`, `velocities`, `accelerations`, `time_from_start` 的轨迹点序列

#### Feedback 输出：`dual_arm_client_.feedback(header, action_INFO, action_COMP, arm_States)`
1. **定义**：Controlros → Executor
    - 向 **低层轨迹规划层 Executor** 发送当前 Goal 执行状态
2. **手臂信息**：`arm_States`
2. **接口具体定义**：
    - `header`: 标准 ROS Header，含时间戳 Stamp 与坐标系 frame_id
    - `action_INFO<scene_id, stage_id, op_id>`
    - `action_COMP<type, stage, arm>`
    - `arm_States<arm_model, arm_status>`
        - `arm_model`: GP_HOLD/GP_TRANSITION/GP_EXECUTE
        - `arm_status<left, right>`
            - `arm_status.left = Ready` 当且仅当 `gp_sub_state == GP_HOLD`
            - `arm_status.right = Ready` 当且仅当 `gp_sub_state == GP_HOLD`
            - 其余状态均为 `arm_status.left = Busy` && `arm_status.right = Busy`

#### Result 输出：`dual_arm_client_.result(header, action_INFO, action_COMP, execute_status)`
1. **定义**：Controlros → Executor
    - 向 **低层轨迹规划层 Executor** 反馈当前物体轨迹执行任务全部信息
2. **反馈信息**: `execute_status`
3. **接口具体定义**：
    - `header`: 标准 ROS Header，含时间戳 Stamp 与坐标系 frame_id
    - `action_INFO<scene_id, stage_id, op_id>`
    - `action_COMP<type, stage, arm>`
    - `traj_Holder.traj_data`：轨迹数据
    - `execute_status(success, execute_arm, arm_States, err_code, err_msg, retryable)`
        - `arm_States<arm_model, arm_status>`
        - `success`: true 执行成功, false 执行失败
        - `execute_arm()`: 执行的手臂, left/right/dual
        - `err_code`: 错误码（如 INVALID_GOAL, PATH_TOLERANCE_VIOLATED, GOAL_TOLERANCE_VIOLATED, HARDWARE_TIMEOUT, CANCELLED, PREEMPTED, PLAN_NOT_FOUND, SAFETY_ABORT）
        - `err_msg`: 错误信息（可包含超限关节、最大误差、超时来源等）
        - `retryable`: 是否可重试

## Action Clients 接口逻辑

### **1~2. `left_arm_client_/right_arm_client_`**


### **3. `/dual_arm_client_`**



### Service 接口定义

#### **1. `\Back2GP_State`**
- **功能**: 将机器人状态重置为 `GRASP_PLACE_STATE` 并回到 `GP_HOLD` 待机位
- **输入**: Trigger Request
- **输出**: Success/Failure, Message

#### **2. `\Back2Home_State`**
- **功能**: 将机器人状态重置为 `HOME_STATE` 并执行归位动作
- **输入**: Trigger Request
- **输出**: Success/Failure, Message

### Topic 接口定义

#### **1. `\lowcmd` (Publisher)**
- **Define**: `unitree_hg::msg::LowCmd`
- **Source**: `BuildHcUpperCommand()` 或 `BuildLcFullBodyCommand()`
- **Rate**: 2ms (LC) / 20ms (HC)

#### **2. `\lowstate` (Subscriber)**
- **Define**: `unitree_hg::msg::LowState`
- **Rate**: high frequency
- **Usage**: 获取 `q_meas`, `dq_meas` 用于闭环控制

#### **3. `\joint_states` (Publisher)**
- **Define**: `sensor_msgs::msg::JointState`
- **Usage**: 向 ROS 生态系统（如 MoveIt, Rviz）广播当前关节状态

#### **4. `\Arm_States_Pub` (Publisher)**
- **Define**: `arm_States<arm_model, arm_status>`
    - `arm_model`: GP_HOLD/GP_TRANSITION/GP_PLANEXE
    - `arm_status<left, right>`
        - `arm_status.left = Ready` 当且仅当 `gp_sub_state == GP_HOLD`
        - `arm_status.right = Ready` 当且仅当 `gp_sub_state == GP_HOLD`
        - 其余状态均为 `arm_status.left = Busy` && `arm_status.right = Busy`
- **Usage**: 向 ROS 生态系统（如 MoveIt, Rviz）广播当前关节状态

#### **5. `/locked_joint_states` (Publisher)**
- **Define**: `sensor_msgs::msg::JointState`
- **Rate**: 20Hz
- **Usage**: 发布 `locked_positions_`（LP，控制参考/保持位），供 Executor 侧监控与诊断（C++ 内注释：供 Executor 监控）


# 2. 模块、语义、函数的定义

## A. 状态机定义

### **A.1 主状态机: `robot_state_`**

- **`HOME_STATE`**: 机器人处于非工作姿态，执行特定的 Home 轨迹或保持锁定。
- **`GRASP_PLACE_STATE`**: 机器人进入抓取放置工作模式，响应该模式下的 Action 请求。

### **A.2 抓放子状态机: `gp_sub_state_`** (Ref: g1_motion_controlros.pdf)

仅当 `robot_state_ == GRASP_PLACE_STATE` 时有效：

- **`GP_HOLD` (待机)**: 
    - 保持在 `q_ref` 位置，等待新指令。
    - 允许接收新的 Trajectory Goal。
- **`GP_TRANSITION` (过渡)**: 
    - 正在从当前姿态平滑过渡到新轨迹的起点 (`q_trajStart`)。
    - 此状态下对外表现为 **Busy**（不进入 Ready）。
- **`GP_EXECUTE` (执行)**: 
- **`GP_PLANEXE` (执行/等待)**: 
    - 正在执行由 **Executor** 下发的 `traj_data`，或已执行完毕但处于等待下一条 Goal 的阶段。
    - 备注：实现里“轨迹全部完成”后不会立刻切回 `GP_HOLD`；若长期空闲（默认 300s），会通过 `GP_TRANSITION` 回到 Ready Pose，再进入 `GP_HOLD`。

## B. 模块与函数定义

### **B.1 初始化与周期: `TrajectoryControl()`**

#### 工作逻辑
1. **频率**: 固定 2ms 周期运行 (Timer Callback)
2. **状态检查**: 根据 `robot_state_` 进入不同分支
    - `HOME_STATE` -> `ExecuteHomeState()`
    - `GRASP_PLACE_STATE` -> `ExecuteGraspPlaceState()`
3. **指令构建**:
    - 计算 `q_target`, `dq_target`, `kp`, `kd`, `tau_ff`
    - 调用 `BuildHcUpperCommand` 或 `BuildLcFullBodyCommand` 生成 `LowCmd`
4. **发布**: 调用 `LowCommandPublisher` 发送指令

### **B.2 轨迹插值模块: `InterpolateTrajectory()`**

#### 工作逻辑
1. **输入**: `trajectory_msgs::msg::JointTrajectory` (来自 Action Goal), `current_time`
2. **Search**: 在轨迹点序列中寻找 `current_time` 所处的区间 $[t_i, t_{i+1}]$
3. **Spline**: 使用三次样条 (Cubic Spline) 或线性插值计算当前的 `positions` (作为 `q_ref`), `velocities` (作为 `dq_ref`)
4. **输出**: 更新后的 `q_ref` 数组

### **B.3 速度裁剪模块: `ClipArmVelocity()`**

#### 工作逻辑
1. **输入**: `q_target` (计算出的目标位置), `q_current` (当前实际位置)
2. **Check**: 计算 `delta_q = q_target - q_current`
3. **Clip**: 
    - 如果 `abs(delta_q / dt) > velocity_limit`
    - 则限制 `q_target`，使其速度不超过 `ARM_VELOCITY_LIMIT` (20.0 rad/s)
4. **输出**: 安全的 `q_target`

### **B.4 HC模式权重控制: `UpdateHcWeight()`**

#### 工作逻辑
1. **Background**: 在 Hybrid Control (HC) 模式下，需要平滑接入控制权
2. **Logic**:
    - 如果 `hc_weight_enable_` 为 true，逐步增加权重通道（Index 29）的值至 1.0
    - 如果为 false，逐步减少至 0.0
3. **Usage**: 确保模式切换时不发生跳变

### **B.5 Debug与监控: `CheckHighLevelRunning()`**

#### 工作逻辑
1. **Input**: 各个 Action Server 的状态
2. **Logic**: 检查是否有任意一个 Action (Left/Right/Dual) 处于 `RUNNING` 状态
3. **Output**: bool, 用于判断系统是否忙碌

## C. 协同逻辑 (对于 Stage 3)

### **C.1 状态同步**
- **Executor** 通过 `gp_sub_state_subscriber` 实时监控 `gp_sub_state`。
- **Controlros** 保证在 `GP_TRANSITION` 期间对外表现为 **BUSY**（并拒收轨迹 Goal）；在 `GP_PLANEXE`期间按“是否 executing 标志”表现 Busy/Ready
- 当 `gp_sub_state` 变更为 `GP_HOLD` 时，标志着上一段轨迹（或过渡）完成，系统 **READY**。

### **C.2 双臂执行支持**
- 在 `HandleDualArmGoal` 中，解析包含左右臂关节的联合轨迹。
- 同步插值左右臂关节，确保时间轴对齐。
- 若任一臂触发错误（如跟踪误差过大），双臂同时停止（Abortion）。