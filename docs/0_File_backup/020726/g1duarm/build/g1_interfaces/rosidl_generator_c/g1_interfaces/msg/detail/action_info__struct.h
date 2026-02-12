// generated from rosidl_generator_c/resource/idl__struct.h.em
// with input from g1_interfaces:msg/ActionInfo.idl
// generated code does not contain a copyright notice

#ifndef G1_INTERFACES__MSG__DETAIL__ACTION_INFO__STRUCT_H_
#define G1_INTERFACES__MSG__DETAIL__ACTION_INFO__STRUCT_H_

#ifdef __cplusplus
extern "C"
{
#endif

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>


// Constants defined in the message

/// Struct defined in msg/ActionInfo in the package g1_interfaces.
typedef struct g1_interfaces__msg__ActionInfo
{
  int32_t scene_id;
  int32_t stage_id;
  int32_t op_id;
} g1_interfaces__msg__ActionInfo;

// Struct for a sequence of g1_interfaces__msg__ActionInfo.
typedef struct g1_interfaces__msg__ActionInfo__Sequence
{
  g1_interfaces__msg__ActionInfo * data;
  /// The number of valid items in data
  size_t size;
  /// The number of allocated items in data
  size_t capacity;
} g1_interfaces__msg__ActionInfo__Sequence;

#ifdef __cplusplus
}
#endif

#endif  // G1_INTERFACES__MSG__DETAIL__ACTION_INFO__STRUCT_H_
