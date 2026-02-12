# PlanTargets: 规划目标数组
# Task 层发送给 Executor 的规划请求 (Topic 方式)
# 
# 注: 通过 PlanMotion.action 传递时，使用 action_comp 字段

# 保留字符串字段用于兼容性 (可选)
string action_type  # "GRASP" / "PLACE" / "BOTH"
string arm          # "LEFT" / "RIGHT" / "DUAL"

# 优先使用 action_comp (如果设置)
ActionComp action_comp

PlanTarget[] targets  # 目标数组
