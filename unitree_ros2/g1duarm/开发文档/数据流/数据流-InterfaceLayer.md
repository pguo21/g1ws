### g1_strategy_interface.py 数据流说明文档
┌─────────────────────────────────────────────────────────────────────────────┐
│                         g1_strategy_interface.py 数据流                       │
└─────────────────────────────────────────────────────────────────────────────┘

════════════════════════════════════════════════════════════════════════════════
阶段 1: 初始化 (__init__)
════════════════════════════════════════════════════════════════════════════════

┌─────────────────┐     ┌──────────────────────┐     ┌────────────────────┐
│ placeSpots.yaml │────▶│ load_place_spots()   │────▶│ _place_spots_config │
│ (config 文件)    │     │ (point_assign.py)    │     │ List[Dict]         │
└─────────────────┘     └──────────────────────┘     └────────────────────┘

_place_spots_config 结构:
[{
    'name': 'zone_A',
    'type': 'box',           # 用于与 YOLO class.type 匹配
    'header': {'frame_id': 'torso_link'},
    'pose': {position, orientation},
    'confidence': 1.0
}, ...]

════════════════════════════════════════════════════════════════════════════════
阶段 2: YOLO 数据接收 (_yolo_callback)
════════════════════════════════════════════════════════════════════════════════

┌─────────────────┐     ┌─────────────────────┐     ┌────────────────────┐
│ /yolo_grasp_pose│────▶│ _yolo_callback()    │────▶│ _yolo_grasp_pose   │
│ (Topic Sub)     │     │ ROS msg → dict      │     │ List[Dict]         │
│ YoloGraspPose   │     │ (线程安全，_yolo_lock)│     │                    │
└─────────────────┘     └─────────────────────┘     └────────────────────┘

_yolo_grasp_pose 缓存结构 (每个元素):
{
    'object_id': 1,
    'name': 'cup',           # class.name
    'type': 'container',     # class.type
    'header': {'stamp': ..., 'frame_id': 'torso_link'},
    'pose_stamped': PoseStamped,   # geometry_msgs
    'confidence': 0.95
}

════════════════════════════════════════════════════════════════════════════════
阶段 3: 模式入口 (handle_set_mode)
════════════════════════════════════════════════════════════════════════════════

┌─────────────────┐     ┌─────────────────────┐     ┌────────────────────┐
│ CLI 输入        │────▶│ handle_set_mode()   │────▶│ set_mode()         │
│ "AUTO"/"MANUAL" │     │                     │     │ (set_mode.py)      │
└─────────────────┘     └─────────────────────┘     └────────────────────┘

════════════════════════════════════════════════════════════════════════════════
阶段 4: 模式执行 (set_mode.py)
════════════════════════════════════════════════════════════════════════════════

【AUTO 模式】
┌───────────────────────────────────────────────────────────────────────────────┐
│ _execute_auto_mode(context)                                                   │
│                                                                               │
│   ① CLI: 询问 armNUM → "ONE" / "MULTI"                                       │
│   ② CLI: 询问 task_Type → "GRASP_PLACE" (AUTO 强制)                          │
│   ③ 调用 context.get_yolo_data() → yolo_grasp_pose[]                         │
│   ④ 调用 context.get_place_spots_config() → place_spots_config[]             │
│   ⑤ 调用 pointAssigned(yolo, places) → (grasp_targets, place_targets)        │
│   ⑥ context.scene_id_manager.update_scene_id(force=True) → scene_id++        │
│   ⑦ _build_strategy_task_goal(...) → goal_dict                                │
│   ⑧ context.action_client_callback(goal_dict) → 发送 Action                   │
└───────────────────────────────────────────────────────────────────────────────┘

【MANUAL 模式】
┌───────────────────────────────────────────────────────────────────────────────┐
│ _execute_manual_mode(context)                                                 │
│                                                                               │
│   ① CLI: 询问 armNUM → "ONE" / "MULTI"                                       │
│   ② CLI: 询问 task_Type → "GRASP" / "PLACE" / "GRASP_PLACE"                   │
│   ③ CLI: 输入 grasp 点 (逐行，空行结束)                                        │
│      格式: object_id,name,type,x,y,z,qx,qy,qz,qw,confidence                   │
│      → manual_grasp_input[]                                                   │
│   ④ CLI: 输入 place 点 (限制数量 ≤ grasp 数量)                                │
│      格式: name,type,x,y,z,qx,qy,qz,qw[,confidence]                           │
│      交互: 输入数据后 'n' 确认添加，'q' 结束输入                               │
│      → manual_place_config[]                                                  │
│   ⑤ 调用 pointAssigned(manual_grasp, manual_place) → (grasp_targets, place_targets) │
│   ⑥ context.scene_id_manager.update_scene_id(force=True) → scene_id++        │
│   ⑦ _build_strategy_task_goal(...) → goal_dict                                │
│   ⑧ context.action_client_callback(goal_dict) → 发送 Action                   │
└───────────────────────────────────────────────────────────────────────────────┘

