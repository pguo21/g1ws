// NOLINT: This file starts with a BOM since it contain non-ASCII characters
// generated from rosidl_generator_c/resource/idl__struct.h.em
// with input from g1_interfaces:msg/ArmStates.idl
// generated code does not contain a copyright notice

#ifndef G1_INTERFACES__MSG__DETAIL__ARM_STATES__STRUCT_H_
#define G1_INTERFACES__MSG__DETAIL__ARM_STATES__STRUCT_H_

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
// Member 'arm_model'
#include "rosidl_runtime_c/string.h"
// Member 'arm_status'
#include "g1_interfaces/msg/detail/arm_status__struct.h"

/// Struct defined in msg/ArmStates in the package g1_interfaces.
/**
  * ArmStates: 手臂状态消息
 */
typedef struct g1_interfaces__msg__ArmStates
{
  std_msgs__msg__Header header;
  rosidl_runtime_c__String arm_model;
  g1_interfaces__msg__ArmStatus arm_status;
} g1_interfaces__msg__ArmStates;

// Struct for a sequence of g1_interfaces__msg__ArmStates.
typedef struct g1_interfaces__msg__ArmStates__Sequence
{
  g1_interfaces__msg__ArmStates * data;
  /// The number of valid items in data
  size_t size;
  /// The number of allocated items in data
  size_t capacity;
} g1_interfaces__msg__ArmStates__Sequence;

#ifdef __cplusplus
}
#endif

#endif  // G1_INTERFACES__MSG__DETAIL__ARM_STATES__STRUCT_H_
