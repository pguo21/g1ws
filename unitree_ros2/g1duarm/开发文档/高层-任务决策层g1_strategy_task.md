# 高层-任务决策层 Task 框架

**Version**: V 1.6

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

- `type`: `GRASP` / `PLACE` / `BOTH`
    - 关于目前是执行的抓取/放置/抓取然后放置的任务
- `stage`: `INIT` / `EVALUATE` / `EXECUTE`
    - 关于目前是在规划阶段（INIT / EVALUATE）还是执行阶段 （EXECUTE）
- `arm`: `LEFT` / `RIGHT` / `DUAL`
    - 关于目前是只用一条手臂（LEFT/RIGHT）还是同时用两条手臂（DUAL）

### **0.3 `action_INFO<scene_id, stage_id, op_id>`**

- `stage_id`: 当前 Stage 的编号（由 Task 维护，并在 Task↔Executor 通信中携带）
- `op_id`: Executor 为“本次 Action 调用”生成的请求编号（Task 不生成，只接收并用于引用回填）
    - Task 发送请求时：`op_id` 可为空/忽略
    - Task 接收响应后：必须保存 `op_id`，用于形成 `planINFO`
- `scene_id`: 更上层系统传入的场景版本号（例如视觉/上层模块刷新物体列表时递增）

### **0.4 `planINFO<op_id, traj_id>`**

- **目标**：用于唯一索引一条已缓存轨迹（Task 仅保存索引，轨迹数据留在 Executor 内部缓存/数据库）
- `op_id`: 来自 Executor 为本次规划调用生成的 `action_INFO.op_id`
- `traj_id`: 来自该次规划输出中 `traj_Holder` 里的轨迹编号（**op_id 作用域内唯一**）


### **0.5 `execute_Status<object_INFO, timeUSE, string>` ExecuteMotion 反馈轨迹执行情况

- `object_INFO<object_id, class>`: 物体id、物体类别
    - `class<name, type>`
- `timeUSE`： 轨迹开始执行了多久，second
- `string`: 反馈的信息 INFO

### **0.6 `grasp_Target[]<header[], object_INFO[], grasp_pose[]>`: 来自高层智能决策层 Interface, 需要抓取的物体list

- `header[]`: `std_msgs/msg/Header`
- `object_INFO[]<object_id, class>`: 物体id、物体类别
    - `class<name, type>`
- `grasp_pose[]<graspPose_stamped, grasp_COMP>`: 物体目标位姿 & 多维数组
    - `grasp_COMP`: 包含 confidence

### **0.7 `place_Target[]<header[], object_INFO[], place_pose[]>` E来自高层智能决策层 Interface, 需要放置的物体list

- `header[]`: `std_msgs/msg/Header`
- `object_INFO[]<object_id, class>`: 物体id、物体类别
    - `class<name, type>`
- `place_pose[]<placePose_stamped, place_COMP>`: 物体目标位姿 & 多维数组
    - `place_COMP`: 包含 confidence, 如果没有就为空

### **0.8 `task_Module` E来自高层智能决策层 Interface, 需要放置的物体list

- `string task_Type == GRASP` -> `task_Module == grasp_Module`
- `string task_Type == PLACE` -> `task_Module == grasp_Module`
- `string task_Type == GRASP_PLACE` -> `task_Module == grasp_place_Module`

### **0.9 `task_Status<process_Time, object_Completed, objects_Total, status_msg>` E来自高层智能决策层 Interface, 需要放置的物体list

- `process_Time`: 处理的时间
- `object_Completed`: 完成放置的物体
- `objects_Total`: 一共有多少个物体
- `string status_msg`: "Working...."


# 1. 接口定义

### Action 接口定义

### A `\StrategyTaskAction` （Interface - Task）

### `\StrategyTaskAction_Client_` （Interface - Task）

#### Goal 输入：`StrategyTaskAction_Client_.goal(header, scene_id, task_Type, armNUM, grasp_Target[], place_Target[])` 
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
    - `GraspTarget.msg -> grasp_Target[]<header[], object_INFO[], grasp_pose[]>`
    - `PlaceTarget.msg -> place_Target[]<header[], object_INFO[], place_pose[]>`

### `\StrategyTaskAction_Server_` （Task - Interface）