════════════════════════════════════════════════════════════════════════════════
阶段 5: 点分配 (pointAssigned)
════════════════════════════════════════════════════════════════════════════════

┌─────────────────────────────────────────────────────────────────────────────┐
│ pointAssigned(yolo_grasp_pose, place_spots_config) → (grasp_targets, place_targets) │
│                                                                               │
│   ① sorted(yolo, key=confidence, reverse=True) → 按置信度降序                 │
│                                                                               │
│   ② for yolo_item in sorted_yolo:                                            │
│       a. 提取 yolo 字段 → grasp_target{header, object_info, pose_stamped, confidence} │
│       b. 遍历 place_spots，匹配 type                                          │
│          - 如果 place.type == yolo.type → 匹配成功                            │
│          - 如果 place.type == 'default' → 通用匹配                            │
│          - 否则使用第一个 place_spot                                          │
│       c. 创建 place_target{header, object_info, pose_stamped, confidence}      │
│          - object_info 与对应 grasp 保持一致                                   │
│                                                                               │
│   ③ return (grasp_targets[], place_targets[])                                 │
│      - 两个列表长度相等，一一对应                                              │
└─────────────────────────────────────────────────────────────────────────────┘

grasp_target 内部结构:
{
    'header': {'frame_id': 'torso_link', 'stamp': ...},
    'object_info': {'object_id': 1, 'name': 'cup', 'type': 'container'},
    'pose_stamped': PoseStamped | dict,
    'confidence': 0.95  # grasp_COMP
}

place_target 内部结构 (与 grasp 一致的键名):
{
    'header': {'frame_id': 'torso_link', 'stamp': ...},
    'object_info': {'object_id': 1, 'name': 'cup', 'type': 'container'},
    'pose_stamped': dict,      # ← 从 place_config['pose'] 映射
    'confidence': 1.0          # place_COMP
}

════════════════════════════════════════════════════════════════════════════════
阶段 6: 构建 Goal Dict (_build_strategy_task_goal)
════════════════════════════════════════════════════════════════════════════════

┌─────────────────────────────────────────────────────────────────────────────┐
│ goal_dict = {                                                                │
│     'header': {'stamp': time.time(), 'frame_id': 'torso_link'},             │
│     'scene_id': 1,                                                          │
│     'task_type': 'GRASP_PLACE',                                             │
│     'arm_num': 'ONE',                                                       │
│     'grasp_targets': [...],    # List[dict]                                  │
│     'place_targets': [...]     # List[dict]                                  │
│ }                                                                            │
└─────────────────────────────────────────────────────────────────────────────┘

════════════════════════════════════════════════════════════════════════════════
阶段 7: 发送 Action Goal (_send_strategy_task_goal)
════════════════════════════════════════════════════════════════════════════════

┌─────────────────┐     ┌─────────────────────────────────────────────────────┐
│ goal_dict       │────▶│ _send_strategy_task_goal()                          │
│                 │     │                                                     │
│                 │     │   ① goal_msg = StrategyTask.Goal()                  │
│                 │     │   ② goal_msg.header = Header(now, 'torso_link')     │
│                 │     │   ③ goal_msg.scene_id = goal_dict['scene_id']       │
│                 │     │   ④ goal_msg.task_type = goal_dict['task_type']     │
│                 │     │   ⑤ goal_msg.arm_num = goal_dict['arm_num']         │
│                 │     │   ⑥ goal_msg.grasp_targets = _convert_to_grasp_targets() │
│                 │     │   ⑦ goal_msg.place_targets = _convert_to_place_targets() │
│                 │     │   ⑧ send_goal_async(goal_msg, feedback_callback)    │
└─────────────────┘     └─────────────────────────────────────────────────────┘
                                              │
                                              ▼
                        ┌─────────────────────────────────────────────────────┐
                        │ /strategy_task_action (Action Client)               │
                        │ Goal: StrategyTask.Goal                             │
                        │   - header: std_msgs/Header                         │
                        │   - scene_id: int32                                 │
                        │   - task_type: string                               │
                        │   - arm_num: string                                 │
                        │   - grasp_targets: GraspTarget[]                    │
                        │   - place_targets: PlaceTarget[]                    │
                        └─────────────────────────────────────────────────────┘

════════════════════════════════════════════════════════════════════════════════
阶段 8: 消息转换 (_convert_to_grasp_targets / _convert_to_place_targets)
════════════════════════════════════════════════════════════════════════════════

