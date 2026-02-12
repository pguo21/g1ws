// NOLINT: This file starts with a BOM since it contain non-ASCII characters
// generated from rosidl_generator_c/resource/idl__struct.h.em
// with input from g1_interfaces:msg/YoloGraspPose.idl
// generated code does not contain a copyright notice

#ifndef G1_INTERFACES__MSG__DETAIL__YOLO_GRASP_POSE__STRUCT_H_
#define G1_INTERFACES__MSG__DETAIL__YOLO_GRASP_POSE__STRUCT_H_

#ifdef __cplusplus
extern "C"
{
#endif

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>


// Constants defined in the message

// Include directives for member types
// Member 'object_name'
// Member 'object_type'
#include "rosidl_runtime_c/string.h"
// Member 'header'
#include "std_msgs/msg/detail/header__struct.h"
// Member 'pose'
#include "geometry_msgs/msg/detail/pose__struct.h"

/// Struct defined in msg/YoloGraspPose in the package g1_interfaces.
/**
  * YoloGraspPose: YOLO 检测输出的抓取姿态
  * 对应 active_vision_pkg 发布的 /yolo_grasp_poses Topic
  *
  * 由 YOLO 节点发布，Interface 节点订阅
  * frame_id 应为 torso_link (与 MoveIt/Task/Executor 对齐)
  *
  * 与 active_vision_interfaces/YoloGraspPose 字段对齐
 */
typedef struct g1_interfaces__msg__YoloGraspPose
{
  /// 物体 ID (YOLO class id)
  int32_t object_id;
  /// 物体名称 (如 "daobing", "niezi")
  rosidl_runtime_c__String object_name;
  /// 物体类型 ("ring" / "nonring" / "unknown")
  rosidl_runtime_c__String object_type;
  /// 时间戳和坐标系
  std_msgs__msg__Header header;
  /// 抓取姿态 (不含 header)
  geometry_msgs__msg__Pose pose;
  /// 检测置信度 [0, 1]
  double confidence;
} g1_interfaces__msg__YoloGraspPose;

// Struct for a sequence of g1_interfaces__msg__YoloGraspPose.
typedef struct g1_interfaces__msg__YoloGraspPose__Sequence
{
  g1_interfaces__msg__YoloGraspPose * data;
  /// The number of valid items in data
  size_t size;
  /// The number of allocated items in data
  size_t capacity;
} g1_interfaces__msg__YoloGraspPose__Sequence;

#ifdef __cplusplus
}
#endif

#endif  // G1_INTERFACES__MSG__DETAIL__YOLO_GRASP_POSE__STRUCT_H_