#### Feedback 输出：`StrategyTaskAction_Server_.feedback(header, action_INFO, action_COMP, task_Module, task_Status)`
1. **定义**：Task → Interface
    - 向 **高层智能决策层 Interface** 发送当前 Goal 执行状态
2. **执行模块**：`task_Module`
3. **任务状态**：`task_Status`
4. **接口具体定义**：
    - `header`: 标准 ROS Header，含时间戳 Stamp 与坐标系 frame_id
    - `action_INFO<scene_id, stage_id, op_id>`
    - `action_COMP<type, stage, arm>`
    - `string task_Module`: `grasp_Module`/`place_Module`/`grasp_place_Module`
    - `task_Status<process_Time, object_Completed, objects_Total, status_msg>`

#### Result 输出：`StrategyTaskAction_Server_.result(header, action_INFO, action_COMP, task_Module, task_Status)`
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

### **B. `\PlanMotionAction`**（Task - Executor）

#### `\PlanMotionAction_Client_`（Task - Executor）

- GOAL: `PlanMotionAction_Client_.goal(header, action_INFO, action_COMP, plan_target[])`

#### `\PlanMotionAction_Service_`（Executor - Task）

- Feedback：`PlanMotionAction_Service_.feedback(header, action_INFO, action_COMP, plan_Msg)`
- Result: `PlanMotionAction_Service_.result(header, action_INFO, object_iKSorted, plan_Msg[i], planINFO[i])`


#### C.`\ExecutionMotionAction`（Task - Executor）

#### `\ExecutionMotionAction_Client_`（Task - Executor）

- GOAL：`ExecuteMotionAction_Client_.goal(type_A, type_B)`
    - > 输入 1:
        - `ExecutionMotionAction_Client_.goal.type_A(header[A], planINFO[A]])`
        - `ExecutionMotionAction_Client_.goal.type_B(nan, nan)`
    - > 输入 2: 
        - `ExecutionMotionAction_Client_.goal.type_A(header[A], planINFO[A]])`
        - `ExecutionMotionAction_Client_.goal.type_B(header[B], planINFO[B]])`

#### `\ExecutionMotionAction_Service_`（Executor - Task）

- Feedback：`ExecutionMotionAction_Service_.feedback(type_A, type_B)`
    - > 输出 1:
        - `ExecutionMotionAction_Service_.feedback.type_A(header[A], action_INFO[A], action_COMP[A], execute_Status[A])`
        - `ExecutionMotionAction_Service_.feedback.type_B(nan, nan)`
    - > 输出 2: 
        - `ExecutionMotionAction_Service_.feedback.type_A(header[A], action_INFO[A], action_COMP[A], execute_status[A])`
        - `ExecutionMotionAction_Service_.feedback.type_B(header[B], action_INFO[B], action_COMP[B], execute_status[B])`

- Result: `ExecutionMotionAction_Service_.result(type_A, type_B)`
    - > 输出 1:
        - `ExecutionMotionAction_Service_.result.type_A(header[A], execute_Msg[A])`
        - `ExecutionMotionAction_Service_.result.type_B(nan, nan)`
    - > 输出 2: 
        - `ExecutionMotionAction_Service_.result.type_A(header[A], execute_Msg[A])`
        - `ExecutionMotionAction_Service_.result.type_B(header[B], execute_Msg[B])`


## Action 接口逻辑

### **1. `\StrategyTaskAction`**
1. 输入 Goal `StrategyTaskAction_Client_.goal`
2. 获取 Goal 的 `task_Type`，判断：
    - `task_Type == GRASP` -> 调用 `task_Module.grasp_Module`
    - `task_Type == PLACE` -> 调用 `task_Module.place_Module`
    - `task_Type == GRASP_PLACE` -> 调用 `task_Module.grasp_place_Module`
        - 调用 `stage_armAllocation()`
        - 调用 `stage_armReset(Back2GP_State)`
        - 调用 `stage_armDual()`
        - 调用 `stage_armReset(Back2GP_State)`
3. 执行过程中，反馈 `StrategyTaskAction_Server_.feedback` 给 **高层智能决策层 Interface**
    - **低层轨迹规划层 Executor** 收到 `ExecutionMotionAction_Service_.result(type_A, type_B)`
        - 检查 `workZone.left() and workZone.left()` or `workZone.shared()`
        - 反馈 `object_Total` and `object_Completed`
    - `string status_msg`: "Working...."
4. 输出 Result `StrategyTaskAction_Server_.result` 给 **高层智能决策层 Interface**
    - `string status_msg`: "Completed" or "Error:..."

