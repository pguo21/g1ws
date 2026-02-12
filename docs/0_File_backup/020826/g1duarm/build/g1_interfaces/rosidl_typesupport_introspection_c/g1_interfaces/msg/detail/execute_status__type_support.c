// generated from rosidl_typesupport_introspection_c/resource/idl__type_support.c.em
// with input from g1_interfaces:msg/ExecuteStatus.idl
// generated code does not contain a copyright notice

#include <stddef.h>
#include "g1_interfaces/msg/detail/execute_status__rosidl_typesupport_introspection_c.h"
#include "g1_interfaces/msg/rosidl_typesupport_introspection_c__visibility_control.h"
#include "rosidl_typesupport_introspection_c/field_types.h"
#include "rosidl_typesupport_introspection_c/identifier.h"
#include "rosidl_typesupport_introspection_c/message_introspection.h"
#include "g1_interfaces/msg/detail/execute_status__functions.h"
#include "g1_interfaces/msg/detail/execute_status__struct.h"


// Include directives for member types
// Member `object_info`
#include "g1_interfaces/msg/object_info.h"
// Member `object_info`
#include "g1_interfaces/msg/detail/object_info__rosidl_typesupport_introspection_c.h"
// Member `info`
// Member `retryable`
#include "rosidl_runtime_c/string_functions.h"
// Member `err`
#include "g1_interfaces/msg/err_msg.h"
// Member `err`
#include "g1_interfaces/msg/detail/err_msg__rosidl_typesupport_introspection_c.h"
// Member `arm_states`
#include "g1_interfaces/msg/arm_states.h"
// Member `arm_states`
#include "g1_interfaces/msg/detail/arm_states__rosidl_typesupport_introspection_c.h"

