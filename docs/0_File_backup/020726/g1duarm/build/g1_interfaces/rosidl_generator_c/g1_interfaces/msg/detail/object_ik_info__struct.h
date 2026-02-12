// NOLINT: This file starts with a BOM since it contain non-ASCII characters
// generated from rosidl_generator_c/resource/idl__struct.h.em
// with input from g1_interfaces:msg/ObjectIKInfo.idl
// generated code does not contain a copyright notice

#ifndef G1_INTERFACES__MSG__DETAIL__OBJECT_IK_INFO__STRUCT_H_
#define G1_INTERFACES__MSG__DETAIL__OBJECT_IK_INFO__STRUCT_H_

#ifdef __cplusplus
extern "C"
{
#endif

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>


// Constants defined in the message

// Include directives for member types
// Member 'object_info'
#include "g1_interfaces/msg/detail/object_info__struct.h"
// Member 'action_info'
#include "g1_interfaces/msg/detail/action_info__struct.h"
// Member 'action_comp'
#include "g1_interfaces/msg/detail/action_comp__struct.h"

/// Struct defined in msg/ObjectIKInfo in the package g1_interfaces.
/**
  * ObjectIKInfo: 对应 object_ikINFO<ikJoints_INFO, Cost_Total>
  * 用于 object_iKSorted[] 返回结果
 */
typedef struct g1_interfaces__msg__ObjectIKInfo
{
  /// ikJoints_INFO 部分
  g1_interfaces__msg__ObjectInfo object_info;
  g1_interfaces__msg__ActionInfo action_info;
  g1_interfaces__msg__ActionComp action_comp;
  int32_t q_sol_id;
  /// Cost_Total: 来自 ik_jointCostFunction()
  double cost_total;
} g1_interfaces__msg__ObjectIKInfo;

// Struct for a sequence of g1_interfaces__msg__ObjectIKInfo.
typedef struct g1_interfaces__msg__ObjectIKInfo__Sequence
{
  g1_interfaces__msg__ObjectIKInfo * data;
  /// The number of valid items in data
  size_t size;
  /// The number of allocated items in data
  size_t capacity;
} g1_interfaces__msg__ObjectIKInfo__Sequence;

#ifdef __cplusplus
}
#endif

#endif  // G1_INTERFACES__MSG__DETAIL__OBJECT_IK_INFO__STRUCT_H_