#### ROS2 Service 接口定义

- **回到 GP State状态**：`\Back2GP_State`

# 2. 模块、函数的定义

## A. 关键变量定义

### **A.1 抓取放置变量：`glist[](Target[], Offset[])` 和 `plist[](Target[], Offset[])`**

#### `glist.Target[](gTi[], gTSys[], gTall[])`：
- `glist.Target.gTi[]`: 最初的抓取list
    - `header[]`: `std_msgs/msg/Header`
    - `object_INFO[]<object_id, class>`: 物体id、物体类别
        - `class<name, type>`
    - `grasp_pose[]<graspPose_stamped, grasp_COMP>`: 物体目标位姿 & 多维数组
        - `grasp_COMP`: 包含 confidence

- `glist.Target.gTSys[]`: Pose对称后的抓取list（包含物体id等相关参数）
    - `header[]`: `std_msgs/msg/Header`
    - `object_INFO[]<object_id, class>`
        - `class<name, type>`
    - `grasp_pose[]<graspPose_stamped_Sys, grasp_COMP>`
        - `grasp_COMP`: 包含 confidence

- `glist.Target.gTall[]`: 抓取点融合, 排列如下：
    - `header[i]`: `std_msgs/msg/Header`
    - `object_INFO[i]<object_id, class>`
        - `class<name, type>`
    - `grasp_pose[i]<graspPose_stamped, grasp_COMP>`
    - `grasp_pose[i]<graspPose_stamped_Sys, grasp_COMP>`

#### `glist.Offset[](gOi[], gOSys[], gOall[])`：
- `glist.Offset.gOi[]`: offset 后的抓取list（包含物体id等相关参数）
    - `header[]`: `std_msgs/msg/Header`
    - `object_INFO[]<object_id, class>`
        - `class<name, type>`
    - `grasp_pose[]<graspPose_stamped_offset, grasp_COMP>`
        - `grasp_COMP`: 包含 confidence

- `glist.Offset.gOSys[]`: offset 后的对称抓取list（包含物体id等相关参数）
    - `header[]`: `std_msgs/msg/Header`
    - `object_INFO[]<object_id, class>`
        - `class<name, type>`
    - `grasp_pose[]<graspPose_stamped_offset_Sys, grasp_COMP>`
        - `grasp_COMP`: 包含 confidence

- `glist.Offset.gOall[]`: offset 后的抓取点融合, 排列如下：
    - `header[i]`: `std_msgs/msg/Header`
    - `object_INFO[i]<object_id, class>`: 物体id、物体类别
        - `class<name, type>`
    - `grasp_pose[i]<graspPose_stamped_offset, grasp_COMP>`
    - `grasp_pose[i]<graspPose_stamped_offset_Sys, grasp_COMP>`

#### `plist.Target[]`： 最初的放置list（包含物体id等相关参数）
- `header[]`: `std_msgs/msg/Header`
- `object_INFO[]<object_id, class>`
    - `class<name, type>`
- `place_pose[]<placePose_stamped, grasp_COMP>`
    - `place_COMP`: 包含 confidence

#### `plist.Offset[]`： offset后的放置list（包含物体id等相关参数）
- `header[]`: `std_msgs/msg/Header`
- `object_INFO[]<object_id, class>`
    - `class<name, type>`
- `place_pose[]<placePose_stamped_offset, grasp_COMP>`
    - `place_COMP`: 包含 confidence

