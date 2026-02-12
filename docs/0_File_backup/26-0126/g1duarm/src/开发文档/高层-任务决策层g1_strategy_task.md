# 高层-任务决策层 Task 框架

**Version**: V1.2
**Type**: python, `g1_strategy_task.py`
**涉及节点**：高层决策层Task，底层轨迹规划层Executor，底层轨迹执行层Controlros
**执行模块**： 
    - `GRASP()`: 执行抓取
    - `PLACE()`：执行放置（检查是否有在抓取，有抓取则报错）
    - `GRASP_PLACE()`: 执行抓取和放置

# 0. 数据和结构体定义

> 说明：本章节用于定义 **Task 侧会用到/会读写** 的数据体（字段语义 + 在 Python/ROS 消息层的常见类型形态）。

### **0.1 基础字段类型（建议）**

- `object_id`: `int`（同一 work zone 内唯一即可）
- `class<name, type>`: `str`, 物体名字，物体种类
- `pose`: `geometry_msgs/msg/Pose`（包含 `position` + `orientation`）
- `header`: `std_msgs/msg/Header`
- `err_code`: `int`
- `err_msg`: `str`

### **0.2 `action_COMP<type, stage, arm>`（枚举/字符串均可）**

- `type`: `GRASP` / `PLACE`
- `stage`: `INIT` / `EVALUATE` / `EXECUTE`
- `arm`: `LEFT` / `RIGHT` / `DUAL`

### **0.3 `action_INFO<scene_id, stage_id, op_id>`**

- `stage_id`: 当前 Stage 的编号（由 Task 维护，并在 Task↔Executor 通信中携带）
- `op_id`: Executor 为“本次 Action 调用”生成的请求编号（Task 不生成，只接收并用于引用回填）
    - Task 发送请求时：`op_id` 可为空/忽略
    - Task 接收响应后：必须保存 `op_id`，用于形成 `planINFO`/`related_planINFO`
- `scene_id`: 更上层系统传入的场景版本号（例如视觉/上层模块刷新物体列表时递增）

### **0.4 `planINFO<op_id, traj_id>`**

- **目标**：用于唯一索引一条已缓存轨迹（Task 仅保存索引，轨迹数据留在 Executor 内部缓存/数据库）
- `op_id`: 来自 Executor 为本次规划调用生成的 `action_INFO.op_id`
- `traj_id`: 来自该次规划输出中 `traj_Holder` 里的轨迹编号（**op_id 作用域内唯一**）

### **0.5 `related_planINFO<related_op_id, related_traj_id>`（仅 place 需要）**

- **目标**：place 必须引用关联 grasp 的轨迹终点，作为 place 的规划/执行起点基准
- `related_op_id`: 被引用 grasp 的 `planINFO.op_id`
- `related_traj_id`: 被引用 grasp 的 `planINFO.traj_id`

### **0.6 `execute_status(success, execute_arm, arm_status, gp_sub_state, err_code, err_msg, retryable)`**

- **调度字段**：
    - `arm_status`: Busy/Ready（Task 的调度仅依赖此字段）
- **诊断字段**（不参与调度，仅用于诊断与策略分支）：
 - **诊断字段**（不参与调度，仅用于诊断与策略分支）：
    - `gp_sub_state`: GP_HOLD/GP_TRANSITION/GP_PLANEXE/...
    - `err_code` / `err_msg`
    - `retryable`: 是否可重试

# 1. 接口定义

### Action 接口定义

### A `\strategyTaskAction_Service` （Interface - Task）

#### Goal 输入：`strategyTaskAction.goal(header, scene_id, task_Type, armNUM, grasp_Target[], place_Target[])` 
1. **定义**: Interface → Task
    - 给 **高层任务决策层 Task** 执行的信息
2. **任务信息**：`task_Type`
3. **场景和模式信息**: `scene_id，string mode`
4. **抓取和放置点信息**：`traj_Holder.traj_data`
5. **接口具体定义**：
    - `header`: 标准 ROS Header，含时间戳 Stamp 与坐标系 frame_id
        - `std_msgs/Header header`
    - `int32 scene_id`: 场景版本号，上层传递下来
    - `string task_Type`: GRASP / PLACE / GRASP_PLACE
    - `string armNUM`: ONE / MULTI
    - `GraspTarget.msg -> grasp_Target[]<object_INFO, grasp_pose>`
        - `object_INFO<object_id, class>`: 物体id、物体类别
            - `class<name, type>`
        - `grasp_pose<pose, pose_stamped, grasp_COMP>`: 物体目标位姿 & 多维数组（必须包含 `header.frame_id`）
            - `grasp_COMP`: 包含 confidence
    - `PlaceTarget.msg -> place_Target[]<object_INFO, place_pose>`
        - `object_INFO<object_id, class>`: 物体id、物体类别
            - `class<name, type>`
        - `place_pose<pose, pose_stamped, place_COMP>`: 物体目标位姿 & 多维数组（必须包含 `header.frame_id`）
        - `place_COMP`: 包含 confidence

