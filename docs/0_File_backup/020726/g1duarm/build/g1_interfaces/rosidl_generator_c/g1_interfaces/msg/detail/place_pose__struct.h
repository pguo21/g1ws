// NOLINT: This file starts with a BOM since it contain non-ASCII characters
// generated from rosidl_generator_c/resource/idl__struct.h.em
// with input from g1_interfaces:msg/PlacePose.idl
// generated code does not contain a copyright notice

#ifndef G1_INTERFACES__MSG__DETAIL__PLACE_POSE__STRUCT_H_
#define G1_INTERFACES__MSG__DETAIL__PLACE_POSE__STRUCT_H_

#ifdef __cplusplus
extern "C"
{
#endif

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>


// Constants defined in the message

// Include directives for member types
// Member 'place_pose_stamped'
#include "geometry_msgs/msg/detail/pose_stamped__struct.h"
// Member 'place_comp'
#include "g1_interfaces/msg/detail/place_comp__struct.h"

/// Struct defined in msg/PlacePose in the package g1_interfaces.
/**
  * PlacePose: 对应文档中的 place_pose<placePose_stamped, place_COMP>
  * 放置姿态完整信息
  *
  * 包含:
  * - place_pose_stamped: 放置位姿 (geometry_msgs/PoseStamped)
  * - place_comp: 放置额外信息
 */
typedef struct g1_interfaces__msg__PlacePose
{
  /// 放置位姿
  geometry_msgs__msg__PoseStamped place_pose_stamped;
  /// 放置额外信息
  g1_interfaces__msg__PlaceCOMP place_comp;
} g1_interfaces__msg__PlacePose;

// Struct for a sequence of g1_interfaces__msg__PlacePose.
typedef struct g1_interfaces__msg__PlacePose__Sequence
{
  g1_interfaces__msg__PlacePose * data;
  /// The number of valid items in data
  size_t size;
  /// The number of allocated items in data
  size_t capacity;
} g1_interfaces__msg__PlacePose__Sequence;

#ifdef __cplusplus
}
#endif

#endif  // G1_INTERFACES__MSG__DETAIL__PLACE_POSE__STRUCT_H_