#### `h_offset[]`： offset 参数
- `h_offset[]<grasp, place>`
    - float grasp # 默认10mm
    - float place # 默认10mm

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
- 输入：`glist.Target.gTi[]`, `glist.Target.gTSys[]`
- 根据每个物体原始 Pose，生成orientation 180°对称Pose
    - 提取 `glist.Target.gTi[]` 的数据 `graspPose_stamped`
    - 用 **四元数转换函数** 执行orientation转换对称
        - 对称在物体的坐标系里做: 基于当前末端执行器的 Z 轴进行自旋
        - sysmetric pose 的 confidence 继承原来的pose
        - Sample Code
            >def listSys(xxx) -> list[glist.Target.gTi[i]]:
                """
                生成包含原始姿态和对称姿态的列表。
                假设对称轴为 Local Z 轴 (通常是抓取进给方向或物体的主轴)。
                """
                results = []

                # 1. 添加原始 Pose
                results.append(original_pose_stamped)
                
                # 2. 提取原始四元数 (Extraction)
                # ROS 消息格式: x, y, z, w
                q_orig = [
                    original_pose_stamped.pose.orientation.x,
                    original_pose_stamped.pose.orientation.y,
                    original_pose_stamped.pose.orientation.z,
                    original_pose_stamped.pose.orientation.w
                ]
                
                # 3. 定义旋转四元数 (Rotation Definition)
                # 绕 Z 轴旋转 180 度 (Z-axis 180 degree rotation)
                # 欧拉角 (0, 0, 180) -> 四元数 [0, 0, 1, 0] (假设规范化)
                # 使用 Scipy 计算以保证精度
                r_orig = R.from_quat(q_orig)
                r_180_z = R.from_euler('z', 180, degrees=True)
                
                # 4. 执行变换 (Transformation Execution)
                # 关键点：如果是"在物体坐标系内"或"相对于当前姿态"旋转，通常是 Local Rotation
                # Scipy 的乘法顺序：r_new = r_orig * r_rot (代表 Intrinsic/Local 旋转)
                r_new = r_orig * r_180_z 
                q_new = r_new.as_quat()
                
                ...

                return sym_pose[i]
        - 按`glist.Target.gTi[]`的排序，将`sym_pose[i]`一个个放在 `glist.Target.gTSys[]`  
- 输出：`glist.Target.gTSys[]`  

### **B.2 Offset函数:** `offsetPose[](glist, plist)`
- 输入：`glist[]`, `plist[]` 
- offset `glist.Target[]` 和 `plist.Target[]` 的 Pose，在目标位姿进行平移
    - 从 `glist.Target.gTi[]` 提取 graspPose_stamped
        - `h_offset.grasp`，计算grasp点的offset，存入`glist.Offset.gOi[]`
    - 从 `glist.Target.gTSys[]` 提取 graspPose_stamped_Sys
        - `h_offset.grasp`，计算grasp对称点的offset，存入`glist.Offset.gOSys[]`
    - 从 `plist.Target[]` 提取 placePose_stamped
        - `h_offset.place`，计算place点的offset，存入`plist.Offset.pOi[]`
-  输出:  `glist.Offset.gOi[]`, `glist.Offset.gOSys[]`, `plist.Offset.pOi[]`


### **B.3 双臂可达性:** `armManipulattion()`

### **B.4 Pose处理函数:** `handlePTS()`

#### **目标**：
- 根据 **高层智能决策层 Interface** 给的 `grasp_Target[]` 点按照 confidence 降序分配到 `glist.Target.gTi[]` 
- 根据 **高层智能决策层 Interface** 给的 `place_Target[]` 点按数组顺序（优先级从高到低）分配到 `plist.Target[]` 
- 对`glist.Target.gTi[]`里的点进行对称处理
- 对`glist.Target.gTi[]` 和 `plist.Target[]` 里的点进行 offset 处理

#### 工作逻辑
1. 输入：`grasp_Target[]<header[], object_INFO[], grasp_pose[]>` and `place_Target[]<header[], object_INFO[], place_pose[]>`
2. 按照 confidence，将`grasp_Target[]` 和 `place_Target[]` 分别降序分配：
    - `grasp_Target[]` -> `glist.Target.gTi[]`
    - `place_Target[]` 
        - 根据 **高层智能决策层 Interface** 要求，将`place_Target[]`里面的每个点加入需要放置的物体id
            - 例子：假如 `glist.Target.gTi()` 排列是<object 2, object 1, object 3> 且 <object 2, object 3> 在放置点 <P1>, <object 1> 在 <P2>，那么 <P1> 点需要包含 <object 2, object 3>的信息
        - 然后按`place_Target[]`的顺序分配到 `plist.Target[]` 
3. 对 `glist.Target.gTi()` 里的点进行对称处理:
    - 调用`listSys(graspPose_stamped[i])`，得到： `glist.Target.gTSys[]` 
4. 对 `glist.Target.gTi()` 和 `plist.Target[]` 里的点进行 offset 处理：
    - 调用 `offsetPose[](glist, plist)`, 得到：`glist.Offset.gOi[]`, `glist.Offset.gOSys[]`, `plist.Offset.pOi[]`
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
    - `plist()`：`plist.Target[]` && `plist.Offset[]`

