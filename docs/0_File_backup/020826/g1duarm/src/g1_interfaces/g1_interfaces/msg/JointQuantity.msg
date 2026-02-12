# JointQuantity: 单个关节的状态量
# 用于 TrajStatus 中的 joint_actual/desired/error

string name        # 关节名称
float64 value      # 值 (position/velocity/error)
float64 position   # 位置 (保留兼容)
float64 velocity   # 速度 (保留兼容)
