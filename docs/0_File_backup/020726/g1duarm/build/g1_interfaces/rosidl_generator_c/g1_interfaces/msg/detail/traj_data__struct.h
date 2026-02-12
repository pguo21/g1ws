// NOLINT: This file starts with a BOM since it contain non-ASCII characters
// generated from rosidl_generator_c/resource/idl__struct.h.em
// with input from g1_interfaces:msg/TrajData.idl
// generated code does not contain a copyright notice

#ifndef G1_INTERFACES__MSG__DETAIL__TRAJ_DATA__STRUCT_H_
#define G1_INTERFACES__MSG__DETAIL__TRAJ_DATA__STRUCT_H_

#ifdef __cplusplus
extern "C"
{
#endif

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>


// Constants defined in the message

// Include directives for member types
// Member 'joint_names'
#include "rosidl_runtime_c/string.h"
// Member 'q_traj_start'
// Member 'q_traj_end'
#include "rosidl_runtime_c/primitives_sequence.h"
// Member 'points'
#include "g1_interfaces/msg/detail/traj_point__struct.h"

/// Struct defined in msg/TrajData in the package g1_interfaces.
/**
  * TrajData: 对应 traj_Holder.traj_data
  * 轨迹数据，包含 joint_names, q_trajStart, q_trajEnd, points[]
 */
typedef struct g1_interfaces__msg__TrajData
{
  rosidl_runtime_c__String__Sequence joint_names;
  /// 轨迹起点
  rosidl_runtime_c__double__Sequence q_traj_start;
  /// 轨迹终点
  rosidl_runtime_c__double__Sequence q_traj_end;
  /// 轨迹点序列
  g1_interfaces__msg__TrajPoint__Sequence points;
} g1_interfaces__msg__TrajData;

// Struct for a sequence of g1_interfaces__msg__TrajData.
typedef struct g1_interfaces__msg__TrajData__Sequence
{
  g1_interfaces__msg__TrajData * data;
  /// The number of valid items in data
  size_t size;
  /// The number of allocated items in data
  size_t capacity;
} g1_interfaces__msg__TrajData__Sequence;

#ifdef __cplusplus
}
#endif

#endif  // G1_INTERFACES__MSG__DETAIL__TRAJ_DATA__STRUCT_H_
