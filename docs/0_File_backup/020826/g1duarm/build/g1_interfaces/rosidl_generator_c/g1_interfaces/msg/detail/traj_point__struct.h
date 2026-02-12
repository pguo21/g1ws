// generated from rosidl_generator_c/resource/idl__struct.h.em
// with input from g1_interfaces:msg/TrajPoint.idl
// generated code does not contain a copyright notice

#ifndef G1_INTERFACES__MSG__DETAIL__TRAJ_POINT__STRUCT_H_
#define G1_INTERFACES__MSG__DETAIL__TRAJ_POINT__STRUCT_H_

#ifdef __cplusplus
extern "C"
{
#endif

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>


// Constants defined in the message

// Include directives for member types
// Member 'positions'
// Member 'velocities'
// Member 'accelerations'
#include "rosidl_runtime_c/primitives_sequence.h"
// Member 'time_from_start'
#include "builtin_interfaces/msg/detail/duration__struct.h"

/// Struct defined in msg/TrajPoint in the package g1_interfaces.
typedef struct g1_interfaces__msg__TrajPoint
{
  rosidl_runtime_c__double__Sequence positions;
  rosidl_runtime_c__double__Sequence velocities;
  rosidl_runtime_c__double__Sequence accelerations;
  builtin_interfaces__msg__Duration time_from_start;
} g1_interfaces__msg__TrajPoint;

// Struct for a sequence of g1_interfaces__msg__TrajPoint.
typedef struct g1_interfaces__msg__TrajPoint__Sequence
{
  g1_interfaces__msg__TrajPoint * data;
  /// The number of valid items in data
  size_t size;
  /// The number of allocated items in data
  size_t capacity;
} g1_interfaces__msg__TrajPoint__Sequence;

#ifdef __cplusplus
}
#endif

#endif  // G1_INTERFACES__MSG__DETAIL__TRAJ_POINT__STRUCT_H_
