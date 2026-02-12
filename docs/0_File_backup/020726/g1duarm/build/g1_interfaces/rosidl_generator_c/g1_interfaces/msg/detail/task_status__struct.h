// generated from rosidl_generator_c/resource/idl__struct.h.em
// with input from g1_interfaces:msg/TaskStatus.idl
// generated code does not contain a copyright notice

#ifndef G1_INTERFACES__MSG__DETAIL__TASK_STATUS__STRUCT_H_
#define G1_INTERFACES__MSG__DETAIL__TASK_STATUS__STRUCT_H_

#ifdef __cplusplus
extern "C"
{
#endif

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>


// Constants defined in the message

// Include directives for member types
// Member 'status_msg'
#include "rosidl_runtime_c/string.h"

/// Struct defined in msg/TaskStatus in the package g1_interfaces.
typedef struct g1_interfaces__msg__TaskStatus
{
  float process_time;
  int32_t object_completed;
  int32_t objects_total;
  rosidl_runtime_c__String status_msg;
} g1_interfaces__msg__TaskStatus;

// Struct for a sequence of g1_interfaces__msg__TaskStatus.
typedef struct g1_interfaces__msg__TaskStatus__Sequence
{
  g1_interfaces__msg__TaskStatus * data;
  /// The number of valid items in data
  size_t size;
  /// The number of allocated items in data
  size_t capacity;
} g1_interfaces__msg__TaskStatus__Sequence;

#ifdef __cplusplus
}
#endif

#endif  // G1_INTERFACES__MSG__DETAIL__TASK_STATUS__STRUCT_H_
