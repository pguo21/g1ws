# 底层-轨迹执行层 Controlros 框架

**Version**: V1.4
**Type**: c++, `g1_motion_controlros.cpp`

> **V1.4 更新说明** (2026-01-31):
> - 与 Executor V2.3 分段执行模式对齐
> - `DualArmAction` Goal 更新为分离左右臂轨迹 (`traj_data_left` + `traj_data_right`)
> - 将 `FollowJointTrajectory` 功能完全迁移到 `LeftArm/RightArm/DualArm` Actions
> - 增加轨迹数据转换函数 `TrajDataToJointTrajectory()`

# 0. 数据和结构体定义

> 说明：本章节用于定义 **Controlros 侧会读写/会对外反馈** 的数据体（字段语义 + 在 C++/ROS 消息层的常见类型形态）。

### **0.1 基础字段类型（建议）**

- `header`: `std_msgs::msg::Header`
- `err_code`: `int32`
- `err_msg`: `std::string`

### **0.2 `action_COMP<type, stage, arm>`（枚举/字符串均可）**

- `type`: `GRASP` / `PLACE` / `BOTH`
    - 关于目前是执行的抓取/放置/抓取然后放置的任务
- `stage`: `INIT` / `EVALUATE` / `EXECUTE`
    - 关于目前是在规划阶段（INIT / EVALUATE）还是执行阶段 （EXECUTE）
- `arm`: `LEFT` / `RIGHT` / `DUAL`
    - 关于目前是只用一条手臂（LEFT/RIGHT）还是同时用两条手臂（DUAL）

- `stage_id`: 由 Task 维护的 Stage 编号（Controlros 可忽略，仅用于链路追踪与日志归档）
- `op_id`: 由 Executor 为本次执行生成的请求编号（Controlros 用于日志追踪，可映射到 GoalID/uuid）
- `scene_id`: 上层传递的场景版本号（用于回放关联，不参与控制）

### **0.3 `action_INFO<scene_id, stage_id, op_id>`**

- `stage_id`: 当前 Stage 的编号（由 Task 维护，并在 Task↔Executor 通信中携带）
- `op_id`: Executor 为“本次 Action 调用”生成的请求编号（Task 不生成，只接收并用于引用回填）
    - Task 发送请求时：`op_id` 可为空/忽略
    - Task 接收响应后：必须保存 `op_id`，用于形成 `planINFO`
- `scene_id`: 更上层系统传入的场景版本号（例如视觉/上层模块刷新物体列表时递增）

### **0.4 `arm_States<arm_model, arm_status>` 手臂信息
- `arm_model`
    - 调用 `gp_sub_state_`，检查当前左右臂的状态
    - 取值（仅在 `robot_state_ == GRASP_PLACE_STATE` 时有效）：
        - `string GP_HOLD`: GRASP_PLACE_STATE 下的待机状态
        - `string GP_EXECUTE`: GRASP_PLACE_STATE 下正在执行轨迹
        - `string GP_TRANSITION`: 状态切换中
- `arm_status<left, right>`
    - 调用 `left_trajectory_executing_` / `right_trajectory_executing_` / `dual_arm_trajectory_executing_` 
    - 只有在下面情况下，`left == Busy` 
        - `arm_model == GP_TRANSITION`
        - `arm_model == GP_EXECUTE` && `left_trajectory_executing_ == true`
        - `arm_model == GP_EXECUTE` && `dual_arm_trajectory_executing_ == true`
    - 只有在下面情况下，`right == Busy` 
        - `arm_model == GP_TRANSITION`
        - `arm_model == GP_EXECUTE` && `right_trajectory_executing_ == true`
        - `arm_model == GP_EXECUTE` && `dual_arm_trajectory_executing_ == true`
    - 其余时候为 Ready
        - C++ 中 `GP_PLANEXE` 可能在“轨迹刚完成但等待下一条 goal”的阶段保持一段时间（存在超时回 Ready Pose 的逻辑），因此 Ready/Busy 不应仅用 `gp_sub_state==GP_HOLD` 单条件推导。

### **0.5 `err_msg<err_code, string>` 错误代码与信息
- `err_code = 0` -> `string 'Success, trajectory is executed'`
- `err_code = 1` -> `string 'EC 1: Wrong Robot State, GP_TRANSITION'`
- `err_code = 2` -> `string 'EC 2: Current arm has task'`
- `err_code = 3` -> `string 'EC 3: Collision with other arm task'`
- `err_code = 4` -> `string 'EC 4: Bias between actual and desired position'`

