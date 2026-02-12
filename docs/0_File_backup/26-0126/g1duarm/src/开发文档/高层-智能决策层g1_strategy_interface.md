# 高层-智能决策层 Interface 框架

**Version**: V1.0
**Type**: python, `g1_strategy_interface.py`

# 0. 数据和结构体定义

> 说明：本章节用于定义 **Interface 侧产出并交付给 Task** 的数据体。
> Interface 不参与 `stage_id/op_id` 链路；`stage_id` 由 Task 维护，`op_id` 由 Executor 生成。

### **0.1 基础字段类型（建议）**

- `scene_id`: `int`（场景版本号）
- `object_id`: `int`
- `class<name, type>`: `str`, 物体名字，物体种类
- `confidence`: `float`（范围建议 `[0, 1]`）
- `header`: `std_msgs/msg/Header`
- `pose`: `geometry_msgs/msg/Pose`
- `pose_stamped`: `geometry_msgs/msg/PoseStamped`

### **0.2 Interface 输出：抓取候选点 `grasp_Target[]`**

- `grasp_Target[i]<object_INFO, grasp_pose, grasp_COMP>`:
    - `object_INFO<object_id, class>`: 物体id、物体类别
        - `class<name, type>`
    - `grasp_pose<pose, pose_stamped, grasp_COMP>`: 物体目标位姿 & 多维数组（必须包含 `header.frame_id`）
        - `grasp_COMP`: 包含 confidence

### **0.3 Interface 输出：放置目标 `Place_Target[]`**

- `place_Target[i]<object_INFO, place_pose, place_COMP>`:
    - `object_INFO<object_id, class>`: 物体id、物体类别
        - `class<name, type>`
    - `place_pose<pose, pose_stamped, place_COMP>`: 物体目标位姿 & 多维数组（必须包含 `header.frame_id`）
        - `place_COMP`: 包含 confidence, 如果没有就为空

### **0.4 Interface→Task 输出数据体 `interface_output(header, scene_id, task_Type, armNUM, grasp_Target[], place_Target[])`**

- `header`: 标准 ROS Header，含时间戳 Stamp 与坐标系 frame_id
    - `std_msgs/Header header`
    - 坐标系为 `torso_link` （与 MoveIt/Task/Executor 一致）
- `int32 scene_id`: 场景版本号，每次“物体列表/放置点定义”发生变化时递增
- `string task_Type`: GRASP / PLACE / GRASP_PLACE
- `string armNUM`: ONE / MULTI
- `grasp_Target[i]<object_INFO, grasp_pose, grasp_COMP>`
- `place_Target[i]<object_INFO, place_pose, place_COMP>`

### **0.5 约束（必须满足）**

- **坐标系一致性**：`grasp_target.pose_stamped.header.frame_id` 与 `place_target.pose_stamped.header.frame_id` 必须一致
- **scene_id 一致性**：同一批次输出内所有目标共享同一个 `scene_id`
- **object_id 稳定性**：在同一 `scene_id` 生命周期内，`object_id` 必须稳定不变


# 1. 接口定义

### Action 接口定义

### **A.`\strategyTaskAction_Service` （Interface - Task）

- GOAL: `strategyTaskAction.goal(header, scene_id, task_Type, armNUM, grasp_Target[], place_Target[])` 
- Feedback：`strategyTaskAction.feedback(header, action_INFO, action_COMP, task_Module, task_Status)`
- Result: `strategyTaskAction.feedback(header, action_INFO, action_COMP, task_Module, task_Status)`

### Service 接口定义

### Topic 接口定义

### **A.`\yolo_grasp_pose` （YOLO Node Topic - Interface）
1. 输入：`\geometry_msgs/msg/PoseStamped[]`
    - 消息格式如下：
        >object_id: {i}
        >class: {jiandao, ring}
        >header: {frame_id: 'torso_link'}
        >pose: {
            position: {x: 0.000, y: 0.000, z: 0.000}, 
            orientation: {x: 0.000, y: 0.000, z: 0.000, w: 0.000}
        }
        >confidence: {}
2. 逻辑：


# 2. 模块、语义、函数的定义

## A. 核心函数

### A.1 `pointAssigned()`

- 输入：视觉检测结果 + 放置策略
- 拿到消息后，将抓取点信息按顺序输入 `grasp_Target[]`
    - `grasp_target` 必须按 `confidence` 降序
- 从 yaml 文件拿到放置点 `placePoint[]<PoseStamped>`, 格式和抓取点类似
    - 将放置点信息按顺序输入 `place_Target[]`
    - 根据 `class.type` 找到 `grasp_Target[]` 对应的 `class.type`
        - 根据 `grasp_Target[]` 找出全部相同 `class.type` 但不同 `class.name` 的点
        - 将这些点的 `class.name` 放到 `place_Target[]` 里的 `class[]<name[i], type[j]>`
- 输出：`grasp_Target[]`, `place_Target[]`

### A.2 `update_scene_id()`

- 当“物体集合/物体位姿/放置点定义”发生变化时，递增 `scene_id`

### A.3 `dispatch_semantic_task(cmd)`

- `cmd`: `GRASP` / `PLACE` / `GRASP_PLACE`
- 行为：
    - 先生成并发布一次 `interface_output(header, scene_id, grasp_target, place_target)`
    - 再触发 Task 对应的语义入口

### B.1 模块 `set_mode(mode)`

- `mode`: `AUTO` / `MANUAL`
- `AUTO` 模式下自动触发：
    - 询问 `armNUM`, 需要手动输入
    - `task_Type == GRASP_PLACE`
    - `pointAssigned()`
    - 调用 `\strategyTaskAction_Service`
- `MANUAL` 模式下自动触发：
    - 询问 `armNUM`, 需要手动输入, 如果没有默认 `ONE`
    - 询问 `task_Type`, 如果没有默认 `GRASP_PLACE`
    - 询问抓取点 `PoseStamped`：手动输入抓取点, 如果没有就终止流程
    - `pointAssigned()`
    - 调用 `\strategyTaskAction_Service`