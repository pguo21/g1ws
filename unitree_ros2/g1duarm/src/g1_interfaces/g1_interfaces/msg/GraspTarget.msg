# GraspTarget: 对应文档中的 grasp_Target<header, object_INFO, grasp_pose>
# Interface -> Task 的抓取目标
# 
# 完整结构:
# - header: std_msgs/Header
# - object_info: ObjectInfo<object_id, class<name, type>>
# - grasp_pose: GraspPose<grasp_pose_stamped, grasp_comp>

std_msgs/Header header           # 独立的 header
ObjectInfo object_info           # object_INFO<object_id, class>
GraspPose grasp_pose             # grasp_pose<grasp_pose_stamped, grasp_comp>
