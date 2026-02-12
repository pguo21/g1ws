# YoloGraspPose: YOLO 检测输出的抓取姿态
# 对应 active_vision_pkg 发布的 /yolo_grasp_poses Topic
# 
# 由 YOLO 节点发布，Interface 节点订阅
# frame_id 应为 torso_link (与 MoveIt/Task/Executor 对齐)
#
# 与 active_vision_interfaces/YoloGraspPose 字段对齐

int32 object_id                    # 物体 ID (YOLO class id)
string object_name                 # 物体名称 (如 "daobing", "niezi")
string object_type                 # 物体类型 ("ring" / "nonring" / "unknown")
std_msgs/Header header             # 时间戳和坐标系
geometry_msgs/Pose pose            # 抓取姿态 (不含 header)
float64 confidence                 # 检测置信度 [0, 1]
