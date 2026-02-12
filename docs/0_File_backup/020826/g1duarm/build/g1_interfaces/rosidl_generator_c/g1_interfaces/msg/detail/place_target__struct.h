// NOLINT: This file starts with a BOM since it contain non-ASCII characters
// generated from rosidl_generator_c/resource/idl__struct.h.em
// with input from g1_interfaces:msg/PlaceTarget.idl
// generated code does not contain a copyright notice

#ifndef G1_INTERFACES__MSG__DETAIL__PLACE_TARGET__STRUCT_H_
#define G1_INTERFACES__MSG__DETAIL__PLACE_TARGET__STRUCT_H_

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
// Member 'place_pose'
#include "g1_interfaces/msg/detail/place_pose__struct.h"

/// Struct defined in msg/PlaceTarget in the package g1_interfaces.
/**
  * PlaceTarget: 对应文档中的 place_Target<header, object_INFO, place_pose>
  * Interface -> Task 的放置目标
  *
  * 完整结构:
  * - header: std_msgs/Header
  * - object_info: ObjectInfo<object_id, class<name, type>>
  * - place_pose: PlacePose<place_pose_stamped, place_comp>
 */
typedef struct g1_interfaces__msg__PlaceTarget
{
  /// 独立的 header
  std_msgs__msg__Header header;
  /// object_INFO<object_id, class>
  g1_interfaces__msg__ObjectInfo object_info;
  /// place_pose<place_pose_stamped, place_comp>
  g1_interfaces__msg__PlacePose place_pose;
} g1_interfaces__msg__PlaceTarget;

// Struct for a sequence of g1_interfaces__msg__PlaceTarget.
typedef struct g1_interfaces__msg__PlaceTarget__Sequence
{
  g1_interfaces__msg__PlaceTarget * data;
  /// The number of valid items in data
  size_t size;
  /// The number of allocated items in data
  size_t capacity;
} g1_interfaces__msg__PlaceTarget__Sequence;

#ifdef __cplusplus
}
#endif

#endif  // G1_INTERFACES__MSG__DETAIL__PLACE_TARGET__STRUCT_H_
