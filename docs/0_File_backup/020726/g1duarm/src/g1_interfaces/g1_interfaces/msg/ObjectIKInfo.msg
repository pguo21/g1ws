# ObjectIKInfo: 对应 object_ikINFO<ikJoints_INFO, Cost_Total>
# 用于 object_iKSorted[] 返回结果

# ikJoints_INFO 部分
ObjectInfo object_info
ActionInfo action_info
ActionComp action_comp
int32 q_sol_id

# Cost_Total: 来自 ik_jointCostFunction()
float64 cost_total
