// NOLINT: This file starts with a BOM since it contain non-ASCII characters
// generated from rosidl_generator_c/resource/idl__struct.h.em
// with input from g1_interfaces:msg/YoloGraspPoseArray.idl
// generated code does not contain a copyright notice

#ifndef G1_INTERFACES__MSG__DETAIL__YOLO_GRASP_POSE_ARRAY__STRUCT_H_
#define G1_INTERFACES__MSG__DETAIL__YOLO_GRASP_POSE_ARRAY__STRUCT_H_

#ifdef __cplusplus
extern "C"
{
#endif

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>


// Constants defined in the message

// Include directives for member types
// Member 'header'
#include "std_msgs/msg/detail/header__struct.h"
// Member 'detections'
#include "g1_interfaces/msg/detail/yolo_grasp_pose__struct.h"

/// Struct defined in msg/YoloGraspPoseArray in the package g1_interfaces.
/**
  * YoloGraspPoseArray: YOLO 检测输出的抓取姿态数组
  * 对应 active_vision_pkg 的 /yolo_grasp_poses Topic
  *
  * 由 YOLO 节点发布，Interface 节点订阅
  * frame_id 应为 torso_link (与 MoveIt/Task/Executor 对齐)
 */
typedef struct g1_interfaces__msg__YoloGraspPoseArray
{
  std_msgs__msg__Header header;
  g1_interfaces__msg__YoloGraspPose__Sequence detections;
} g1_interfaces__msg__YoloGraspPoseArray;

// Struct for a sequence of g1_interfaces__msg__YoloGraspPoseArray.
typedef struct g1_interfaces__msg__YoloGraspPoseArray__Sequence
{
  g1_interfaces__msg__YoloGraspPoseArray * data;
  /// The number of valid items in data
  size_t size;
  /// The number of allocated items in data
  size_t capacity;
} g1_interfaces__msg__YoloGraspPoseArray__Sequence;

#ifdef __cplusplus
}
#endif

#endif  // G1_INTERFACES__MSG__DETAIL__YOLO_GRASP_POSE_ARRAY__STRUCT_H_
