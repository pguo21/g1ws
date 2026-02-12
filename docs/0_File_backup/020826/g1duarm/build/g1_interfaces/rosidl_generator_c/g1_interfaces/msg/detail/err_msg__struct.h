// generated from rosidl_generator_c/resource/idl__struct.h.em
// with input from g1_interfaces:msg/ErrMsg.idl
// generated code does not contain a copyright notice

#ifndef G1_INTERFACES__MSG__DETAIL__ERR_MSG__STRUCT_H_
#define G1_INTERFACES__MSG__DETAIL__ERR_MSG__STRUCT_H_

#ifdef __cplusplus
extern "C"
{
#endif

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>


// Constants defined in the message

// Include directives for member types
// Member 'err_msg'
#include "rosidl_runtime_c/string.h"

/// Struct defined in msg/ErrMsg in the package g1_interfaces.
typedef struct g1_interfaces__msg__ErrMsg
{
  int32_t err_code;
  rosidl_runtime_c__String err_msg;
} g1_interfaces__msg__ErrMsg;

// Struct for a sequence of g1_interfaces__msg__ErrMsg.
typedef struct g1_interfaces__msg__ErrMsg__Sequence
{
  g1_interfaces__msg__ErrMsg * data;
  /// The number of valid items in data
  size_t size;
  /// The number of allocated items in data
  size_t capacity;
} g1_interfaces__msg__ErrMsg__Sequence;

#ifdef __cplusplus
}
#endif

#endif  // G1_INTERFACES__MSG__DETAIL__ERR_MSG__STRUCT_H_
