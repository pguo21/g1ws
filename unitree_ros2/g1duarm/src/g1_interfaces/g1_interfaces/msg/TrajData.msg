# TrajData: 对应 traj_Holder.traj_data
# 轨迹数据，包含 joint_names, q_trajStart, q_trajEnd, points[]

string[] joint_names
float64[] q_traj_start    # 轨迹起点
float64[] q_traj_end      # 轨迹终点
TrajPoint[] points        # 轨迹点序列
