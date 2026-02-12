# PlaceTarget: 对应文档中的 place_Target<header, object_INFO, place_pose>
# Interface -> Task 的放置目标
# 
# 完整结构:
# - header: std_msgs/Header
# - object_info: ObjectInfo<object_id, class<name, type>>
# - place_pose: PlacePose<place_pose_stamped, place_comp>

std_msgs/Header header           # 独立的 header
ObjectInfo object_info           # object_INFO<object_id, class>
PlacePose place_pose             # place_pose<place_pose_stamped, place_comp>
