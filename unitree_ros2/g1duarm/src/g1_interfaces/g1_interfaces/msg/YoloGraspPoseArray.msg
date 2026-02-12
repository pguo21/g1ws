# YoloGraspPoseArray: YOLO 检测输出的抓取姿态数组
# 对应 active_vision_pkg 的 /yolo_grasp_poses Topic
# 
# 由 YOLO 节点发布，Interface 节点订阅
# frame_id 应为 torso_link (与 MoveIt/Task/Executor 对齐)

std_msgs/Header header
YoloGraspPose[] detections