#### Feedback 输出：`strategyTaskAction.feedback(header, action_INFO, action_COMP, task_Module, task_Status)`
1. **定义**：Task → Interface
    - 向 **高层智能决策层 Interface** 发送当前 Goal 执行状态
2. **执行模块**：`task_Module`
3. **任务状态**：`task_Status`
4. **接口具体定义**：
    - `header`: 标准 ROS Header，含时间戳 Stamp 与坐标系 frame_id
    - `action_INFO<scene_id, stage_id, op_id>`
    - `action_COMP<type, stage, arm>`
    - `string task_Module`: `grasp_Module`/`place_Module`/`grasp_place_Module`
        - `string task_Type == GRASP` -> `task_Module == grasp_Module`
        - `string task_Type == PLACE` -> `task_Module == grasp_Module`
        - `string task_Type == GRASP_PLACE` -> `task_Module == grasp_place_Module`
    - `task_Status<process_Time, object_Completed, objects_Total, status_msg>`
        - `process_Time`: 处理的时间
        - `object_Completed`: 完成放置的物体
        - `objects_Total`: 一共有多少个物体
        - `string status_msg`: "Working...."

#### Result 输出：`strategyTaskAction.feedback(header, action_INFO, action_COMP, task_Module, task_Status)`
1. **定义**：Task → Interface
    - 向 **低层轨迹规划层 Executor** 反馈当前物体轨迹执行任务全部信息
2. **执行模块**：`task_Module`
3. **任务状态**：`task_Status`
4. **接口具体定义**：
    - `header`: 标准 ROS Header，含时间戳 Stamp 与坐标系 frame_id
    - `action_INFO<scene_id, stage_id, op_id>`
    - `action_COMP<type, stage, arm>`
    - `string task_Module`: `grasp_Module`/`place_Module`/`grasp_place_Module`
    - `task_Status<process_Time, object_Completed, objects_Total, status_msg>`
        - `process_Time`: 处理的时间
        - `object_Completed`: 完成放置的物体
        - `objects_Total`: 一共有多少个物体
        - `string status_msg`: "Completed", "Error:..."

#### B `\PlanMotionAction_Client`（Task - Executor）
- GOAL: `planMotion.goal(header, action_INFO, action_COMP, plan_target[i])`
- Feedback：`planMotion.feedback(header, action_INFO, action_COMP, plan_Msg)`
- Result: `planMotion.result(header, action_INFO, object_iKSorted, plan_Msg[i], planINFO[i])`

#### C `\ExecutionMotionAction_Client`（Task - Executor）
- GOAL：`executeMotion.goal(type_A, type_B)`
    - > 输入 1:
        - `executeMotion.goal.type_A(header[A], action_INFO[A], action_COMP[A], planINFO[A], planINFO[A]])`
        - `executeMotion.goal.type_B(nan, nan, nan, nan, nan)`
    - > 输入 2: 
        - `executeMotion.goal.type_A(header[A], action_INFO[A], action_COMP[A], planINFO[A], planINFO[A]])`
        - `executeMotion.goal.type_B(header[B], action_INFO[B], action_COMP[B], planINFO[B], planINFO[B]])`
- Feedback：`executenMotion.feedback(type_A, type_B)`
    - > 输出 1:
        - `executeMotion.feedback.type_A(header[A], action_INFO[A], action_COMP[A], execute_status[A])`
        - `executeMotion.feedback.type_B(nan, nan, nan, nan)`
    - > 输出 2: 
        - `executeMotion.feedback.type_A(header[A], action_INFO[A], action_COMP[A], execute_status[A])`
        - `executeMotion.feedback.type_B(header[B], action_INFO[B], action_COMP[B], execute_status[B])`
