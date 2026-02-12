// NOLINT: This file starts with a BOM since it contain non-ASCII characters
// generated from rosidl_generator_c/resource/idl__struct.h.em
// with input from g1_interfaces:msg/PlanMsgArr.idl
// generated code does not contain a copyright notice

#ifndef G1_INTERFACES__MSG__DETAIL__PLAN_MSG_ARR__STRUCT_H_
#define G1_INTERFACES__MSG__DETAIL__PLAN_MSG_ARR__STRUCT_H_

#ifdef __cplusplus
extern "C"
{
#endif

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>


// Constants defined in the message

// Include directives for member types
// Member 'plans'
#include "g1_interfaces/msg/detail/plan_msg__struct.h"

/// Struct defined in msg/PlanMsgArr in the package g1_interfaces.
/**
  * PlanMsgArr: 规划消息数组
  * Executor 发送给 Controlros 的规划结果集合
 */
typedef struct g1_interfaces__msg__PlanMsgArr
{
  g1_interfaces__msg__PlanMsg__Sequence plans;
} g1_interfaces__msg__PlanMsgArr;

// Struct for a sequence of g1_interfaces__msg__PlanMsgArr.
typedef struct g1_interfaces__msg__PlanMsgArr__Sequence
{
  g1_interfaces__msg__PlanMsgArr * data;
  /// The number of valid items in data
  size_t size;
  /// The number of allocated items in data
  size_t capacity;
} g1_interfaces__msg__PlanMsgArr__Sequence;

#ifdef __cplusplus
}
#endif

#endif  // G1_INTERFACES__MSG__DETAIL__PLAN_MSG_ARR__STRUCT_H_