### **0.6 `traj_status<timeUSE, traj_Holder.traj_data.joint_names[], joint_actual[], joint_desiredl[], joint_error[]>` 轨迹反馈信息

- `timeUSE`： 轨迹开始执行了多久，second
    - auto current_time = this->now();
    - auto duration = current_time - trajectory_start_time_;
    - feedback->time_use = duration;
- `traj_Holder.traj_data.joint_names[]`： string[]，关节名字
- `joint_actual[]`： 关节真实值：position，velocity
- `joint_desiredl[]`： 关节理论值：position，velocity
- `joint_error[]`： error.positions[i] = q_ref_[idx] - motor_state->q_meas[idx];

### **0.7 `execute_status<success, arm_States, retryable>` 轨迹结果信息

- `bool success`: 
    - true： 执行成功，`err_msg<err_code == 0, string>`
    - false：执行失败，`err_msg<err_code == xxx, string>`
- `arm_States<arm_model, arm_status>`
    - `arm_model`: `string GP_HOLD/GP_EXECUTE` or `string GP_TRANSITION`
    - `arm_status<left, right>`
        - `arm_status.left = Ready/Busy`
        - `arm_status.right = Ready/Busy`
- `bool retryable`:
    - 如果 `err_msg.err_code = 0`, `retryable` 是 false，输出 `string none`
    - 如果 `err_msg.err_code` 是 [1, 2, 3], `retryable` 是 true, 输出 `string retryable`
    - 如果 `err_msg.err_code` 是其他情况，`retryable` 是 false，输出 `string cannot retry`


# 1. 接口定义

### Action Clients 接口定义

### **1. `\LeftArmAction`** （Executor - Controlros）

### `LeftArmAction_client_` （Executor - Controlros）

#### Goal 输入：`LeftArmAction_client_.goal(header, action_INFO, action_COMP, traj_Holder.traj_data)` 
1. **定义**: Executor → Controlros
    - 输出给 **低层轨迹执行层 Controlros** 执行的信息
2. **场景信息**：`action_INFO`
3. **操作信息**: `action_COMP`
4. **轨迹信息**：`traj_Holder.traj_data`
5. **接口具体定义**：
    - `header`: 标准 ROS Header，含时间戳 Stamp 与坐标系 frame_id
    - `action_INFO<scene_id, stage_id, op_id>`: 
    - `action_COMP<type, stage, arm>`: GRASP/PLACE/BOTH, execute, RIGHT
    - `traj_Holder.traj_data`: 
        - `joint_names[]`: 关节名称列表
        - `q_trajStart`: 轨迹起点
        - `q_trajEnd`: 轨迹终点
        - `points[]`: 包含 `positions`, `velocities`, `accelerations`, `time_from_start` 的轨迹点序列

### `LeftArmAction_server_` （Controlros - Executor）

#### Feedback 输出：`LeftArmAction_server_.feedback(header, action_INFO, action_COMP, traj_status)`
1. **定义**：Controlros → Executor
    - 向 **低层轨迹规划层 Executor** 发送当前 Goal 执行状态
2. **轨迹实时信息**：`traj_status`
2. **接口具体定义**：
    - `header`: 标准 ROS Header，含时间戳 Stamp 与坐标系 frame_id
    - `action_INFO<scene_id, stage_id, op_id>`
    - `action_COMP<type, stage, arm>`
    - `traj_status<timeUSE, traj_Holder.traj_data.joint_names[], joint_actual[], joint_desiredl[], joint_error[]>`

#### Result 输出：`LeftArmAction_server_.result(header, action_INFO, action_COMP, execute_status)`
1. **定义**：Controlros → Executor
    - 向 **低层轨迹规划层 Executor** 反馈当前物体轨迹执行任务全部信息
2. **反馈信息**: `execute_status`
3. **接口具体定义**：
    - `header`: 标准 ROS Header，含时间戳 Stamp 与坐标系 frame_id
    - `action_INFO<scene_id, stage_id, op_id>`
    - `action_COMP<type, stage, arm>`
    - `execute_status(success, arm_States, retryable)`


### **2.`\RightArmAction`**（Executor - Controlros）

### `RightArmAction_client_` （Executor - Controlros）

#### Goal 输入：`RightArmAction_client_.goal(header, action_INFO, action_COMP, traj_Holder.traj_data)` 
1. **定义**: Executor → Controlros
    - 输出给 **低层轨迹执行层 Controlros** 执行的信息