- Result: `executenMotion.result(type_A, type_B)`
    - > 输出 1:
        - `executeMotion.result.type_A(header[A], action_INFO[A], action_COMP[A], execute_status[A])`
        - `executeMotion.result.type_B(nan, nan, nan, nan)`
    - > 输出 2: 
        - `executeMotion.result.type_A(header[A], action_INFO[A], action_COMP[A], execute_status[A])`
        - `executeMotion.result.type_B(header[B], action_INFO[B], action_COMP[B], execute_status[B])`


## Action 接口逻辑

### **1. `\strategyTaskAction`**
1. 输入 Goal `strategyTaskAction.goal`
2. 获取 Goal 的 `task_Type`，判断：
    - `task_Type == GRASP` -> 调用 `task_Module.grasp_Module`
    - `task_Type == PLACE` -> 调用 `task_Module.place_Module`
    - `task_Type == GRASP_PLACE` -> 调用 `task_Module.grasp_place_Module`
        - 调用 `stage_armAllocation()`
        - 调用 `stage_armReset(Back2GP_State)`
        - 调用 `stage_armDual()`
        - 调用 `stage_armReset(Back2GP_State)`
3. 执行过程中，反馈 `strategyTaskAction.feedback` 给 **高层智能决策层 Interface**
    - **低层轨迹规划层 Executor** 收到 `executenMotion.result(type_A, type_B)`
        - 检查 `workZone.left() and workZone.left()` or `workZone.shared()`
        - 反馈 `object_Total` and `object_Completed`
    - `string status_msg`: "Working...."
4. 输出 Result `strategyTaskAction.result` 给 **高层智能决策层 Interface**
    - `string status_msg`: "Completed" or "Error:..."

#### ROS2 Service 接口定义

- **回到 GP State状态**：`\Back2GP_State`

# 2. 模块、函数的定义

## A. 关键变量定义

### **A.1 抓取放置变量：`glist()` 和 `plist()`**

#### `glist.Target()`：
- `glist.Target.gTi()`: 最初的抓取list（包含物体id等相关参数）
- `glist.Target.gTSys()`: Pose对称后的抓取list（包含物体id等相关参数）
- `glist.Target.gTall()`: 抓取点融合

#### `glist.Offset()`：
- `glist.Offset.gOi()`: offset 后的抓取list（包含物体id等相关参数）
- `glist.Offset.gOSys()`: offset 后的对称抓取list（包含物体id等相关参数）
- `glist.Offset.gOall()`: offset 后的抓取点融合

#### `plist.Target()`：
- `plist.Target.pTi()`: 最初的放置list（包含物体id等相关参数）

#### `plist.Offset()`：
- `plist.Offset.pOi()`: offset后的放置list（包含物体id等相关参数）

### **A.2 工作区索引变量: `workZone()`**

根据基座坐标系 $Y$ 轴（或相关分割轴），将工作空间划分为三个逻辑区域

#### `workZone.left()`: **Zone_L** 左臂独占区，Y_max > Y > Y_L
- `glist_left.target()`: Zone_L 的物体抓取 list
- `glist_left.offset()`: Zone_L 的物体抓取 Offset list
- `plist_left.target()`: Zone_L 的物体放置 list
- `plist_left.offset()`: Zone_L 的物体放置 Offset list

#### `workZone.right()`: **Zone_R** 右臂独占区, Y_min < Y < Y_R
- `glist_right.target()`: Zone_R 的物体抓取 list
- `glist_right.offset()`: Zone_R 的物体抓取 Offset list
- `plist_right.target()`: Zone_R 的物体放置 list
- `plist_right.offset()`: Zone_R 的物体放置 Offset list

#### `workZone.shared()`: **Zone_S** 中间混合区, Y_R < Y < Y_L
- `glist_shared.target()`: Zone_S 的物体抓取 list
- `glist_shared.offset()`: Zone_S 的物体抓取 Offset list
- `plist_shared.target()`: Zone_S 的物体放置 list
- `plist_shared.offset()`: Zone_S 的物体放置 Offset list
- 双臂均可达，但存在碰撞风险

#### `workZone.outofBoundary()`: **Zone_OOB** 超过工作区, Y < Y_min && Y > Y_max
- `glist_outofBoundary`: 储存超出范围的抓取 target 点
- `plist_outofBoundary`: 储存超出范围的放置 target 点

#### `workZone.doubleCheck()`: **Zone_DC** 求解或规划失败的存放区, 暂不处理
- `glist_doubleCheck`: 储存求解或规划失败的抓取 target 点
- `plist_doubleCheck`: 储存求解或规划失败的放置 target 点

