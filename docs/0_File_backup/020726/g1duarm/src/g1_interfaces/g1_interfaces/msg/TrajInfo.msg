# TrajInfo: 对应 traj_INFO<object_INFO, action_INFO, action_COMP, traj_id>
# 轨迹基础信息
# 
# 注：stage_id, op_id 从 action_info 获取
#     object_id 从 object_info 获取
#     action_type 从 action_comp.type 获取

ObjectInfo object_info
ActionInfo action_info
ActionComp action_comp
int32 traj_id
