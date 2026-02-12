// NOLINT: This file starts with a BOM since it contain non-ASCII characters
// generated from rosidl_generator_c/resource/idl__struct.h.em
// with input from g1_interfaces:msg/JointQuantity.idl
// generated code does not contain a copyright notice

#ifndef G1_INTERFACES__MSG__DETAIL__JOINT_QUANTITY__STRUCT_H_
#define G1_INTERFACES__MSG__DETAIL__JOINT_QUANTITY__STRUCT_H_

#ifdef __cplusplus
extern "C"
{
#endif

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>


// Constants defined in the message

// Include directives for member types
// Member 'name'
#include "rosidl_runtime_c/string.h"

/// Struct defined in msg/JointQuantity in the package g1_interfaces.
/**
  * JointQuantity: 单个关节的状态量
  * 用于 TrajStatus 中的 joint_actual/desired/error
 */
typedef struct g1_interfaces__msg__JointQuantity
{
  /// 关节名称
  rosidl_runtime_c__String name;
  /// 值 (position/velocity/error)
  double value;
  /// 位置 (保留兼容)
  double position;
  /// 速度 (保留兼容)
  double velocity;
} g1_interfaces__msg__JointQuantity;

// Struct for a sequence of g1_interfaces__msg__JointQuantity.
typedef struct g1_interfaces__msg__JointQuantity__Sequence
{
  g1_interfaces__msg__JointQuantity * data;
  /// The number of valid items in data
  size_t size;
  /// The number of allocated items in data
  size_t capacity;
} g1_interfaces__msg__JointQuantity__Sequence;

#ifdef __cplusplus
}
#endif

#endif  // G1_INTERFACES__MSG__DETAIL__JOINT_QUANTITY__STRUCT_H_
