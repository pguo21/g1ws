// generated from rosidl_typesupport_introspection_c/resource/idl__type_support.c.em
// with input from g1_interfaces:msg/ExecuteMsg.idl
// generated code does not contain a copyright notice

#include <stddef.h>
#include "g1_interfaces/msg/detail/execute_msg__rosidl_typesupport_introspection_c.h"
#include "g1_interfaces/msg/rosidl_typesupport_introspection_c__visibility_control.h"
#include "rosidl_typesupport_introspection_c/field_types.h"
#include "rosidl_typesupport_introspection_c/identifier.h"
#include "rosidl_typesupport_introspection_c/message_introspection.h"
#include "g1_interfaces/msg/detail/execute_msg__functions.h"
#include "g1_interfaces/msg/detail/execute_msg__struct.h"


// Include directives for member types
// Member `plan_info`
#include "g1_interfaces/msg/plan_one_info.h"
// Member `plan_info`
#include "g1_interfaces/msg/detail/plan_one_info__rosidl_typesupport_introspection_c.h"

#ifdef __cplusplus
extern "C"
{
#endif

void g1_interfaces__msg__ExecuteMsg__rosidl_typesupport_introspection_c__ExecuteMsg_init_function(
  void * message_memory, enum rosidl_runtime_c__message_initialization _init)
{
  // TODO(karsten1987): initializers are not yet implemented for typesupport c
  // see https://github.com/ros2/ros2/issues/397
  (void) _init;
  g1_interfaces__msg__ExecuteMsg__init(message_memory);
}

void g1_interfaces__msg__ExecuteMsg__rosidl_typesupport_introspection_c__ExecuteMsg_fini_function(void * message_memory)
{
  g1_interfaces__msg__ExecuteMsg__fini(message_memory);
}

static rosidl_typesupport_introspection_c__MessageMember g1_interfaces__msg__ExecuteMsg__rosidl_typesupport_introspection_c__ExecuteMsg_message_member_array[2] = {
  {
    "success",  // name
    rosidl_typesupport_introspection_c__ROS_TYPE_BOOLEAN,  // type
    0,  // upper bound of string
    NULL,  // members of sub message
    false,  // is array
    0,  // array size
    false,  // is upper bound
    offsetof(g1_interfaces__msg__ExecuteMsg, success),  // bytes offset in struct
    NULL,  // default value
    NULL,  // size() function pointer
    NULL,  // get_const(index) function pointer
    NULL,  // get(index) function pointer
    NULL,  // fetch(index, &value) function pointer
    NULL,  // assign(index, value) function pointer
    NULL  // resize(index) function pointer
  },
  {
    "plan_info",  // name
    rosidl_typesupport_introspection_c__ROS_TYPE_MESSAGE,  // type
    0,  // upper bound of string
    NULL,  // members of sub message (initialized later)
    false,  // is array
    0,  // array size
    false,  // is upper bound
    offsetof(g1_interfaces__msg__ExecuteMsg, plan_info),  // bytes offset in struct
    NULL,  // default value
    NULL,  // size() function pointer
    NULL,  // get_const(index) function pointer
    NULL,  // get(index) function pointer
    NULL,  // fetch(index, &value) function pointer
    NULL,  // assign(index, value) function pointer
    NULL  // resize(index) function pointer
  }
};

static const rosidl_typesupport_introspection_c__MessageMembers g1_interfaces__msg__ExecuteMsg__rosidl_typesupport_introspection_c__ExecuteMsg_message_members = {
  "g1_interfaces__msg",  // message namespace
  "ExecuteMsg",  // message name
  2,  // number of fields
  sizeof(g1_interfaces__msg__ExecuteMsg),
  g1_interfaces__msg__ExecuteMsg__rosidl_typesupport_introspection_c__ExecuteMsg_message_member_array,  // message members
  g1_interfaces__msg__ExecuteMsg__rosidl_typesupport_introspection_c__ExecuteMsg_init_function,  // function to initialize message memory (memory has to be allocated)
  g1_interfaces__msg__ExecuteMsg__rosidl_typesupport_introspection_c__ExecuteMsg_fini_function  // function to terminate message instance (will not free memory)
};

// this is not const since it must be initialized on first access
// since C does not allow non-integral compile-time constants
static rosidl_message_type_support_t g1_interfaces__msg__ExecuteMsg__rosidl_typesupport_introspection_c__ExecuteMsg_message_type_support_handle = {
  0,
  &g1_interfaces__msg__ExecuteMsg__rosidl_typesupport_introspection_c__ExecuteMsg_message_members,
  get_message_typesupport_handle_function,
};

ROSIDL_TYPESUPPORT_INTROSPECTION_C_EXPORT_g1_interfaces
const rosidl_message_type_support_t *
ROSIDL_TYPESUPPORT_INTERFACE__MESSAGE_SYMBOL_NAME(rosidl_typesupport_introspection_c, g1_interfaces, msg, ExecuteMsg)() {
  g1_interfaces__msg__ExecuteMsg__rosidl_typesupport_introspection_c__ExecuteMsg_message_member_array[1].members_ =
    ROSIDL_TYPESUPPORT_INTERFACE__MESSAGE_SYMBOL_NAME(rosidl_typesupport_introspection_c, g1_interfaces, msg, PlanOneInfo)();
  if (!g1_interfaces__msg__ExecuteMsg__rosidl_typesupport_introspection_c__ExecuteMsg_message_type_support_handle.typesupport_identifier) {
    g1_interfaces__msg__ExecuteMsg__rosidl_typesupport_introspection_c__ExecuteMsg_message_type_support_handle.typesupport_identifier =
      rosidl_typesupport_introspection_c__identifier;
  }
  return &g1_interfaces__msg__ExecuteMsg__rosidl_typesupport_introspection_c__ExecuteMsg_message_type_support_handle;
}
#ifdef __cplusplus
}
#endif
