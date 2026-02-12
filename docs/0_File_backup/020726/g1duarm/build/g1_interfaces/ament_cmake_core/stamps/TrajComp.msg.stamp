# TrajComp: 对应 traj_COMP
# 轨迹详情 (v2.0 - 增加速度/加速度/时长统计，便于论文数据分析)

# ===== 基础信息 =====
string traj_planner       # 规划器名称 (e.g., "RRTConnect", "RRTStar", "LIN")
float64 plan_time         # 规划时间 (seconds)
float64 traj_distance     # 轨迹长度 (关节空间 L2 距离)

# ===== 时间统计 =====
float64 traj_duration     # 轨迹执行总时长 (seconds)

# ===== 速度统计 =====
float64 max_velocity      # 最大关节速度 (rad/s)
float64 avg_velocity      # 平均关节速度 (rad/s)

# ===== 加速度统计 =====
float64 max_acceleration  # 最大关节加速度 (rad/s²)
float64 avg_acceleration  # 平均关节加速度 (rad/s²)

# ===== 轨迹点统计 =====
int32 num_points          # 轨迹点数量

# ===== 阶段标记 =====
string planning_stage     # "init" / "evaluate" / "execute"
string segment_name       # "pre" / "ongoing" / "post" / "transition"
bool is_stored            # 是否存入永久 Holder (false = quick planning, 计算后清除)

# ===== 分段信息 =====
TrajSegment traj_segment  # 轨迹分段信息（用于 ExecutionMotion 分段执行）