#### `workZone.switch()`: **Zone_SW** 抓取点的放置位置不在当前手臂工作区, 需要另一条手臂抓取到 zone shared
- `glist_switch.target()`: 储存当前机械臂工作范围无法覆盖但另一条手臂能覆盖的点
- `glist_switch.offset()`: 储存当前机械臂工作范围无法覆盖但另一条手臂能覆盖的offset点



## B. 函数定义

### **B.1 Sysmetric函数:** `listSys(Pose)`
- 根据每个物体原始 Pose，生成orientation 180°对称Pose
- 对称在物体的坐标系里做
- 需要用**四元数转换函数**执行

### **B.2 Offset函数:** `offsetPose(Pose, State)`
- 用于offset Target 的 Pose，在目标位姿进行平移
- `state`: `primitive_type`, string, grasp or place
    - `state == grasp`: `h_offset.grasp`，计算grasp点的offset
    - `state == place`: `h_offset.place`，计算place点的offset
    - 数值在 **高层智能决策层 Interface** 里定义
-  输出 offset 后的 Pose


### **B.3 双臂可达性:** `armManipulattion()`

### **B.4 Pose处理函数:** `handlePTS()`

#### **目标**：
- 根据 **高层智能决策层 Interface** 给的 `grasp_Target[]` 点按照 confidence 降序分配到 `glist.Target.gTi()` 
- 根据 **高层智能决策层 Interface** 给的 `place_Target[]` 点按数组顺序（优先级从高到低）分配到 `plist.Target.pTi()` 
- 对`glist.Target.gTi()`里的点进行对称处理
- 对`glist.Target.gTi()` 和 `plist.Target.pTi()` 里的点进行 offset 处理

#### 工作逻辑
1. 输入：`grasp_Target[]`，`place_Target[]`
2. 按照 confidence，将`grasp_Target[]` 和 `place_Target[]` 分别降序分配：
    - `grasp_Target[]` -> `glist.Target.gTi()`
    - `place_Target[]` 
        - 根据 **高层智能决策层 Interface** 要求，将`place_Target[]`里面的每个点加入需要放置的物体id
            - 例子：假如 `glist.Target.gTi()` 排列是<object 2, object 1, object 3> 且 <object 2, object 3> 在放置点 <P1>, <object 1> 在 <P2>，那么 <P1> 点需要包含 <object 2, object 3>的信息
        - 然后按`place_Target[]`的顺序分配到 `plist.Target.pTi()` 
3. 对 `glist.Target.gTi()` 里的点进行对称处理:
    - 循环调用`listSys(Pose)`，得到每个Pose的对称点
    - 按`glist.Target.gTi()`的排序，将生成的点放在 `glist.Target.gTSys()`
4. 对 `glist.Target.gTi()` 和 `plist.Target.pTi()` 里的点进行 offset 处理：
    - 循环调用`offsetPose(Pose, State)`：
        - 将 `glist.Target.gTi()` 里面的点 offset，分配到 `glist.Offset.gOi()`
        - 将 `glist.Target.gTSys()` 里面的点 offset，分配到 `glist.Offset.gTSys()`
        - 将 `plist.Target.pTi()` 里面的点 offset，分配到 `plist.Offset.pOi()`
5. 将对称点融合进目标点：
    -  `glist.Target.gTi()` + `glist.Target.gTSys()` -> `glist.Target.gTall()`
        - 遍历 `glist.Target.gTi()` 和 `glist.Target.gTSys()`
        - 根据 `glist.Target.gTi()` 的排序和物体id，将同一个物体id的 Pose 与 `glist.Target.gTSys()` 交叉插入 `glist.Target.gTall()`
        - 最终排序应该是：11223344...
    - `glist.Offset.gOi()` + `glist.Offset.gTSys()` -> `glist.Offset.gOall()`
        - 遍历 `glist.Offset.gOi()` 和 `glist.Offset.gOSys()`
        - 根据 `glist.Offset.gOi()` 的排序和物体id，将同一个物体id的 Pose 与 `glist.Offset.gOSys()` 交叉插入 `glist.Offset.gOall()`
        - 最终排序应该是：11223344...
6. 输出：
    - `glist()`：`glist.Target.gTall()` && `glist.Offset.gOall()`
    - `plist()`：`plist.Target.pTi()` && `plist.Offset.pOi()`