2. **场景信息**：`action_INFO`
3. **操作信息**: `action_COMP`
4. **轨迹信息**：`traj_Holder.traj_data`
5. **接口具体定义**：
    - `header`: 标准 ROS Header，含时间戳 Stamp 与坐标系 frame_id
    - `action_INFO<scene_id, stage_id, op_id>`: 
    - `action_COMP<type, stage, arm>`: GRASP/PLACE/BOTH, execute, RIGHT
    - `traj_Holder.traj_data`: 
        - `joint_names[]`: 关节名称列表
        - `q_trajStart`: 轨迹起点
        - `q_trajEnd`: 轨迹终点
        - `points[]`: 包含 `positions`, `velocities`, `accelerations`, `time_from_start` 的轨迹点序列

### `RightArmAction_server_` （Controlros - Executor）

#### Feedback 输出：`RightArmAction_server_.feedback(header, action_INFO, action_COMP, traj_status)`
1. **定义**：Controlros → Executor
    - 向 **低层轨迹规划层 Executor** 发送当前 Goal 执行状态
2. **轨迹实时信息**：`traj_status`
2. **接口具体定义**：
    - `header`: 标准 ROS Header，含时间戳 Stamp 与坐标系 frame_id
    - `action_INFO<scene_id, stage_id, op_id>`
    - `action_COMP<type, stage, arm>`
    - `traj_status<timeUSE, traj_Holder.traj_data.joint_names[], joint_actual[], joint_desiredl[], joint_error[]>`

#### Result 输出：`RightArmAction_server_.result(header, action_INFO, action_COMP, execute_status)`
1. **定义**：Controlros → Executor
    - 向 **低层轨迹规划层 Executor** 反馈当前物体轨迹执行任务全部信息
2. **反馈信息**: `execute_status`
3. **接口具体定义**：
    - `header`: 标准 ROS Header，含时间戳 Stamp 与坐标系 frame_id
    - `action_INFO<scene_id, stage_id, op_id>`
    - `action_COMP<type, stage, arm>`
    - `execute_status(success, arm_States, retryable)`


### **3.`\DualArmAction`**（Executor - Controlros）

### `DualArmAction_client_` （Executor - Controlros）

#### Goal 输入：`DualArmAction_client_.goal (header, action_INFO, action_COMP, traj_Holder.traj_data)` 
1. **定义**: Executor → Controlros
    - 输出给 **低层轨迹执行层 Controlros** 执行的信息
2. **场景信息**：`action_INFO`
3. **操作信息**: `action_COMP`
4. **轨迹信息**：`traj_Holder.traj_data`
5. **接口具体定义**：
    - `header`: 标准 ROS Header，含时间戳 Stamp 与坐标系 frame_id
    - `action_INFO<scene_id, stage_id, op_id>`: 
    - `action_COMP<type, stage, arm>`: GRASP/PLACE/BOTH, execute, RIGHT
    - `traj_Holder.traj_data`: 
        - `joint_names[]`: 关节名称列表
        - `q_trajStart`: 轨迹起点
        - `q_trajEnd`: 轨迹终点
        - `points[]`: 包含 `positions`, `velocities`, `accelerations`, `time_from_start` 的轨迹点序列

### `DualArmAction_server_` （Controlros - Executor）

#### Feedback 输出：`DualArmAction_client_.feedback(header, action_INFO, action_COMP, traj_status)`
1. **定义**：Controlros → Executor
    - 向 **低层轨迹规划层 Executor** 发送当前 Goal 执行状态
2. **轨迹实时信息**：`traj_status`
2. **接口具体定义**：
    - `header`: 标准 ROS Header，含时间戳 Stamp 与坐标系 frame_id
    - `action_INFO<scene_id, stage_id, op_id>`
    - `action_COMP<type, stage, arm>`
    - `traj_status<timeUSE, traj_Holder.traj_data.joint_names[], joint_actual[], joint_desiredl[], joint_error[]>`

#### Result 输出：`DualArmAction_client_.result(header, action_INFO, action_COMP, execute_status)`
1. **定义**：Controlros → Executor
    - 向 **低层轨迹规划层 Executor** 反馈当前物体轨迹执行任务全部信息
2. **反馈信息**: `execute_status`
3. **接口具体定义**：
    - `header`: 标准 ROS Header，含时间戳 Stamp 与坐标系 frame_id
    - `action_INFO<scene_id, stage_id, op_id>`
    - `action_COMP<type, stage, arm>`
    - `execute_status(success, arm_States, retryable)`


## Action Clients 接口逻辑

