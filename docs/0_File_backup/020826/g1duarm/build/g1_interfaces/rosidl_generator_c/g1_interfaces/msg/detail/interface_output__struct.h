// generated from rosidl_generator_c/resource/idl__struct.h.em
// with input from g1_interfaces:msg/InterfaceOutput.idl
// generated code does not contain a copyright notice

#ifndef G1_INTERFACES__MSG__DETAIL__INTERFACE_OUTPUT__STRUCT_H_
#define G1_INTERFACES__MSG__DETAIL__INTERFACE_OUTPUT__STRUCT_H_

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
// Member 'task_type'
// Member 'arm_num'
#include "rosidl_runtime_c/string.h"
// Member 'grasp_targets'
#include "g1_interfaces/msg/detail/grasp_target__struct.h"
// Member 'place_targets'
#include "g1_interfaces/msg/detail/place_target__struct.h"

/// Struct defined in msg/InterfaceOutput in the package g1_interfaces.
typedef struct g1_interfaces__msg__InterfaceOutput
{
  std_msgs__msg__Header header;
  int32_t scene_id;
  rosidl_runtime_c__String task_type;
  rosidl_runtime_c__String arm_num;
  g1_interfaces__msg__GraspTarget__Sequence grasp_targets;
  g1_interfaces__msg__PlaceTarget__Sequence place_targets;
} g1_interfaces__msg__InterfaceOutput;

// Struct for a sequence of g1_interfaces__msg__InterfaceOutput.
typedef struct g1_interfaces__msg__InterfaceOutput__Sequence
{
  g1_interfaces__msg__InterfaceOutput * data;
  /// The number of valid items in data
  size_t size;
  /// The number of allocated items in data
  size_t capacity;
} g1_interfaces__msg__InterfaceOutput__Sequence;

#ifdef __cplusplus
}
#endif

#endif  // G1_INTERFACES__MSG__DETAIL__INTERFACE_OUTPUT__STRUCT_H_