### **B.5 Pose分配函数:** `assignedPTS()`

#### **目标**：
- 根据几何区域，分配 `glist()` 和 `plist()` 到 `workZone()`
- 检查 `workZone()`，每个zone里的 grasp 和 place list的点都应该在对应机械臂的工作范围
    - zone share里面是左右机械臂都是可以到达的状态

#### 工作逻辑
1. 输入：`glist()`，`plist()`
2. **硬约束：机器机身几何**：根据 **高层智能决策层 Interface**:
    - 检查`glist.Target.gTall()` 和 `plist.Target.gTi()` 里面点，是否超出以下范围：
        - <$x_{min}$, $x_{max}$>
        - <$y_{min}$, $y_{max}$>
        - <$z_{min}$, $z_{max}$>
    - 超出范围的点则分别放到：`glist_outofBoundary` 和 `plist_outofBoundary`
        - 如果全部落入这个范围，报错
    - 消除 `glist.Offset.gOall()`、`plist.Offset.pOi()` 中对应的物体id的点
    
2. **硬约束：抓放点分配**：根据 **高层智能决策层 Interface** 对 `Y_L` 和 `Y_R` 的定义
    - 在当前机器人torso link 下，检查`glist()` 和 `plist()` 里面点 position Y 的大小：
        - 如果 Y_L < Y，点放到`workZone.left()`
            - `glist.Target.gTall()` -> `glist_left.target()`
            - `glist.Offset.gOall()` -> `glist_left.offset()`
            - `plist.Target.gTi()` -> `plist_left.target()`
            - `plist.Offset.pOi()` -> `plist_left.offset()`
        - 如果 Y_L > Y > Y_R，点放到`workZone.shared()`
            - `glist.Target.gTall()` -> `glist_shared.target()`
            - `glist.Offset.gOall()` -> `glist_shared.offset()`
            - `plist.Target.gTi()` -> `plist_shared.target()`
            - `plist.Offset.pOi()` -> `plist_shared.offset()`
        - 如果 Y < Y_R，点放到`workZone.right()`
            - `glist.Target.gTall()` -> `glist_right.target()`
            - `glist.Offset.gOall()` -> `glist_right.offset()`
            - `plist.Target.gTi()` -> `plist_right.target()`
            - `plist.Offset.pOi()` -> `plist_right.offset()`
    - 所有物体只能落入相应Y的区间，没有例外

3. **硬约束：机械臂的可达性**：
    - 调用 `armManipulattion()`, 计算出双臂目前状态下的正向运动可达性Map
    - 遍历 `workZone.left()`、 `workZone.shared()` 和 `workZone.right()`：
        - 找出物体 $O_i$ 的放置点在哪个 work zone
            - 假如在同一个 work zone，return，检查下一个点
            - 假如不在同一个 work zone，next，执行下一步检查
        - 检查放置点是否跨越当前所属区域机械臂的可达边界
            - 例如：<object 2> 需要放到 <P1>，但 <object 2> 在 Zone_R，而 <P1> 在 zone_L，这就是超过当前所属区域机械臂的可达边界
            - 如果在，return，检查下一个点
            - 如果不在，next，执行下一步检查
        - 检查放置点是否在另一条机械臂的可达边界
            - 如果在，将抓取点的 target Pose 和 offset pose 从当前 work zone 取出来
                - `glist_xxx.target()` -> `glist_switch.target()`, 包含原本抓取点所在的工作区域
                - `glist_xxx.offset()` -> `glist_switch.offset()`, 包含原本抓取点所在的工作区域   
    - 如果全部不可达，报错
    - 检查放置点是否在可达区域内；如果不可达，报错

4. 输出：
    - `workZone.left()`，`workZone.right()`，`workZone.shared()`
    - `workZone.outofBoundary()`
    - `workZone.switch()`

## C. 语义定义

### **C.1 Stage 1: 抓放点分区** `stage_pointsAllocation()`

##### **目标**：对当前 `grasp_Target[]`，`place_Target[]` 进行分区
##### **要求**：完成 Stage 后，获得 `workZone.outofBoundary()`、`workZone.switch()`、`workZone.shared()` 

**工作逻辑**：
1. 输入：
    - `grasp_Target[]`，`place_Target[]`
    - 机器人状态