【dict → GraspTarget 消息】
┌─────────────────────────────────────────────────────────────────────────────┐
│ _convert_to_grasp_targets(targets: List[dict]) → List[GraspTarget]          │
│                                                                              │
│   GraspTarget 消息结构:                                                       │
│   ├── header: std_msgs/Header                                                │
│   │     └── frame_id, stamp                                                  │
│   ├── object_INFO: ObjectInfo                                                │
│   │     ├── object_id: int32                                                 │
│   │     └── class_: ObjectClass                                              │
│   │           ├── name: string                                               │
│   │           └── type: string                                               │
│   └── grasp_pose: GraspPose                                                  │
│         ├── graspPose_stamped: geometry_msgs/PoseStamped                     │
│         └── grasp_COMP: GraspCOMP                                            │
│               └── confidence: float64                                        │
└─────────────────────────────────────────────────────────────────────────────┘

【dict → PlaceTarget 消息】
┌─────────────────────────────────────────────────────────────────────────────┐
│ _convert_to_place_targets(targets: List[dict]) → List[PlaceTarget]          │
│                                                                              │
│   PlaceTarget 消息结构:                                                       │
│   ├── header: std_msgs/Header                                                │
│   │     └── frame_id, stamp                                                  │
│   ├── object_INFO: ObjectInfo                                                │
│   │     ├── object_id: int32                                                 │
│   │     └── class_: ObjectClass                                              │
│   │           ├── name: string                                               │
│   │           └── type: string                                               │
│   └── place_pose: PlacePose                                                  │
│         ├── placePose_stamped: geometry_msgs/PoseStamped                     │
│         └── place_COMP: PlaceCOMP                                            │
│               └── confidence: float64                                        │
└─────────────────────────────────────────────────────────────────────────────┘

════════════════════════════════════════════════════════════════════════════════
阶段 9: Feedback/Result 处理
════════════════════════════════════════════════════════════════════════════════

【Feedback 回调】
┌─────────────────────────────────────────────────────────────────────────────┐
│ _strategy_task_feedback_callback(feedback_msg)                               │
│                                                                              │
│   输出字段:                                                                   │
│   - header.frame_id                                                          │
│   - action_INFO: scene_id, stage_id, op_id                                   │
│   - action_COMP: type, stage, arm                                            │
│   - task_Module                                                              │
│   - task_Status: process_time, object_completed, objects_total, status_msg   │
└─────────────────────────────────────────────────────────────────────────────┘

【Result 回调】
┌─────────────────────────────────────────────────────────────────────────────┐
│ _strategy_task_result_callback(future)                                       │
│                                                                              │
│   输出字段: (同 Feedback)                                                     │
│   - header.frame_id                                                          │
│   - action_INFO: scene_id, stage_id, op_id                                   │
│   - action_COMP: type, stage, arm                                            │
│   - task_Module                                                              │
│   - task_Status                                                              │
└─────────────────────────────────────────────────────────────────────────────┘

════════════════════════════════════════════════════════════════════════════════
完整流程图
════════════════════════════════════════════════════════════════════════════════

                    ┌─────────────┐
                    │ placeSpots  │
                    │   .yaml     │
                    └──────┬──────┘
                           │ load_place_spots()
                           ▼
┌─────────────┐     ┌─────────────────┐
│ /yolo_grasp │────▶│ _place_spots_   │
│   _pose     │     │    config       │
│  (Topic)    │     └────────┬────────┘
└──────┬──────┘              │
       │ _yolo_callback()    │
       ▼                     │
┌─────────────────┐          │
│ _yolo_grasp_    │          │
│    pose[]       │          │
└────────┬────────┘          │
         │                   │
         ├───────────────────┘
         │
         ▼
┌─────────────────────────────────────────┐
│           CLI: handle_set_mode()         │
│         ┌──────────┬──────────┐         │
│         ▼          ▼                     │
│      AUTO       MANUAL                   │
│         │          │                     │
│         ▼          ▼                     │
│   [use cache]  [CLI input]               │
│         │          │                     │
│         └────┬─────┘                     │
│              ▼                           │
│      pointAssigned()                     │
│              │                           │
│              ▼                           │
│   (grasp_targets[], place_targets[])     │
│              │                           │
│              ▼                           │
│   scene_id_manager.update()              │
│              │                           │
│              ▼                           │
│   _build_strategy_task_goal()            │
│              │                           │
│              ▼                           │
│   _send_strategy_task_goal()             │
│              │                           │
│   ┌──────────┴──────────┐               │
│   ▼                     ▼               │
│ _convert_to_      _convert_to_          │
│ grasp_targets()   place_targets()       │
│   │                     │               │
│   └──────────┬──────────┘               │
│              ▼                           │
│     StrategyTask.Goal                    │
└──────────────┬──────────────────────────┘
               │
               ▼
┌─────────────────────────────────────────┐
│     /strategy_task_action               │
│     (Action Client → Task 层)            │
└──────────────┬──────────────────────────┘
               │
    ┌──────────┴──────────┐
    ▼                     ▼
 Feedback              Result
    │                     │
    ▼                     ▼
 _strategy_task_    _strategy_task_
 feedback_callback  result_callback
    │                     │
    └──────────┬──────────┘
               ▼
         Console Output