### **B.5 Pose分配函数:** `assignedPTS()`

#### **目标**：
- 根据几何区域，分配 `glist()` 和 `plist()` 到 `workZone()`
- 检查 `workZone()`，每个zone里的 grasp 和 place list的点都应该在对应机械臂的工作范围
    - zone share里面是左右机械臂都是可以到达的状态

#### 工作逻辑
1. 输入：`glist()`，`plist()`
2. **硬约束：机器机身几何**：根据 **高层智能决策层 Interface**:
    - 检查`glist.Target.gTall()` 和 `plist.Target[]` 里面点，是否超出以下范围：
        - <$x_{min}$, $x_{max}$>
        - <$y_{min}$, $y_{max}$>
        - <$z_{min}$, $z_{max}$>
    - 超出范围的点则分别放到：`glist_outofBoundary` 和 `plist_outofBoundary`
        - 如果全部落入这个范围，报错
    - 消除 `glist.Offset.gOall()`、`plist.Offset[]` 中对应的物体id的点
    
2. **硬约束：抓放点分配**：根据 **高层智能决策层 Interface** 对 `Y_L` 和 `Y_R` 的定义
    - 在当前机器人torso link 下，检查`glist()` 和 `plist()` 里面点 position Y 的大小：
        - 如果 Y_L < Y，点放到`workZone.left()`
            - `glist.Target.gTall()` -> `glist_left.target()`
            - `glist.Offset.gOall()` -> `glist_left.offset()`
            - `plist.Target[]` -> `plist_left.target()`
            - `plist.Offset[]` -> `plist_left.offset()`
        - 如果 Y_L > Y > Y_R，点放到`workZone.shared()`
            - `glist.Target.gTall()` -> `glist_shared.target()`
            - `glist.Offset.gOall()` -> `glist_shared.offset()`
            - `plist.Target[]` -> `plist_shared.target()`
            - `plist.Offset[]` -> `plist_shared.offset()`
        - 如果 Y < Y_R，点放到`workZone.right()`
            - `glist.Target.gTall()` -> `glist_right.target()`
            - `glist.Offset.gOall()` -> `glist_right.offset()`
            - `plist.Target[]` -> `plist_right.target()`
            - `plist.Offset[]` -> `plist_right.offset()`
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

### **C.1 Stage 1: 抓放点分区** `stage_pointsAllocation(arm_num)`

##### **目标**：对当前 `grasp_Target[]`，`place_Target[]` 进行分区和 IK 可行性验证
##### **输入**：
- `grasp_Target[]`，`place_Target[]`
- `arm_num`: "ONE" (Single) 或 "MULTI" (Dual)
- 机器人状态

##### **输出**：
- 更新后的 `workZone.left()`、`workZone.right()`、`workZone.shared()`、`workZone.switch()`
- 求解失败的点移入 `workZone.outofBoundary()` (OOB)

> **Single (ONE) vs Dual (MULTI) 模式行为差异**
>
> | 特性 | **ONE (Single)** | **MULTI (Dual)** |
> | :--- | :--- | :--- |
> | **SHARED/SWITCH 处理** | IK 成功后，物体**移动到** LEFT 或 RIGHT Zone | IK 成功后，物体**保留在** SHARED 或 SWITCH Zone，并记录 `assigned_arm` |
> | **Stage 2 输入状态** | SHARED/SWITCH Zone **为空** (全部分配或 OOB) | SHARED/SWITCH Zone **非空** (包含待执行任务) |

#### **工作逻辑**：

1. **场景初始化与状态检查**
    - 订阅 `\Arm_States_Sub`，确认双臂处于 Ready 状态。
    - 检查输入点数据的完整性（Confidence, Pose 等）。
    - 调用 `handlePTS()` 和 `assignedPTS()` 进行初步几何分区（基于位置分配到 L/R/S/SW）。

