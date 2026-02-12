# PlanMsg: 单个规划结果
# 对应文档 0.12: plan_Msg[]<bool success, object_INFO, action_INFO, action_COMP, planINFO>
# Executor 输出的完整规划信息

bool success
int32 err_code
string error_msg

# 目标信息 (object_INFO, action_INFO, action_COMP)
ObjectInfo object_info
ActionInfo action_info
ActionComp action_comp    # 替代原来的 action_type/arm

# 轨迹信息 (planINFO)
int32 traj_id             # Holder 中的轨迹 ID
TrajComp traj_comp        # 轨迹详情 (planner, time, distance)

