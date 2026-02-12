// NOLINT: This file starts with a BOM since it contain non-ASCII characters
// generated from rosidl_generator_c/resource/idl__struct.h.em
// with input from g1_interfaces:msg/IKJointsData.idl
// generated code does not contain a copyright notice

#ifndef G1_INTERFACES__MSG__DETAIL__IK_JOINTS_DATA__STRUCT_H_
#define G1_INTERFACES__MSG__DETAIL__IK_JOINTS_DATA__STRUCT_H_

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
// Member 'positions'
#include "rosidl_runtime_c/primitives_sequence.h"

/// Struct defined in msg/IKJointsData in the package g1_interfaces.
/**
  * IKJointsData: 对应 ikJoints_Holder.q_sol_data
  * IK 求解的关节数据
 */
typedef struct g1_interfaces__msg__IKJointsData
{
  /// 关节名称列表
  rosidl_runtime_c__String__Sequence joint_names;
  /// 对应关节的解 (7 DOF values for G1 arm)
  rosidl_runtime_c__double__Sequence positions;
} g1_interfaces__msg__IKJointsData;

// Struct for a sequence of g1_interfaces__msg__IKJointsData.
typedef struct g1_interfaces__msg__IKJointsData__Sequence
{
  g1_interfaces__msg__IKJointsData * data;
  /// The number of valid items in data
  size_t size;
  /// The number of allocated items in data
  size_t capacity;
} g1_interfaces__msg__IKJointsData__Sequence;

#ifdef __cplusplus
}
#endif

#endif  // G1_INTERFACES__MSG__DETAIL__IK_JOINTS_DATA__STRUCT_H_
