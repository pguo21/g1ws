// NOLINT: This file starts with a BOM since it contain non-ASCII characters
// generated from rosidl_generator_c/resource/idl__struct.h.em
// with input from g1_interfaces:msg/PlanTargets.idl
// generated code does not contain a copyright notice

#ifndef G1_INTERFACES__MSG__DETAIL__PLAN_TARGETS__STRUCT_H_
#define G1_INTERFACES__MSG__DETAIL__PLAN_TARGETS__STRUCT_H_

#ifdef __cplusplus
extern "C"
{
#endif

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>


// Constants defined in the message

// Include directives for member types
// Member 'action_type'
// Member 'arm'
#include "rosidl_runtime_c/string.h"
// Member 'action_comp'
#include "g1_interfaces/msg/detail/action_comp__struct.h"
// Member 'targets'
#include "g1_interfaces/msg/detail/plan_target__struct.h"

/// Struct defined in msg/PlanTargets in the package g1_interfaces.
/**
  * PlanTargets: 规划目标数组
  * Task 层发送给 Executor 的规划请求 (Topic 方式)
  *
  * 注: 通过 PlanMotion.action 传递时，使用 action_comp 字段
 */
typedef struct g1_interfaces__msg__PlanTargets
{
  /// 保留字符串字段用于兼容性 (可选)
  /// "GRASP" / "PLACE" / "BOTH"
  rosidl_runtime_c__String action_type;
  /// "LEFT" / "RIGHT" / "DUAL"
  rosidl_runtime_c__String arm;
  /// 优先使用 action_comp (如果设置)
  g1_interfaces__msg__ActionComp action_comp;
  /// 目标数组
  g1_interfaces__msg__PlanTarget__Sequence targets;
} g1_interfaces__msg__PlanTargets;

// Struct for a sequence of g1_interfaces__msg__PlanTargets.
typedef struct g1_interfaces__msg__PlanTargets__Sequence
{
  g1_interfaces__msg__PlanTargets * data;
  /// The number of valid items in data
  size_t size;
  /// The number of allocated items in data
  size_t capacity;
} g1_interfaces__msg__PlanTargets__Sequence;

#ifdef __cplusplus
}
#endif

#endif  // G1_INTERFACES__MSG__DETAIL__PLAN_TARGETS__STRUCT_H_