#ifdef __cplusplus
extern "C"
{
#endif

void g1_interfaces__msg__ExecuteStatus__rosidl_typesupport_introspection_c__ExecuteStatus_init_function(
  void * message_memory, enum rosidl_runtime_c__message_initialization _init)
{
  // TODO(karsten1987): initializers are not yet implemented for typesupport c
  // see https://github.com/ros2/ros2/issues/397
  (void) _init;
  g1_interfaces__msg__ExecuteStatus__init(message_memory);
}

void g1_interfaces__msg__ExecuteStatus__rosidl_typesupport_introspection_c__ExecuteStatus_fini_function(void * message_memory)
{
  g1_interfaces__msg__ExecuteStatus__fini(message_memory);
}

static rosidl_typesupport_introspection_c__MessageMember g1_interfaces__msg__ExecuteStatus__rosidl_typesupport_introspection_c__ExecuteStatus_message_member_array[8] = {
  {
    "object_info",  // name
    rosidl_typesupport_introspection_c__ROS_TYPE_MESSAGE,  // type
    0,  // upper bound of string
    NULL,  // members of sub message (initialized later)
    false,  // is array
    0,  // array size
    false,  // is upper bound
    offsetof(g1_interfaces__msg__ExecuteStatus, object_info),  // bytes offset in struct
    NULL,  // default value
    NULL,  // size() function pointer
    NULL,  // get_const(index) function pointer
    NULL,  // get(index) function pointer
    NULL,  // fetch(index, &value) function pointer
    NULL,  // assign(index, value) function pointer
    NULL  // resize(index) function pointer
  },
  {
    "time_use",  // name
    rosidl_typesupport_introspection_c__ROS_TYPE_FLOAT,  // type
    0,  // upper bound of string
    NULL,  // members of sub message
    false,  // is array
    0,  // array size
    false,  // is upper bound
    offsetof(g1_interfaces__msg__ExecuteStatus, time_use),  // bytes offset in struct
    NULL,  // default value
    NULL,  // size() function pointer
    NULL,  // get_const(index) function pointer
    NULL,  // get(index) function pointer
    NULL,  // fetch(index, &value) function pointer
    NULL,  // assign(index, value) function pointer
    NULL  // resize(index) function pointer
  },
  {
    "info",  // name
    rosidl_typesupport_introspection_c__ROS_TYPE_STRING,  // type
    0,  // upper bound of string
    NULL,  // members of sub message
    false,  // is array
    0,  // array size
    false,  // is upper bound
    offsetof(g1_interfaces__msg__ExecuteStatus, info),  // bytes offset in struct
    NULL,  // default value
    NULL,  // size() function pointer
    NULL,  // get_const(index) function pointer
    NULL,  // get(index) function pointer
    NULL,  // fetch(index, &value) function pointer
    NULL,  // assign(index, value) function pointer
    NULL  // resize(index) function pointer
  },
  {
    "current_phase",  // name
    rosidl_typesupport_introspection_c__ROS_TYPE_UINT8,  // type
    0,  // upper bound of string
    NULL,  // members of sub message
    false,  // is array
    0,  // array size
    false,  // is upper bound
    offsetof(g1_interfaces__msg__ExecuteStatus, current_phase),  // bytes offset in struct
    NULL,  // default value
    NULL,  // size() function pointer
    NULL,  // get_const(index) function pointer
    NULL,  // get(index) function pointer
    NULL,  // fetch(index, &value) function pointer
    NULL,  // assign(index, value) function pointer
    NULL  // resize(index) function pointer
  },
  {
    "success",  // name
    rosidl_typesupport_introspection_c__ROS_TYPE_BOOLEAN,  // type
    0,  // upper bound of string
    NULL,  // members of sub message
    false,  // is array
    0,  // array size
    false,  // is upper bound
    offsetof(g1_interfaces__msg__ExecuteStatus, success),  // bytes offset in struct
    NULL,  // default value
    NULL,  // size() function pointer
    NULL,  // get_const(index) function pointer
    NULL,  // get(index) function pointer
    NULL,  // fetch(index, &value) function pointer
    NULL,  // assign(index, value) function pointer
    NULL  // resize(index) function pointer
  },
  {
    "err",  // name
    rosidl_typesupport_introspection_c__ROS_TYPE_MESSAGE,  // type
    0,  // upper bound of string
    NULL,  // members of sub message (initialized later)
    false,  // is array
    0,  // array size
    false,  // is upper bound
    offsetof(g1_interfaces__msg__ExecuteStatus, err),  // bytes offset in struct
    NULL,  // default value
    NULL,  // size() function pointer
    NULL,  // get_const(index) function pointer
    NULL,  // get(index) function pointer
    NULL,  // fetch(index, &value) function pointer
    NULL,  // assign(index, value) function pointer
    NULL  // resize(index) function pointer
  },
  {
    "arm_states",  // name
    rosidl_typesupport_introspection_c__ROS_TYPE_MESSAGE,  // type
    0,  // upper bound of string
    NULL,  // members of sub message (initialized later)
    false,  // is array
    0,  // array size
    false,  // is upper bound
    offsetof(g1_interfaces__msg__ExecuteStatus, arm_states),  // bytes offset in struct
    NULL,  // default value
    NULL,  // size() function pointer
    NULL,  // get_const(index) function pointer
    NULL,  // get(index) function pointer
    NULL,  // fetch(index, &value) function pointer
    NULL,  // assign(index, value) function pointer
    NULL  // resize(index) function pointer
  },
  {
    "retryable",  // name
    rosidl_typesupport_introspection_c__ROS_TYPE_STRING,  // type
    0,  // upper bound of string
    NULL,  // members of sub message
    false,  // is array
    0,  // array size
    false,  // is upper bound
    offsetof(g1_interfaces__msg__ExecuteStatus, retryable),  // bytes offset in struct
    NULL,  // default value
    NULL,  // size() function pointer
    NULL,  // get_const(index) function pointer
    NULL,  // get(index) function pointer
    NULL,  // fetch(index, &value) function pointer
    NULL,  // assign(index, value) function pointer
    NULL  // resize(index) function pointer
  }
};

static const rosidl_typesupport_introspection_c__MessageMembers g1_interfaces__msg__ExecuteStatus__rosidl_typesupport_introspection_c__ExecuteStatus_message_members = {
  "g1_interfaces__msg",  // message namespace
  "ExecuteStatus",  // message name
  8,  // number of fields
  sizeof(g1_interfaces__msg__ExecuteStatus),
  g1_interfaces__msg__ExecuteStatus__rosidl_typesupport_introspection_c__ExecuteStatus_message_member_array,  // message members
  g1_interfaces__msg__ExecuteStatus__rosidl_typesupport_introspection_c__ExecuteStatus_init_function,  // function to initialize message memory (memory has to be allocated)
  g1_interfaces__msg__ExecuteStatus__rosidl_typesupport_introspection_c__ExecuteStatus_fini_function  // function to terminate message instance (will not free memory)
};

// this is not const since it must be initialized on first access
// since C does not allow non-integral compile-time constants
static rosidl_message_type_support_t g1_interfaces__msg__ExecuteStatus__rosidl_typesupport_introspection_c__ExecuteStatus_message_type_support_handle = {
  0,
  &g1_interfaces__msg__ExecuteStatus__rosidl_typesupport_introspection_c__ExecuteStatus_message_members,
  get_message_typesupport_handle_function,
};

ROSIDL_TYPESUPPORT_INTROSPECTION_C_EXPORT_g1_interfaces
const rosidl_message_type_support_t *
ROSIDL_TYPESUPPORT_INTERFACE__MESSAGE_SYMBOL_NAME(rosidl_typesupport_introspection_c, g1_interfaces, msg, ExecuteStatus)() {
  g1_interfaces__msg__ExecuteStatus__rosidl_typesupport_introspection_c__ExecuteStatus_message_member_array[0].members_ =
    ROSIDL_TYPESUPPORT_INTERFACE__MESSAGE_SYMBOL_NAME(rosidl_typesupport_introspection_c, g1_interfaces, msg, ObjectInfo)();
  g1_interfaces__msg__ExecuteStatus__rosidl_typesupport_introspection_c__ExecuteStatus_message_member_array[5].members_ =
    ROSIDL_TYPESUPPORT_INTERFACE__MESSAGE_SYMBOL_NAME(rosidl_typesupport_introspection_c, g1_interfaces, msg, ErrMsg)();
  g1_interfaces__msg__ExecuteStatus__rosidl_typesupport_introspection_c__ExecuteStatus_message_member_array[6].members_ =
    ROSIDL_TYPESUPPORT_INTERFACE__MESSAGE_SYMBOL_NAME(rosidl_typesupport_introspection_c, g1_interfaces, msg, ArmStates)();
  if (!g1_interfaces__msg__ExecuteStatus__rosidl_typesupport_introspection_c__ExecuteStatus_message_type_support_handle.typesupport_identifier) {
    g1_interfaces__msg__ExecuteStatus__rosidl_typesupport_introspection_c__ExecuteStatus_message_type_support_handle.typesupport_identifier =
      rosidl_typesupport_introspection_c__identifier;
  }
  return &g1_interfaces__msg__ExecuteStatus__rosidl_typesupport_introspection_c__ExecuteStatus_message_type_support_handle;
}
#ifdef __cplusplus
}
#endif
