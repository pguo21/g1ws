// generated from rosidl_generator_c/resource/idl__struct.h.em
// with input from g1_interfaces:msg/TrajStatus.idl
// generated code does not contain a copyright notice

#ifndef G1_INTERFACES__MSG__DETAIL__TRAJ_STATUS__STRUCT_H_
#define G1_INTERFACES__MSG__DETAIL__TRAJ_STATUS__STRUCT_H_

#ifdef __cplusplus
extern "C"
{
#endif

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>


// Constants defined in the message

// Include directives for member types
// Member 'time_use'
#include "builtin_interfaces/msg/detail/duration__struct.h"
// Member 'joint_names'
#include "rosidl_runtime_c/string.h"
// Member 'joint_actual'
// Member 'joint_desired'
// Member 'joint_error'
#include "g1_interfaces/msg/detail/joint_quantity__struct.h"

/// Struct defined in msg/TrajStatus in the package g1_interfaces.
typedef struct g1_interfaces__msg__TrajStatus
{
  builtin_interfaces__msg__Duration time_use;
  rosidl_runtime_c__String__Sequence joint_names;
  g1_interfaces__msg__JointQuantity__Sequence joint_actual;
  g1_interfaces__msg__JointQuantity__Sequence joint_desired;
  g1_interfaces__msg__JointQuantity__Sequence joint_error;
} g1_interfaces__msg__TrajStatus;

// Struct for a sequence of g1_interfaces__msg__TrajStatus.
typedef struct g1_interfaces__msg__TrajStatus__Sequence
{
  g1_interfaces__msg__TrajStatus * data;
  /// The number of valid items in data
  size_t size;
  /// The number of allocated items in data
  size_t capacity;
} g1_interfaces__msg__TrajStatus__Sequence;

#ifdef __cplusplus
}
#endif

#endif  // G1_INTERFACES__MSG__DETAIL__TRAJ_STATUS__STRUCT_H_
