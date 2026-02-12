# 高层-智能决策层 Interface 框架

**Version**: V 1.2

**Type**: python, `g1_strategy_interface.py`

# 0. 数据和结构体定义

> 说明：本章节用于定义 **Interface 侧产出并交付给 Task** 的数据体。
> Interface 不参与 `stage_id/op_id` 链路；`stage_id` 由 Task 维护，`op_id` 由 Executor 生成。

### **0.1 基础字段类型（建议）**

- `scene_id`: `int`（场景版本号）
- `object_id`: `int`
- `class<name, type>`: `str`, 物体名字，物体种类
- `confidence`: `float64`
- `header`: `std_msgs/msg/Header`
    - uint32 seq          # 序列号
    - time stamp          # 时间戳 (Timestamp)：用于TF变换的时间同步
    - string frame_id     # 参考坐标系：数据是相对于哪个坐标系描述的，这里我们是torso link
- `graspPose_stamped[]`: 
    - 引用ROS2标准定义，`geometry_msgs/Pose pose[]`
        - geometry_msgs/Point position[]
            - float64 x
            - float64 y
            - float64 z
        - geometry_msgs/Quaternion orientation[]
            - float64 x
            - float64 y
            - float64 z
            - float64 w
- `grasp_COMP[]`: 
    - float64, confidence

- `placePose_stamped[]`: 
    - 引用ROS2标准定义，`geometry_msgs/Pose pose[]`
        - geometry_msgs/Point position[]
            - float64 x
            - float64 y
            - float64 z
        - geometry_msgs/Quaternion orientation[]
            - float64 x
            - float64 y
            - float64 z
            - float64 w
`place_COMP[]`: 
    - float64, confidence

### **0.2 Interface 输出：抓取候选点 `grasp_Target[]`**

- `grasp_Target[]<header[], object_INFO[], grasp_pose[]>`:
    - `header[]`: `std_msgs/msg/Header`
    - `object_INFO[]<object_id, class>`: 物体id、物体类别
        - `class<name, type>`
    - `grasp_pose[]<graspPose_stamped, grasp_COMP>`: 物体目标位姿 & 多维数组
        - `grasp_COMP`: 包含 confidence

### **0.3 Interface 输出：放置目标 `place_Target[]`**

- `place_Target[]<header[], object_INFO[], place_pose[]>`:
    - `header[]`: `std_msgs/msg/Header`
    - `object_INFO[]<object_id, class>`: 物体id、物体类别
        - `class<name, type>`
    - `place_pose[]<placePose_stamped, place_COMP>`: 物体目标位姿 & 多维数组
        - `place_COMP`: 包含 confidence, 如果没有就为空

### **0.4 Interface→Task 输出数据体 `interface_output(header, scene_id, task_Type, armNUM, grasp_Target[], place_Target[])`**

- `header`: 标准 ROS Header，含时间戳 Stamp 与坐标系 frame_id
    - `std_msgs/Header header`
    - 坐标系为 `torso_link` （与 MoveIt/Task/Executor 一致）
- `int32 scene_id`: 场景版本号，每次“物体列表/放置点定义”发生变化时递增
- `string task_Type`: GRASP / PLACE / GRASP_PLACE
- `string armNUM`: ONE / MULTI
- `grasp_Target[]<object_INFO, grasp_pose>`
- `place_Target[]<object_INFO, place_pose>`

### **0.5 约束（必须满足）**

- **坐标系一致性**：`grasp_target.pose_stamped.header.frame_id` 与 `place_target.pose_stamped.header.frame_id` 必须一致
- **scene_id 一致性**：同一批次输出内所有目标共享同一个 `scene_id`
- **object_id 稳定性**：在同一 `scene_id` 生命周期内，`object_id` 必须稳定不变


# 1. 接口定义

### Action 接口定义

### A `\StrategyTaskAction` （Interface - Task）

### `\StrategyTaskAction_Client_` （Interface - Task）

- GOAL: `StrategyTaskAction_Client_.goal(header, scene_id, task_Type, armNUM, grasp_Target[], place_Target[])` 

### `\StrategyTaskAction_Server_` （Task - Interface）
- Feedback：`StrategyTaskAction_Server_.feedback(header, action_INFO, action_COMP, task_Module, task_Status)`
- Result: `StrategyTaskAction_Server_.feedback(header, action_INFO, action_COMP, task_Module, task_Status)`

### Service 接口定义

### Topic 接口定义

### **A.`\yolo_grasp_pose_sub` （YOLO-Node Topic Publisher -> Interface Topic Subscriber）

