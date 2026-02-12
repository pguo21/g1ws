# PlanOneInfo: 对应 planINFO<traj_INFO, traj_COMP>
# 单条轨迹的完整信息 (v2.0 - 增加统计字段)

# traj_INFO 部分
ObjectInfo object_info
ActionInfo action_info
ActionComp action_comp
int32 traj_id

# traj_COMP 基础部分
string traj_planner       # 规划器名称
float64 plan_time         # 规划时间 (seconds)
float64 traj_distance     # 轨迹长度 (关节空间 L2)

# traj_COMP 统计部分 (v2.0 新增，供论文数据使用)
float64 traj_duration     # 轨迹执行总时长 (seconds)
float64 max_velocity      # 最大关节速度 (rad/s)
float64 avg_velocity      # 平均关节速度 (rad/s)
float64 max_acceleration  # 最大关节加速度 (rad/s²)
float64 avg_acceleration  # 平均关节加速度 (rad/s²)
int32 num_points          # 轨迹点数量