### **1~2. `LeftArmAction_client_` or `RightArmAction_client_`**
- 输入：
    - `LeftArmAction_client_.goal(header, action_INFO, action_COMP, traj_Holder.traj_data)` 
        - `action_COMP<type, stage, arm>`: BOTH, execute, LEFT/RIGHT
    - `RightArmAction_client_.goal(header, action_INFO, action_COMP, traj_Holder.traj_data)` 
- 确保机器人处于 GRASP_PLACE_STATE 且不在 GP_TRANSITION 中
    - `arm_States.arm_model == string GP_TRANSITION`, 输出action result：`err_msg<err_code == 1, string>`
        - 其他的, pass
- 检查当前手臂是否Ready： `if (left_trajectory_executing_) = false` or `if (right_trajectory_executing_) = false`
    - 如果 true，当前的 goal 直接 REJECT, 输出action result：`err_msg<err_code == 2, string>`
- 触发 `HandleLeftGoal` or `HandleRightGoal` 回调：
    - 检查 `if (dual_arm_trajectory_executing_) = false`, true：
        - 当前的 goal 直接 REJECT, 输出action result：`err_msg<err_code == 3, string>`
    - 检索 `traj_Holder.traj_data.joint_names`, 看里面包含哪些需要执行的关节ID
    - 检查执行的关节中是否包含腰部：
        - 如果包含: 标记 `have_waist == 1`, 然后检查另一条手臂 `xxx_trajectory_executing_` 是否为 false：
            - 如果是 true，当前的 goal 直接 REJECT,输出action result：`err_msg<err_code == 3, string>`
            - 如果是 false，返回 `ACCEPT_AND_EXECUTE`, 激活 `HandleLeftAccepted` or `HandleRightAccepted`
        - 如果不包含: 标记 `have_waist == 0`，然后检查另一条手臂 `xxx_trajectory_executing_` 是否为 false：
            - 如果是true，检查另一条手臂是否包含腰部信息：
                - 如果另一条手臂`have_waist == 1`, 当前的 goal 直接 REJECT,输出action result：`err_msg<err_code == 3, string>`
                - 如果另一条手臂`have_waist == 0`, 返回 `ACCEPT_AND_EXECUTE`, 激活 `HandleLeftAccepted` or `HandleRightAccepted`
            - 如果是 false，返回 `ACCEPT_AND_EXECUTE`, 激活 `HandleLeftAccepted` or `HandleRightAccepted`
    - 如果当前轨迹 `ACCEPT_AND_EXECUTE`，action feedback 反馈关节当前信息
- 插值结束，设置 `left_trajectory_executing_ = false` or `right_trajectory_executing_ = false`
- `locked_positions_` 更新为手臂当前位置（保持姿态），然后检查`locked_positions_ ` 和 `traj_Holder.traj_data.q_trajEnd` 的差别是否在在 `threshold = 1e-3` 里面
    - 如果在，那么 pass
    - 如果不在，那么输出 action result：`err_msg<err_code == 4, string>`
- Action Server 返回 Succeed，输出：
    - `LeftArmAction_server_.result(header, action_INFO, action_COMP, execute_status)`
    - `RightArmAction_server_.result(header, action_INFO, action_COMP, execute_status)`


### **3. `/DualArmAction_client_`**
- 输入：
    - `DualArmAction_client_.goal(header, action_INFO, action_COMP, traj_data_left, traj_data_right)` 
        - `action_COMP<type, stage, arm>`: BOTH, execute, DUAL
- 确保机器人处于 GRASP_PLACE_STATE 且不在 GP_TRANSITION 中
    - `arm_States.arm_model == string GP_TRANSITION`, 输出action result：`err_msg<err_code == 1, string>`
        - 其他的, pass
- 检查当前手臂是否Ready： `if (dual_arm_trajectory_executing_) = false`
    - 如果 true，当前的 goal 直接 REJECT, 输出action result：`err_msg<err_code == 2, string>`
- 触发 `HandleDualArmGoal` 回调：
    - 检查 `if (left_trajectory_executing_) = false` AND `if (right_trajectory_executing_) = false`, 如果任一为 true：
        - 当前的 goal 直接 REJECT, 输出action result：`err_msg<err_code == 3, string>`
    - 分别检索 `traj_data_left.joint_names` 和 `traj_data_right.joint_names`, 看里面包含哪些需要执行的关节ID
    - 调用 `TrajDataToJointTrajectory()` 分别转换左右臂轨迹
    - 如果当前轨迹 `ACCEPT_AND_EXECUTE`，action feedback 分别反馈左右臂关节当前信息