**定义**： `\yolo_grasp_pose_sub`: 
1. `\yolo_grasp_pose` 输出如下：
    - 消息格式案例：
        - int32 object_id
        - class[]: 
            - string name # 必须有
            - string type # 必须有
        - std_msgs/Header header[]
            - uint32 seq          # 序列号
            - time stamp          # 时间戳 (Timestamp)：用于TF变换的时间同步
            - string frame_id     # 参考坐标系：数据是相对于哪个坐标系描述的，这里我们是torso link
        - geometry_msgs/Pose pose[]
            - geometry_msgs/Point position[]
                - float64 x
                - float64 y
                - float64 z
            - geometry_msgs/Quaternion orientation[]
                - float64 x
                - float64 y
                - float64 z
                - float64 w
        - float64 /confidence
2. `yolo_grasp_pose_sub` 接收信息，存放在 `yolo_grasp_pose[]`
    - 格式与topic 发布的格式相同


# 2. 模块、语义、函数的定义

## A. 核心函数

### A.1 `pointAssigned()`

- 输入：`yolo_grasp_pose[]`，`placeSpots.yaml`
- 将抓取点信息按顺序输入 `grasp_Target[]`
    - `grasp_Target[]` 里面的点必须按 `confidence` 降序
- 将放置点信息输入 `place_Target[]`:
    - `placeSpots.yaml` 格式和 `yolo_grasp_pose[]`格式一样
    - 检查 `placeSpots.yaml` 里面的 `class.type` 是否和 `yolo_grasp_pose[]` 里面的对应： 
        - 如果 `\placeSpots.yaml -> class.type == \yolo_grasp_pose.yaml -> class.type`：
            - 将下面信息放入到`place_Target[]`：
                - `\yolo_grasp_pose`: `object_id`, `class[]` -> `object_INFO`
                - `\placeSpots.yaml`: `header[]` -> `header[]`
                - `\placeSpots.yaml`: `pose[]` -> `placePose_stamped`
        - 一直遍历完 `yolo_grasp_pose[]` 
            - 中间会出现 `place_Target[i]` 与 `place_Target[j]`, `place_Target[k]` 只是header、object_id 和 name不同，其他一样，这是正常的。理论来说，`place_Target[]` 和 `grasp_Target[]` 的 size 应该是一样的
- 输出：`grasp_Target[]`, `place_Target[]`


### B.1 模块 `set_mode(string mode)`
1. 提示手动输入： `Mode INFO: Please enter your mode (AUTO/MANUAL)`
    - 手动输入 `string mode` == `AUTO` / `MANUAL`：
2. 触发 `AUTO` / `MANUAL`
    - `AUTO` 模式下自动触发：
        - 询问 `armNUM`, 需要手动输入
            - `AUTO Mode INFO: Please enter your arm number (ONE/MULTI)`
        - 询问 `task_Type`, 如果没有默认 `GRASP_PLACE`
            - `AUTO Mode INFO: Please enter your task type (GRASP/PLACE/GRASP_PLACE)`
            - 如果是 `GRASP` or `PLACE`, 返回 `AUTO Mode INFO: Failed. We will do "GRASP_PLACE"`
        - 调用 `pointAssigned()`，得到`grasp_Target[]`, `place_Target[]`
            - `AUTO Mode INFO: Start to assign points`
        - 递增 `scene_id` （当“物体集合/物体位姿/放置点定义”发生变化时才变化）
        - 调用 `\strategyTaskAction`
            - `AUTO Mode INFO: Start to execute task`
            - 发布 GOAL: `StrategyTaskAction_Client_.goal(header, scene_id, task_Type, armNUM, grasp_Target[], place_Target[])` 
            - 输出 RESULT： `StrategyTaskAction_Server_.feedback(header, action_INFO, action_COMP, task_Module, task_Status)`
    - `MANUAL` 模式下自动触发：
        - 询问 `armNUM`, 需要手动输入, 如果没有默认 `ONE`
            - `MANUAL Mode INFO: Please enter your arm number (ONE/MULTI)`
        - 询问 `task_Type`, 如果没有默认 `GRASP_PLACE`
            - `MANUAL Mode INFO: Please enter your task type (GRASP/PLACE/GRASP_PLACE)`
        - 询问抓取点 `PoseStamped`：手动输入抓取点, 如果没有就终止流程
            - `MANUAL Mode INFO: Please enter grasp points`
        - 调用 `pointAssigned()`，得到`grasp_Target[]`, `place_Target[]`
            - `MANUAL Mode INFO: Start to assign points`
        - 递增 `scene_id` （当“物体集合/物体位姿/放置点定义”发生变化时才变化）
        - 调用 `\strategyTaskAction`
            - `MANUAL Mode INFO: Start to execute task`
            - 发布 GOAL: `StrategyTaskAction_Client_.goal(header, scene_id, task_Type, armNUM, grasp_Target[], place_Target[])` 
            - 输出 RESULT： `StrategyTaskAction_Server_.feedback(header, action_INFO, action_COMP, task_Module, task_Status)`
3. 输出： `string ' Task Competed'`