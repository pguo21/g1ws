# IKJointsComp: 对应 ikJoints_COMP
# IK 代价详情，来自 ik_jointCostFunction()
#
# 文档 0.5:
# ikJoints_COMP<Cost_Displ, Cost_Limit, Cost_Manip, Cost_Flip, Cost_Total, action_COMP>

# 各项代价成本
float64 cost_displ     # 加权关节位移成本
float64 cost_limit     # 关节限位成本
float64 cost_manip     # 可操作度成本
float64 cost_flip      # 连续性成本 (符号突变惩罚)
float64 cost_total     # 总代价 = λ1*Displ + λ2*Limit + λ3*Manip + λ4*Flip

# 操作信息
ActionComp action_comp
