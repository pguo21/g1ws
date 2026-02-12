// NOLINT: This file starts with a BOM since it contain non-ASCII characters
// generated from rosidl_generator_c/resource/idl__struct.h.em
// with input from g1_interfaces:msg/PlanStatus.idl
// generated code does not contain a copyright notice

#ifndef G1_INTERFACES__MSG__DETAIL__PLAN_STATUS__STRUCT_H_
#define G1_INTERFACES__MSG__DETAIL__PLAN_STATUS__STRUCT_H_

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
// Member 'info'
#include "rosidl_runtime_c/string.h"

/// Struct defined in msg/PlanStatus in the package g1_interfaces.
/**
  * PlanStatus: 对应 plan_Status<object_INFO, string>
  * PlanMotion Feedback 的状态信息
 */
typedef struct g1_interfaces__msg__PlanStatus
{
  g1_interfaces__msg__ObjectInfo object_info;
  /// 反馈的信息字符串
  rosidl_runtime_c__String info;
} g1_interfaces__msg__PlanStatus;

// Struct for a sequence of g1_interfaces__msg__PlanStatus.
typedef struct g1_interfaces__msg__PlanStatus__Sequence
{
  g1_interfaces__msg__PlanStatus * data;
  /// The number of valid items in data
  size_t size;
  /// The number of allocated items in data
  size_t capacity;
} g1_interfaces__msg__PlanStatus__Sequence;

#ifdef __cplusplus
}
#endif

#endif  // G1_INTERFACES__MSG__DETAIL__PLAN_STATUS__STRUCT_H_