2. **分区 IK 求解与重分配（Step-by-Step）**
    - **IK 尝试原则**：LEFT Zone 用左臂，RIGHT Zone 用右臂。SHARED/SWITCH 两臂都试。
    - **Step 1: 处理 LEFT Zone**
        - 对 `workZone.left()` 中每个点调用 `\PlanMotionAction` (Init, LEFT Arm)。
        - **成功**：保留在 LEFT Zone。
        - **失败**：移动到 **SWITCH Zone** 待进一步尝试, 标记只能右臂执行
    - **Step 2: 处理 RIGHT Zone**
        - 对 `workZone.right()` 中每个点调用 `\PlanMotionAction` (Init, RIGHT Arm)。
        - **成功**：保留在 RIGHT Zone。
        - **失败**：移动到 **SWITCH Zone** 待进一步尝试，标记只能左臂执行
    - **Step 3: 处理 SHARED Zone**
        - 对 `workZone.shared()` 中每个点，分别尝试 LEFT 和 RIGHT Arm IK。
        - **决策逻辑**：
            - 若两臂均成功：选 Cost 较低的臂。
            - 若仅一臂成功：选成功的臂。
            - 若均失败：移动到 **OUT_OF_BOUNDARY (OOB)**。
        - **结果分配**：
            - **ONE 模式**：将成功物体**移动到**对应的 LEFT 或 RIGHT Zone。
            - **MULTI 模式**：将成功物体**保留在** SHARED Zone，并记录 `assigned_arm`。
    - **Step 4: 处理 SWITCH Zone** (包含初始分配的 SW 点及 Step 1/2 失败点)
        - 对 `workZone.switch()` 中每个点，分别尝试 LEFT 和 RIGHT Arm IK。
        - **决策逻辑**：
            - 同 SHARED Zone（优先 Cost 低，或唯一可行解）。
            - 均失败：移动到 **OUT_OF_BOUNDARY (OOB)**。
        - **结果分配**：
            - **ONE 模式**：将成功物体**移动到**对应的 LEFT 或 RIGHT Zone。
            - **MULTI 模式**：将成功物体**保留在** SWITCH Zone，并记录 `assigned_arm`。

3. **结果检查与闭环验证**
    - 统计各 Zone 物体数量。
    - **闭环检查**：
        - 若模式为 **ONE**，检查 `workZone.shared()` 和 `workZone.switch()` 是否为空。若非空，视为逻辑异常，强制移入 OOB 并报警。
    - 将所有步骤中被判定为 OOB 的点，统一归档到 `workZone.outofBoundary()`。
    - 输出最终 Zone 状态，完成 Stage。


### **C.2 Stage 2: 双臂执行作业** `stage_armsAllocation(armNum)`

##### **目标**：执行各 work zone 中的抓放任务
##### **输入**：
- `armNum`: "ONE" 或 "MULTI" (与 Stage 1 一致)
- 经过 Stage 1 处理后的 WorkZones
##### **输出**：
- 执行结果反馈
- 失败任务移入 `workZone.doubleCheck()`

#### **工作逻辑 1：Single 模式 (`armNum == "ONE"`)**

> **特点**：完全串行执行，输入仅包含 LEFT 和 RIGHT Zone (SHARED/SWITCH 已在 Stage 1 清空)。

1. **输入完整性验证**
    - 检查 `workZone.shared()` 和 `workZone.switch()` 是否为空。
    - 异常处理：若非空，将残留点全部移入 `workZone.doubleCheck()`，防止阻塞流程。

2. **执行流程 (串行: L -> R)**
    - **Phase 1: 执行 LEFT Zone 任务**
        - 获取 `workZone.left()`，按 Cost 排序。
        - **循环遍历**：
            - 规划：调用 `\PlanMotionAction` (Evaluate, LEFT Arm)。
            - 执行：调用 `\ExecutionMotionAction` (LEFT Arm)。
            - **分支**：
                - 成功：移出 Queue。
                - 失败：移入 `workZone.doubleCheck()`。
    - **Phase 2: 执行 RIGHT Zone 任务**
        - 获取 `workZone.right()`，按 Cost 排序。
        - **循环遍历**：
            - 规划：调用 `\PlanMotionAction` (Evaluate, RIGHT Arm)。
            - 执行：调用 `\ExecutionMotionAction` (RIGHT Arm)。
            - **分支**：
                - 成功：移出 Queue。
                - 失败：移入 `workZone.doubleCheck()`。

3. **最终状态确认**
    - 确认 LEFT/RIGHT Zone 均为空。
    - 报告 doubleCheck 中的失败任务数量。


#### **工作逻辑 2：Dual 模式 (`armNum == "MULTI"`)**

> **特点**：两阶段混合执行。
> - Phase 1: 双臂同步并行处理 L/R Zone (高效)。
> - Phase 2: 单臂轮询串行处理 SHARED/SWITCH Zone (避障)。

