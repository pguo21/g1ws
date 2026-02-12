// generated from rosidl_generator_c/resource/idl__struct.h.em
// with input from g1_interfaces:srv/Back2HomeState.idl
// generated code does not contain a copyright notice

#ifndef G1_INTERFACES__SRV__DETAIL__BACK2_HOME_STATE__STRUCT_H_
#define G1_INTERFACES__SRV__DETAIL__BACK2_HOME_STATE__STRUCT_H_

#ifdef __cplusplus
extern "C"
{
#endif

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>


// Constants defined in the message

/// Struct defined in srv/Back2HomeState in the package g1_interfaces.
typedef struct g1_interfaces__srv__Back2HomeState_Request
{
  uint8_t structure_needs_at_least_one_member;
} g1_interfaces__srv__Back2HomeState_Request;

// Struct for a sequence of g1_interfaces__srv__Back2HomeState_Request.
typedef struct g1_interfaces__srv__Back2HomeState_Request__Sequence
{
  g1_interfaces__srv__Back2HomeState_Request * data;
  /// The number of valid items in data
  size_t size;
  /// The number of allocated items in data
  size_t capacity;
} g1_interfaces__srv__Back2HomeState_Request__Sequence;


// Constants defined in the message

// Include directives for member types
// Member 'message'
#include "rosidl_runtime_c/string.h"

/// Struct defined in srv/Back2HomeState in the package g1_interfaces.
typedef struct g1_interfaces__srv__Back2HomeState_Response
{
  bool success;
  rosidl_runtime_c__String message;
} g1_interfaces__srv__Back2HomeState_Response;

// Struct for a sequence of g1_interfaces__srv__Back2HomeState_Response.
typedef struct g1_interfaces__srv__Back2HomeState_Response__Sequence
{
  g1_interfaces__srv__Back2HomeState_Response * data;
  /// The number of valid items in data
  size_t size;
  /// The number of allocated items in data
  size_t capacity;
} g1_interfaces__srv__Back2HomeState_Response__Sequence;

#ifdef __cplusplus
}
#endif

#endif  // G1_INTERFACES__SRV__DETAIL__BACK2_HOME_STATE__STRUCT_H_