2. 点集第一次排序：初始化排序，获得`workZone.left()`，`workZone.right()`、`workZone.shared()` 
    - 所有接口、服务、参数等
    - 订阅器 `\Arm_States_Sub` 订阅 **底层轨迹执行层 controlros** 的话题 `\Arm_States_Pub`
        - 获取`arm_model`、`arm_status<left, right>`
        - 确认当前双臂状态。如果双臂有任何任务，等待任务完成再进行下一步
            - 当前 **底层轨迹执行层 controlros**  已提供 `/locked_joint_states` 
            - Busy/Ready 由 `\ExecutionMotionAction` 的 `execute_status.arm_status` 直接观测；若 `\Arm_States_Pub` 尚未实现，可用上述两者替代
    - 分配点到 work zone
        - 检查 `grasp_Target[]`，`place_Target[]`是否存在点缺失confidence、pose等信息
            - 如果有，报错然后不再执行流程：return
        - 调用 `handlePTS()` 和 `assignedPTS()`，分配点
        - 输出 `workZone.left()`，`workZone.right()`、`workZone.shared()` 
3. 点集第二次排序：基于ik cost的点排序，更新 `workZone.left()`，`workZone.right()`，`workZone.shared()` 
        - 调用 **底层轨迹规划层 executor** Action 服务 `\PlanMotionAction`
            - GOAL: 基于 ik cost重新排序 
                - Goal Series 1: `workZone.left()` -> SubGoal GS1_1 && SubGoal GS1_2
                - Goal Series 2: `workZone.right()`-> SubGoal GS2_1 && SubGoal GS2_2
                - Goal Series 3: `workZone.shared()` -> SubGoal GS3_1, SubGoal GS3_2, SubGoal GS3_3, SubGoal GS3_4
            - 流程：
                - Goal输入：`planMotion.goal(header, action_INFO, action_COMP, plan_target[i])
                    - 对于 `workZone.left()` -> `action_COMP.stage == init` && `action_COMP.arm == LEFT`
                        - SubGoal GS1_1: `action_COMP.type == grasp`
                        - SubGoal GS1_2: `action_COMP.type == place`
                    - 对于 `workZone.right()` -> `action_COMP.stage == init` && `action_COMP.arm == RIGHT`
                        - SubGoal GS2_1: `action_COMP.type == grasp`
                        - SubGoal GS2_2: `action_COMP.type == place`
                    - 对于 `workZone.shared()` -> `action_COMP.stage == init`
                        - SubGoal GS3_1: `action_COMP.arm == LEFT` && `action_COMP.type == grasp`
                        - SubGoal GS3_2: `action_COMP.arm == LEFT` && `action_COMP.type == place`
                        - SubGoal GS3_3: `action_COMP.arm == RIGHT` && `action_COMP.type == grasp`
                        - SubGoal GS3_4: `action_COMP.arm == RIGHT` && `action_COMP.type == place`
                - Feedback输出：`planMotion.feedback(header, action_INFO, action_COMP, plan_Msg)`
                - Result输出：`planMotion.result(header, action_INFO, object_iKSorted, plan_Msg[i], planINFO[i])`
            - 每一个 Goal 输出都更新到 `workZone.left()`、`workZone.right()`、`workZone.shared()`的 `planMotion.result`
        - 遍历 `workZone.left()` -> `workZone.right()` -> `workZone.shared()`
            - 每次遍历读取 `workZone.xxx()` 信息（结构体和`planMotion.result`应该一致）
                    - 检索 `object_iKSorted`，根据 `object_iKSorted` 的信息，把所有 zone 中出现的不可IK求解的点从当前 work zone提出来，全部放在 `workZone.doubleCheck()`
            - 基于ik cost的点对 `workZone.left()`、`workZone.right()`、`workZone.shared()` 排序
4. 输出排序完成的 `workZone.left()`、`workZone.right()`、`workZone.shared()`
5. 反馈 `workZone.doubleCheck()`，完成 stage

### **C.2 Stage 2: 双臂执行作业** `stage_armsAllocation(armNum)`

##### **目标**：完成 work zone 里面的物体抓放任务
##### **要求**：
1. 完成 `stage_armsAllocation.armSingle()` 后，指定的`workZone.shared()` 不存在任何遗留点
2. 完成 `stage_armsAllocation.armDual()` 后，指定的`workZone.left()` && `workZone.right()`不存在任何遗留点
3. 完成 Stage 后， 更新 `workZone.outofBoundary()` 和 `workZone.switch()`

#### **工作逻辑**：
1. 输入：
    - `armNUM`: 工作的手臂数量
2. 根据不同的 `armNum`, 分配执行的函数：
    - `armTask == ONE` -> 调用 `stage_armsAllocation.armSingle()`
        - 输入 `workZone.left()`、`workZone.right()`、`workZone.shared()`
    - `armTask == MULTI` -> 调用 `stage_armsAllocation.armDUAL()`
        - 输入 `workZone.left()`、`workZone.right()`, 并报告无法处理 `workZone.shared()`的点
3. 检查当前机械臂状态：
    - 确认机械臂都处于 Ready 状态 && 对应 workzone 的点执行完成
    - 反馈 `workZone.doubleCheck()`，清零 `workZone.shared_cache()`
    - 完成 stage

#### **Substage 工作逻辑 1**：`stage_armsAllocation.armSingle()`
1. 输入：
    - `workZone.left()` && `workZone.right()` && `workZone.shared()`
    - 机器人状态
2. 执行抓放规划：
    - 左臂和右臂异步执行
    - 获取 `workZone.left()` && `workZone.right()` && `workZone.shared()`
        - 优先执行 `workZone.left()` && `workZone.right()`，其次 `workZone.shared()`
        - 对于 `workZone.left()` && `workZone.right()`
            - 按照里面的 `Cost_ik`, 按从小到大的顺序排列，然后插入到 `workZone.LR_cache()`
            - `workZone.LR_cache()` 根据 `action_COMP.arm == LEFT/RIGHT` 而分别用左臂或右臂单独执行
                - `workZone.LR_cache()` 在执行完本 stage 后清零
        - 对于 `workZone.shared()`
            - 针对每个物体抓取的cost，比对同一物体是左臂执行还是右臂执行比较好
            - 同一物体 cost 高的点从 `workZone.shared()` 提出来放到 `workZone.shared_cache()`
                - `workZone_cache()` 在执行完本 stage 后清零
            - 重新根据 cost 从低到高降序排列，选出 `object_id[i]`的 Joints 进行规划

    - 遍历全部抓取点，需完成单轮抓放后再继续：
        - 调用 Action 服务 `\PlanMotionAction`
            - Goal输入：`planMotion.goal(header, action_INFO, action_COMP, plan_target[i])`
                - `planINFO<op_id, traj_id>`来自 stage 1 `action_COMP.stage == ini` 输出
                    - 必须在 `plan_target` 中携带 `related_planINFO<related_op_id, related_traj_id>`，其值等于被引用 grasp 的 `planINFO<op_id, traj_id>`
                - `action_COMP.arm == LEFT` or `action_COMP.arm == RIGHT`，`action_COMP.stage == evaluate`
                    - Sub Goal 1: `action_COMP.stage == evaluate` && `action_COMP.type == grasp` 
                    - Sub Goal 2: `action_COMP.stage == evaluate` && `action_COMP.type == place`
            - Feedback输出：`planMotion.feedback(header, action_INFO, action_COMP, plan_Msg)`
            - Result输出：`planMotion.result(header, action_INFO, object_iKSorted, plan_Msg[i], planINFO[i])`
        - 调用 Action 服务 `\ExecutionMotionAction`
            - Goal输入：`executenMotion.goal(type_A, type_B(nan))`
                - `executeMotion.goal.type_A(header[A], action_INFO[A], action_COMP[A], execute_status[A])`
            - Feedback输出：`executenMotion.feedback(type_A, type_B(nan))`
                - `executeMotion.feedback.type_A(header[A], action_INFO[A], action_COMP[A], execute_status[A])`
            - Result输出：`executeMotion.result(type_A, type_B(nan))`
                - `executeMotion.result.type_A(header[A], action_INFO[A], action_COMP[A], execute_status[A])`
        - 提取result信息，对所有 zone 中出现的规划或执行失败的点从当前 work zone提出来，全部放在 `workZone.doubleCheck()`
3. 检查当前机械臂状态：
    - 确认机械臂都处于Ready状态 && `workZone.shared()` 点执行完成
    - 清零 `workZone.LR_cache()` && `workZone.shared_cache()`
    - 反馈 `workZone.doubleCheck()`
    - 完成 stage

#### **工作逻辑 2**：`stage_armsAllocation.armDual()`
1. 输入：
    - `workZone.left()` and `workZone.right()` 
    - 机器人状态
2. 执行抓放规划：
    - 左臂和右臂同线程进行
    - 获取 `workZone.left()`，`workZone.right()`
    - 遍历全部抓取点，需完成单轮抓放后再继续：
        - 按最小到最大 `Cost_IK`（必要时再结合 `traj_distance/plan_time`）顺序，选出 `object_id[i]`的末端进行规划
        - 调用 Action 服务 `\PlanMotionAction`
            - Goal输入：`planMotion.goal(header, action_INFO, action_COMP, plan_target[i])`
                - `planINFO<op_id, traj_id>`来自 stage 1 `action_COMP.stage == ini` 输出
                    - 必须在 `plan_target` 中携带 `related_planINFO<related_op_id, related_traj_id>`，其值等于被引用 grasp 的 `planINFO<op_id, traj_id>`
                - `action_COMP.arm == DUAL`
                - Sub Goal 1: `action_COMP.stage == evaluate` && `action_COMP.type == grasp` 
                - Sub Goal 2: `action_COMP.stage == evaluate` && `action_COMP.type == place`
            - Feedback输出：`planMotion.feedback(header, action_INFO, action_COMP, plan_Msg)`
            - Result输出：`planMotion.result(header, action_INFO, object_iKSorted, plan_Msg[i], planINFO[i])`
        - 调用 Action 服务 `\ExecutionMotionAction`
            - Goal输入：`executenMotion.goal(type_A, type_B)`
                - `executeMotion.goal.type_A(header[A], action_INFO[A], action_COMP[A], execute_status[A])`
                - `executeMotion.goal.type_B(header[B], action_INFO[B], action_COMP[B], execute_status[B])`
            - Feedback输出：`executenMotion.feedback(type_A, type_B)`
                - `executeMotion.feedback.type_A(header[A], action_INFO[A], action_COMP[A], execute_status[A])`
                - `executeMotion.feedback.type_B(header[B], action_INFO[B], action_COMP[B], execute_status[B])`
            - Result输出：`executeMotion.result(type_A, type_B)`
                - `executeMotion.result.type_A(header[A], action_INFO[A], action_COMP[A], execute_status[A])`
                - `executeMotion.result.type_B(header[B], action_INFO[B], action_COMP[B], execute_status[B])`
        - 提取result信息，对所有 zone 中出现的规划或执行失败的点从当前 work zone提出来，全部放在 `workZone.doubleCheck()`
3. 检查当前状态：
    - 确认机械臂都处于Ready状态 && `workZone.left()`和`workZone.right()`点执行完成
    - 反馈 `workZone.doubleCheck()`
    - 完成 stage

### **C.3 Stage 3: 双臂回到指定位置** `stage_armReset()`

##### **目标**：**左臂 & 右臂** 回到GP State姿态
##### **要求**：完成 Stage 后，**左臂 & 右臂** 回到指定状态

**工作流程**
1. 检查当前机械臂状态，确认机械臂都处于Ready状态 && `workZone.left()`和`workZone.right()`点执行完成
2. 等待/确认上一条 `\ExecutionMotionAction` 已结束（通过 action 的 result/最终 `execute_status` 判定）
3. Task 直接调用 **低层轨迹执行层 Controlros** 的 `\Back2GP_State` Service
4. reset 的反馈由 Controlros 通过 service response 直接回给 Task（跳过 Executor）
4. 完成 stage

## D. 模块定义

### D.1 `grasp_Module`: 执行抓取，暂无，预留位置

### D.2 `place_Module`：执行放置，暂无，预留位置

### D.3 `grasp_place_Module(armNUM)`: 执行抓取和放置

#### **基本逻辑**
1. 每个 Stage 包含单独的逻辑
2. 无论是左臂还是右臂，只有完成一次 action，才能执行下一个 action
3. 只有当前 Stage 完成后，检查通过后才能进入下一个 Stage
5. 不同 Stage 调用 Action 服务模块去实现

#### **Stage 切换逻辑**
激活GRASP_PLACE模块后，按顺序执行：
- Stage 1: `stage_pointsAllocation()`，抓取和放置点分配
- Stage 2: `stage_armsAllocation(armNUM)`, 双臂作业
    - 根据 `armNUM` 判断是单臂或者双臂执行，从而分配不同的 Sub stage 进行作业
- Stage 3: `stage_armReset()`, 完成全部任务，双臂回到GP State


## E. 一些不需要实现的逻辑
1. `workZone.doubleCheck()` 求解、规划失败的点的处理