1. **Phase 1: 双臂同步执行 (LEFT & RIGHT Zone)**
    - **输入**：`workZone.left()` 和 `workZone.right()`。
    - **循环条件**：`while (!left_queue.empty() || !right_queue.empty())`
        - 取出 Left 和 Right 队首物体（若某一列空，则该侧为 None）。
        - **规划**：调用 `\PlanMotionAction` (Evaluate, DUAL)。
            - 若单侧为 None，Action 参数对应部分填 NaN/Empty。
        - **执行**：调用 `\ExecutionMotionAction` (DUAL)。
            - 若 Dual 规划成功但执行中单侧报错，需具体处理（通常 Dual Action 是原子性的，或者返回双臂各自状态）。
        - **结果处理**：
            - 成功：从对应 Queue 移除。
            - 失败：将失败侧的物体移入 `workZone.doubleCheck()`，成功侧移除。
    - **结束态**：L & R Zone 均为空。

2. **Phase 2: 单臂串行执行 (SHARED -> SWITCH Zone)**
    - **输入**：`workZone.shared()` 和 `workZone.switch()`。
    - **Step 1: 处理 SHARED Zone**
        - 遍历 `workZone.shared()`。
        - 获取物体 `assigned_arm` (Stage 1 产出)。
        - **执行**：
            - 调用 `\PlanMotionAction` (Evaluate, assigned_arm)。
            - 调用 `\ExecutionMotionAction` (type_A=assigned_arm, type_B=NaN)。
            - 成功 -> 移除；失败 -> `workZone.doubleCheck()`。
    - **Step 2: 处理 SWITCH Zone**
        - 遍历 `workZone.switch()`。
        - 流程同上（按 assigned_arm 逐个执行）。

3. **最终状态确认**
    - 确认所有 Zone (L/R/S/SW) 均为空。
    - 生成执行报告（成功数 vs doubleCheck 数）。

**闭环与异常兜底**
- 任何 Action 调用超时或严重错误，直接将当前物体标记 Fail 并移入 doubleCheck，继续下一个，确保流程不卡死。


### **C.3 Stage 3: 双臂回到指定位置** `stage_armReset()`

##### **目标**：**左臂 & 右臂** 回到GP State姿态
##### **要求**：完成 Stage 后，**左臂 & 右臂** 回到指定状态

**工作流程**
1. 检查当前机械臂状态，确认机械臂都处于Ready状态 && `workZone.left()`和`workZone.right()`点执行完成
2. 等待/确认上一条 `\ExecutionMotionAction` 已结束（通过 action 的 result/最终 `execute_status` 判定）
3. Task 直接调用 **低层轨迹执行层 Controlros** 的 `\Back2GP_State` Service
4. reset 的反馈由 Controlros 通过 service response 直接回给 Task（跳过 Executor）
4. 完成 stage

### **C.4 Stage 4: Switch Zone 处理** `stage_switchZone()`

##### **目标**：处理跨区抓放任务（grasp 和 place 不在同一机械臂可达区域的物体）
##### **触发条件**：Stage 2 完成后，若 `workZone.switch()` 存在未处理的点，则激活 Stage 4
##### **要求**：完成 Stage 后，`workZone.switch()` 不存在任何遗留点

#### **背景说明**
Switch Zone 存放的是**跨区抓放**的物体：
- 物体的 **grasp point** 在一侧工作区（如 LEFT）
- 物体的 **place point** 在另一侧工作区（如 RIGHT）
- 这种情况下，需要用**对侧手臂**去执行抓取任务

例如：
- `long_scissors` (id=1): grasp 在 LEFT zone (Y=0.12)，place 在 RIGHT zone (Y=-0.1)
- 需要用 **RIGHT arm** 伸到 LEFT 区域抓取，然后放到 RIGHT 区域

#### **工作逻辑**
1. 输入：
    - `workZone.switch()`：包含需要跨区处理的 grasp 点
    - 机器人状态
    
2. **分配对侧手臂**：
    - 遍历 `workZone.switch()` 中的每个 grasp 点
    - 根据 grasp point 的**原始几何位置**确定分配：
        - grasp 在 LEFT 区域 (Y > Y_L) → 分配给 **RIGHT arm** 执行
        - grasp 在 RIGHT 区域 (Y < Y_R) → 分配给 **LEFT arm** 执行
    - 记录分配信息：`switch_assignment = {object_id: assigned_arm}`

