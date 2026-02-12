# GraspCOMP: 对应文档中的 grasp_COMP
# 抓取点额外信息 (与 graspPose_stamped 同级)
# 
# 注意: 此结构体可扩展，目前只有 confidence
# 未来可能添加: gripper_width, approach_direction, etc.

float64 confidence    # 抓取置信度 [0, 1]
