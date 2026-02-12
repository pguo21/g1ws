# PlanTarget: 对应 plan_target[]<object_INFO, object_pose, h_offset>
# PlanMotion Goal 的目标列表项
#
# Stage 1 (init) 阶段的 plan_target[] 是分块的一维数组:
#   Block 1: Grasp Target Poses (成对: original + symmetric)
#   Block 2: Grasp Offset Poses (成对: original + symmetric)  
#   Block 3: Place Target Poses (无 symmetric)
#   Block 4: Place Offset Poses (无 symmetric)
#   每块内部按 object_id 排序，grasp 部分成对出现 (orig, sym, orig, sym, ...)
#
# Stage 2 (evaluate) plan_target[] 包含左右臂的目标:
#   每个目标通过 arm 字段标识属于哪条臂
#   one arm只有一个目标，multi arm有2个目标

ObjectInfo object_info
geometry_msgs/PoseStamped object_pose

# 位姿类型标识
string pose_type            # "target" or "offset" - 目标点还是预备点
string action_type          # "grasp" or "place" - 抓取还是放置
string pose_variant         # "original" or "symmetric" - 原始姿态还是对称姿态 (place 时为 "original")

# 手臂标识 (Stage 2 DUAL 模式使用)
string arm                  # "LEFT" / "RIGHT" / "" (空表示使用 ActionComp.arm)

# h_offset 控制
bool h_offset_enable
float64 h_offset_distance   # V4.0: approach 距离 (meters), 所有 target 都携带 (grasp=0.03, place=0.02)

# NOTE: related_planINFO 已移除 (2026-01-30)
# 原因: grasp 轨迹终点 = grasp_offset = place 轨迹起点 (固定位置，不需要查找)
