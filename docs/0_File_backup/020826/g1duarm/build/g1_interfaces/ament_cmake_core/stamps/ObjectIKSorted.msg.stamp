# ObjectIKSorted: IK 排序结果
# 对应文档 0.6: object_iKSorted<success, object_INFO, action_COMP, q_sol_id, Cost_IK>
# Executor 返回的 IK 解及代价排序

bool ik_success

# 目标信息
ObjectInfo object_info
ActionInfo action_info
ActionComp action_comp    # 添加：文档要求的 action_COMP

# IK 解 ID
int32 q_sol_id            # IK 解的 ID

# ===== Grasp 部分 =====
# 选中的 grasp 组合 (从 4 种组合中选出 cost 最小的)
string grasp_target_variant   # 选中的 target 变体: "original" or "symmetric"
string grasp_offset_variant   # 选中的 offset 变体: "original" or "symmetric"

float64[] q_grasp_target      # grasp target 位姿的关节角
float64[] q_grasp_offset      # grasp offset 位姿的关节角
IKJointsComp ik_grasp_target_comp  # grasp target IK 代价
IKJointsComp ik_grasp_offset_comp  # grasp offset IK 代价
float64 grasp_total_cost      # grasp 部分总代价 (target + offset)

# ===== Place 部分 =====
# V3.5: 选中的 place 组合 (从 2 种组合中选出 cost 最小的)
string place_target_variant   # 选中的 target 变体: "original" or "symmetric"
string place_offset_variant   # 选中的 offset 变体: "original" or "symmetric"

float64[] q_place_target      # place target 位姿的关节角
float64[] q_place_offset      # place offset 位姿的关节角
IKJointsComp ik_place_target_comp  # place target IK 代价
IKJointsComp ik_place_offset_comp  # place offset IK 代价
float64 place_total_cost      # place 部分总代价 (target + offset)

# ===== 兼容旧接口 (deprecated, 保留用于过渡) =====
float64[] q_offset        # deprecated: 使用 q_grasp_offset
float64[] q_target        # deprecated: 使用 q_grasp_target
IKJointsComp ik_offset_comp  # deprecated: 使用 ik_grasp_offset_comp
IKJointsComp ik_target_comp  # deprecated: 使用 ik_grasp_target_comp

# 排序代价 (grasp + place 总代价)
float64 sort_cost

