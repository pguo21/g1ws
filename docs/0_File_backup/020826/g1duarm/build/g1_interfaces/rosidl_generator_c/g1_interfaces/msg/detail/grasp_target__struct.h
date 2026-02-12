// NOLINT: This file starts with a BOM since it contain non-ASCII characters
// generated from rosidl_generator_c/resource/idl__struct.h.em
// with input from g1_interfaces:msg/GraspTarget.idl
// generated code does not contain a copyright notice

#ifndef G1_INTERFACES__MSG__DETAIL__GRASP_TARGET__STRUCT_H_
#define G1_INTERFACES__MSG__DETAIL__GRASP_TARGET__STRUCT_H_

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
// Member 'object_info'
#include "g1_interfaces/msg/detail/object_info__struct.h"
// Member 'grasp_pose'
#include "g1_interfaces/msg/detail/grasp_pose__struct.h"

/// Struct defined in msg/GraspTarget in the package g1_interfaces.
/**
  * GraspTarget: 对应文档中的 grasp_Target<header, object_INFO, grasp_pose>
  * Interface -> Task 的抓取目标
  *
  * 完整结构:
  * - header: std_msgs/Header
  * - object_info: ObjectInfo<object_id, class<name, type>>
  * - grasp_pose: GraspPose<grasp_pose_stamped, grasp_comp>
 */
typedef struct g1_interfaces__msg__GraspTarget
{
  /// 独立的 header
  std_msgs__msg__Header header;
  /// object_INFO<object_id, class>
  g1_interfaces__msg__ObjectInfo object_info;
  /// grasp_pose<grasp_pose_stamped, grasp_comp>
  g1_interfaces__msg__GraspPose grasp_pose;
} g1_interfaces__msg__GraspTarget;

// Struct for a sequence of g1_interfaces__msg__GraspTarget.
typedef struct g1_interfaces__msg__GraspTarget__Sequence
{
  g1_interfaces__msg__GraspTarget * data;
  /// The number of valid items in data
  size_t size;
  /// The number of allocated items in data
  size_t capacity;
} g1_interfaces__msg__GraspTarget__Sequence;

#ifdef __cplusplus
}
#endif

#endif  // G1_INTERFACES__MSG__DETAIL__GRASP_TARGET__STRUCT_H_
