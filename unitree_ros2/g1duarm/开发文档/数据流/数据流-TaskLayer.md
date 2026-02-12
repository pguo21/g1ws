### g1_strategy_task.py 数据流说明文档
┌─────────────────────────────────────────────────────────────────────────────────┐
│                              TASK LAYER 数据流                                   │
│                        (g1_strategy_task.md V1.6)                               │
└─────────────────────────────────────────────────────────────────────────────────┘

【输入】Interface Layer
    ├── grasp_Target[]     : List[GraspTarget]   # 包含 grasp_pose, object_INFO
    ├── place_Target[]     : List[PlaceTarget]   # 包含 place_pose, object_INFO (1:1对应grasp)
    └── h_offset           : HOffset             # 偏移参数 (可选)

                                    │
                                    ▼
┌─────────────────────────────────────────────────────────────────────────────────┐
│  B.4 handlePTS(grasp_Target[], place_Target[], h_offset)                        │
│  ────────────────────────────────────────────────────────────────────────────   │
│                                                                                 │
│  Step 1: 验证输入                                                                │
│      _validate_grasp_target() / _validate_place_target()                        │
│                                                                                 │
│  Step 2: process_grasp_targets()                                                │
│      ├── 按 confidence 降序排序 → glist.Target.gTi[]                             │
│      ├── 对称处理 → glist.Target.gTSys[]                                         │
│      ├── offset 处理 → glist.Offset.gOi[], glist.Offset.gOSys[]                  │
│      └── 融合 → glist.Target.gTall[], glist.Offset.gOall[]                       │
│                                                                                 │
│  Step 3: process_place_targets()                                                │
│      ├── 保持顺序 → plist.Target[]                                               │
│      └── offset 处理 → plist.Offset[]                                            │
│                                                                                 │
│  【输出】TargetListManager                                                       │
│      ├── glist.Target.gTi[]      # 原始抓取点 (按confidence排序)                  │
│      ├── glist.Target.gTSys[]    # 对称抓取点                                    │
│      ├── glist.Target.gTall[]    # 融合后抓取点 (gTi + gTSys)                    │
│      ├── glist.Offset.gOi[]      # 原始offset点                                  │
│      ├── glist.Offset.gOSys[]    # 对称offset点                                  │
│      ├── glist.Offset.gOall[]    # 融合后offset点                                │
│      ├── plist.Target[]          # 放置点                                        │
│      └── plist.Offset[]          # 放置offset点                                  │
└─────────────────────────────────────────────────────────────────────────────────┘
                                    │
                                    ▼
┌─────────────────────────────────────────────────────────────────────────────────┐
│  B.5 assignedPTS(TargetListManager)                                             │
│  ────────────────────────────────────────────────────────────────────────────   │
│                                                                                 │
│  硬约束 1: 边界检查 (ZoneBoundary)                                               │
│      ├── classify_pose_stamped(pose) → ZoneType                                 │
│      ├── glist.gTall[] → LEFT/RIGHT/SHARED/OUT_OF_BOUNDARY                      │
│      └── plist.Target[] → LEFT/RIGHT/SHARED/OUT_OF_BOUNDARY                     │
│                                                                                 │
│  硬约束 2: Offset点分配                                                          │
│      ├── _assign_offset_points()                                                │
│      └── object_id 匹配 → 同区域                                                 │
│                                                                                 │
│  硬约束 3: 跨区可达性检查                                                         │
│      ├── _check_cross_zone_reachability()                                       │
│      └── 不可达点 → switch 区域                                                  │
│                                                                                 │
│  【输出】WorkZoneManager                                                         │
│      ├── zones[LEFT]   : ZoneData   # 左臂区域                                   │
│      ├── zones[RIGHT]  : ZoneData   # 右臂区域                                   │
│      ├── zones[SHARED] : ZoneData   # 共享区域                                   │
│      ├── zones[OOB]    : ZoneData   # 超出边界                                   │
│      ├── switch        : ZoneData   # 需要换手的点                                │
│      └── double_check  : ZoneData   # IK失败待检查                               │
│                                                                                 │
│      ZoneData 结构:                                                              │
│          ├── glist_target[]   # 抓取目标点                                       │
│          ├── glist_offset[]   # 抓取offset点                                     │
│          ├── plist_target[]   # 放置目标点                                       │
│          └── plist_offset[]   # 放置offset点                                     │
└─────────────────────────────────────────────────────────────────────────────────┘
                                    │
                                    ▼
┌─────────────────────────────────────────────────────────────────────────────────┐
│  C.1 Stage 处理 (与 Executor 交互)                                               │
│  ────────────────────────────────────────────────────────────────────────────   │
│                                                                                 │
│  reorder_by_ik_cost(WorkZoneManager, zone_type, ik_sorted_results)              │
│      ├── 【输入】Executor: ObjectIKSorted[] (IK求解结果)                          │
│      ├── IK成功: 按 cost_total 排序区域内的点                                     │
│      └── IK失败: 移动到 double_check 区域                                        │
│                                                                                 │
└─────────────────────────────────────────────────────────────────────────────────┘
                                    │
                                    ▼
【输出】Executor Layer
    └── WorkZoneManager (分配完成的工作区域数据)
        ├── 按区域分好的 grasp/place 点
        ├── 按 IK cost 排序
        └── 异常点在 double_check/switch 中
