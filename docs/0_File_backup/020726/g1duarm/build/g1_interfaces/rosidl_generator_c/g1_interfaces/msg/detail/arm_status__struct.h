// generated from rosidl_generator_c/resource/idl__struct.h.em
// with input from g1_interfaces:msg/ArmStatus.idl
// generated code does not contain a copyright notice

#ifndef G1_INTERFACES__MSG__DETAIL__ARM_STATUS__STRUCT_H_
#define G1_INTERFACES__MSG__DETAIL__ARM_STATUS__STRUCT_H_

#ifdef __cplusplus
extern "C"
{
#endif

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>


// Constants defined in the message

// Include directives for member types
// Member 'left'
// Member 'right'
#include "rosidl_runtime_c/string.h"

/// Struct defined in msg/ArmStatus in the package g1_interfaces.
typedef struct g1_interfaces__msg__ArmStatus
{
  rosidl_runtime_c__String left;
  rosidl_runtime_c__String right;
} g1_interfaces__msg__ArmStatus;

// Struct for a sequence of g1_interfaces__msg__ArmStatus.
typedef struct g1_interfaces__msg__ArmStatus__Sequence
{
  g1_interfaces__msg__ArmStatus * data;
  /// The number of valid items in data
  size_t size;
  /// The number of allocated items in data
  size_t capacity;
} g1_interfaces__msg__ArmStatus__Sequence;

#ifdef __cplusplus
}
#endif

#endif  // G1_INTERFACES__MSG__DETAIL__ARM_STATUS__STRUCT_H_