3. **IK 验证**：
    - 调用 **底层轨迹规划层 Executor** 的 IK 求解
    - 对每个 switch zone 的点，验证对侧手臂能否到达 grasp 位置
    - Goal输入：`planMotion.goal(header, action_INFO, action_COMP, plan_target[i])`
        - `action_COMP.stage == init`
        - `action_COMP.arm == RIGHT`（对于原本在 LEFT 的 grasp）
        - `action_COMP.arm == LEFT`（对于原本在 RIGHT 的 grasp）
        - `action_COMP.type == grasp`
    - Result输出：获取 `q_sol`（关节解）和 IK 是否成功
    - 如果 IK 失败，将该点移到 `workZone.doubleCheck()`

4. **轨迹规划**（精细规划）：
    - 对 IK 验证通过的点，调用轨迹规划
    - 调用 Action 服务 `\PlanMotionAction`
        - Goal输入：`planMotion.goal(header, action_INFO, action_COMP, plan_target[i])`
            - `action_COMP.stage == evaluate`
            - `action_COMP.arm` = 分配的对侧手臂
            - Sub Goal 1: `action_COMP.type == grasp`（使用 free space + pilz planner）
            - Sub Goal 2: `action_COMP.type == place`
        - Feedback输出：`planMotion.feedback(header, action_INFO, action_COMP, plan_Msg)`
        - Result输出：`PlanMotionAction_Service_.result(header, action_INFO, object_iKSorted, plan_Msg[i], planINFO[i])`
    - 生成多段轨迹：
        - 轨迹段 1: 当前位置 → grasp offset 位置
        - 轨迹段 2: grasp offset → grasp target（接近）
        - 轨迹段 3: grasp target → grasp offset（抬起）
        - 轨迹段 4: grasp offset → place offset（移动）
        - 轨迹段 5: place offset → place target（放下）
        - 轨迹段 6: place target → place offset（撤离）

5. **执行轨迹**：
    - 调用 Action 服务 `\ExecutionMotionAction`
    - Goal输入：`ExecuteMotionAction_Client_.goal(type_A, type_B)`
        - 根据单臂或双臂模式：
            - 单臂：`type_A` 为执行臂，`type_B` 为 nan
            - 双臂：`type_A` 和 `type_B` 可同时执行不冲突的任务
    - Executor 负责：
        - 融合多段轨迹
        - 分段发布给 Controlros
        - 监控执行状态
    - Result输出：执行结果和状态
    - 提取 result 信息，规划或执行失败的点放到 `workZone.doubleCheck()`

6. 检查当前状态：
    - 确认 `workZone.switch()` 所有点处理完成
    - 反馈 `workZone.doubleCheck()`
    - 完成 stage

#### **注意事项**
1. **Stage 1 不处理 Switch Zone**：Stage 1 的 `init()` 只做几何分配和基础 IK 检查，不会为 switch zone 的点调用 IK
2. **Stage 4 是可选阶段**：只有当 `workZone.switch()` 非空时才执行
3. **执行顺序**：Stage 1 → Stage 2 → Stage 4（如果需要）→ Stage 3
4. **与 Stage 2 的区别**：
    - Stage 2：每个手臂处理自己工作区的点
    - Stage 4：用对侧手臂处理跨区的点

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
    - **注意**：Stage 1 的 `init()` 不处理 `workZone.switch()` 的点
- Stage 2: `stage_armsAllocation(armNUM)`, 双臂作业
    - 根据 `armNUM` 判断是单臂或者双臂执行，从而分配不同的 Sub stage 进行作业
    - 处理 `workZone.left()`、`workZone.right()` 和 `workZone.shared()`
- Stage 4: `stage_switchZone()`, Switch Zone 处理（**条件触发**）
    - **触发条件**：Stage 2 完成后，若 `workZone.switch()` 非空则执行
    - 用对侧手臂处理跨区抓放任务
    - **目前暂时不调用这个模块**
- Stage 3: `stage_armReset()`, 完成全部任务，双臂回到GP State

```
执行流程图：

Stage 1 ──→ Stage 2 ──→ [检查 switch zone] ──→ Stage 3
                              │
                              ↓ (如果非空)
                         Stage 4 ──→ Stage 3
```


## E. 一些不需要实现的逻辑
1. `workZone.doubleCheck()` 求解、规划失败的点的处理