- 同步插值左右臂关节，确保时间轴对齐
- 插值结束，设置 `dual_trajectory_executing_ = false`
- `locked_positions_` 更新为手臂当前位置（保持姿态），然后检查：
    - 左臂: `locked_positions_` 和 `traj_data_left.q_trajEnd` 的差别是否在 `threshold = 1e-3` 里面
    - 右臂: `locked_positions_` 和 `traj_data_right.q_trajEnd` 的差别是否在 `threshold = 1e-3` 里面
    - 如果都在，那么 pass
    - 如果任一不在，那么输出 action result：`err_msg<err_code == 4, string>`
- Action Server 返回 Succeed，输出：`DualArmAction_server_.result(header, action_INFO, action_COMP, execute_status_left, execute_status_right)`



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
- **Usage**: 向 ROS 生态系统（如 MoveIt, Rviz）广播当前关节状态
- **Executor** 通过 `Arm_State_Sub` 实时监控 `\Arm_States_Pub`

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
- **`GP_PLANEXE` (执行/等待)**: 
    - 正在执行由 **Executor** 下发的 `traj_data`，或已执行完毕但处于等待下一条 Goal 的阶段。
    - 实现里“轨迹全部完成”后不会立刻切回 `GP_HOLD`；若长期空闲（默认 300s），会通过 `GP_TRANSITION` 回到 Ready Pose，再进入 `GP_HOLD`
    - 

## B. 模块与函数定义（引用旧定义）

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




## C. 别的逻辑（暂时不管）
- **Controlros** 
    - 在 `HandleDualArmGoal` 中，解析包含左右臂关节的联合轨迹。
    - 同步插值左右臂关节，确保时间轴对齐。
    - 若任一臂触发错误（如跟踪误差过大），双臂同时停止（Abortion）。

## D. 旧Controlros代码需要修改的地方
- **Action Server 迁移**: 当前使用 `control_msgs/action/FollowJointTrajectory` 的 `/left_arm_controller/...` 等服务需要逐步替换为 `g1_interfaces::action::LeftArm/RightArm/DualArm`，Goal/Feedback/Result 中的 `TrajData`/`TrajStatus`/`ExecuteStatus` 分别映射到 Controlros 的插值状态和结果结构。实现思路是先写一层转换器，从 TrajData 还原 `trajectory_msgs::msg::JointTrajectory`，再复用现有插值逻辑，同时根据 `ExecuteStatus` 的 `retryable/err_msg` 赋值反馈、Result 里的 `arm_states` 映射 `gp_sub_state_` 与 `locked_positions_`。
- **轨迹数据结构**: Controlros 当前沿用 `trajectory_msgs::JointTrajectory`，但文档要求使用 `TrajData.msg` 明确 `q_trajStart/q_trajEnd`。需要添加 `TrajData` 到 `Handle*Goal` 的入口签名、在执行前后保存 `q_trajStart/q_trajEnd` 两个标记，并将 `TrajPoint` 中的 `velocities/accelerations` 用于插值反馈 `traj_status.joint_desired`。
- **ArmStates/Pub**: 需要持续发布 `g1_interfaces::msg::ArmStates`（`Arm_States_Pub`），使 `g1_strategy_task` 能判断左/右手 Ready/Busy；该消息应从 `robot_state_/gp_sub_state_` 与 `left/right/dual` 轨迹执行 flag 推导 Busy/Ready。当前已经新增 `PublishArmStates` 方法（20Hz 频率）但仍需细化 `arm_model` 字串反映 `GP_HOLD/GP_EXECUTE/GP_TRANSITION`，并确保 `locked_positions_` 逻辑与 `ArmStates` 保持一致。
- **Lock 状态与 ArmStatus**: `locked_positions_` 作为 “locked_joint_states” 发布后，还需在 `ArmStates.arm_status` 里说明 `left/right` 是否 Ready（仅在 `gp_sub_state_ == GP_HOLD` 且左右轨迹不运行时 Ready）。如果检测到腰部/双臂冲突，必须在 Publish 里上报 Busy，防止执行层重发 Goal。
- **Executor 接口兼容性**: 由于 Executor 仍需访问 `/locked_joint_states` 和 `Arm_States_Pub`，需要在现有 `g1_motion_controlros.cpp` 中保留旧 FollowJointTrajectory servers 作为兼容手段，同时在文档中记录迁移进度，确保故障恢复期间 Task 仍能调用 Back2GP/Back2Home。现阶段建议将 FollowJointTrajectory action handlers包装为 g1_interfaces action 的“兼容适配层”。