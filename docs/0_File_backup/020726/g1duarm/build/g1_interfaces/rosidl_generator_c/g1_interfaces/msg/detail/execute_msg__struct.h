// NOLINT: This file starts with a BOM since it contain non-ASCII characters
// generated from rosidl_generator_c/resource/idl__struct.h.em
// with input from g1_interfaces:msg/ExecuteMsg.idl
// generated code does not contain a copyright notice

#ifndef G1_INTERFACES__MSG__DETAIL__EXECUTE_MSG__STRUCT_H_
#define G1_INTERFACES__MSG__DETAIL__EXECUTE_MSG__STRUCT_H_

#ifdef __cplusplus
extern "C"
{
#endif

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>


// Constants defined in the message

// Include directives for member types
// Member 'plan_info'
#include "g1_interfaces/msg/detail/plan_one_info__struct.h"

/// Struct defined in msg/ExecuteMsg in the package g1_interfaces.
/**
  * ExecuteMsg: 对应 execute_Msg[]<success, planINFO>
  * ExecutionMotion Result 的执行结果
 */
typedef struct g1_interfaces__msg__ExecuteMsg
{
  bool success;
  g1_interfaces__msg__PlanOneInfo plan_info;
} g1_interfaces__msg__ExecuteMsg;

// Struct for a sequence of g1_interfaces__msg__ExecuteMsg.
typedef struct g1_interfaces__msg__ExecuteMsg__Sequence
{
  g1_interfaces__msg__ExecuteMsg * data;
  /// The number of valid items in data
  size_t size;
  /// The number of allocated items in data
  size_t capacity;
} g1_interfaces__msg__ExecuteMsg__Sequence;

#ifdef __cplusplus
}
#endif

#endif  // G1_INTERFACES__MSG__DETAIL__EXECUTE_MSG__STRUCT_H_
