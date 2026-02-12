// generated from rosidl_typesupport_introspection_c/resource/idl__type_support.c.em
// with input from g1_interfaces:msg/IKJointsComp.idl
// generated code does not contain a copyright notice

#include <stddef.h>
#include "g1_interfaces/msg/detail/ik_joints_comp__rosidl_typesupport_introspection_c.h"
#include "g1_interfaces/msg/rosidl_typesupport_introspection_c__visibility_control.h"
#include "rosidl_typesupport_introspection_c/field_types.h"
#include "rosidl_typesupport_introspection_c/identifier.h"
#include "rosidl_typesupport_introspection_c/message_introspection.h"
#include "g1_interfaces/msg/detail/ik_joints_comp__functions.h"
#include "g1_interfaces/msg/detail/ik_joints_comp__struct.h"


// Include directives for member types
// Member `action_comp`
#include "g1_interfaces/msg/action_comp.h"
// Member `action_comp`
#include "g1_interfaces/msg/detail/action_comp__rosidl_typesupport_introspection_c.h"

#ifdef __cplusplus
extern "C"
{
#endif

void g1_interfaces__msg__IKJointsComp__rosidl_typesupport_introspection_c__IKJointsComp_init_function(
  void * message_memory, enum rosidl_runtime_c__message_initialization _init)
{
  // TODO(karsten1987): initializers are not yet implemented for typesupport c
  // see https://github.com/ros2/ros2/issues/397
  (void) _init;
  g1_interfaces__msg__IKJointsComp__init(message_memory);
}

void g1_interfaces__msg__IKJointsComp__rosidl_typesupport_introspection_c__IKJointsComp_fini_function(void * message_memory)
{
  g1_interfaces__msg__IKJointsComp__fini(message_memory);
}

static rosidl_typesupport_introspection_c__MessageMember g1_interfaces__msg__IKJointsComp__rosidl_typesupport_introspection_c__IKJointsComp_message_member_array[6] = {
  {
    "cost_displ",  // name
    rosidl_typesupport_introspection_c__ROS_TYPE_DOUBLE,  // type
    0,  // upper bound of string
    NULL,  // members of sub message
    false,  // is array
    0,  // array size
    false,  // is upper bound
    offsetof(g1_interfaces__msg__IKJointsComp, cost_displ),  // bytes offset in struct
    NULL,  // default value
    NULL,  // size() function pointer
    NULL,  // get_const(index) function pointer
    NULL,  // get(index) function pointer
    NULL,  // fetch(index, &value) function pointer
    NULL,  // assign(index, value) function pointer
    NULL  // resize(index) function pointer
  },
  {
    "cost_limit",  // name
    rosidl_typesupport_introspection_c__ROS_TYPE_DOUBLE,  // type
    0,  // upper bound of string
    NULL,  // members of sub message
    false,  // is array
    0,  // array size
    false,  // is upper bound
    offsetof(g1_interfaces__msg__IKJointsComp, cost_limit),  // bytes offset in struct
    NULL,  // default value
    NULL,  // size() function pointer
    NULL,  // get_const(index) function pointer
    NULL,  // get(index) function pointer
    NULL,  // fetch(index, &value) function pointer
    NULL,  // assign(index, value) function pointer
    NULL  // resize(index) function pointer
  },
  {
    "cost_manip",  // name
    rosidl_typesupport_introspection_c__ROS_TYPE_DOUBLE,  // type
    0,  // upper bound of string
    NULL,  // members of sub message
    false,  // is array
    0,  // array size
    false,  // is upper bound
    offsetof(g1_interfaces__msg__IKJointsComp, cost_manip),  // bytes offset in struct
    NULL,  // default value
    NULL,  // size() function pointer
    NULL,  // get_const(index) function pointer
    NULL,  // get(index) function pointer
    NULL,  // fetch(index, &value) function pointer
    NULL,  // assign(index, value) function pointer
    NULL  // resize(index) function pointer
  },
  {
    "cost_flip",  // name
    rosidl_typesupport_introspection_c__ROS_TYPE_DOUBLE,  // type
    0,  // upper bound of string
    NULL,  // members of sub message
    false,  // is array
    0,  // array size
    false,  // is upper bound
    offsetof(g1_interfaces__msg__IKJointsComp, cost_flip),  // bytes offset in struct
    NULL,  // default value
    NULL,  // size() function pointer
    NULL,  // get_const(index) function pointer
    NULL,  // get(index) function pointer
    NULL,  // fetch(index, &value) function pointer
    NULL,  // assign(index, value) function pointer
    NULL  // resize(index) function pointer
  },
  {
    "cost_total",  // name
    rosidl_typesupport_introspection_c__ROS_TYPE_DOUBLE,  // type
    0,  // upper bound of string
    NULL,  // members of sub message
    false,  // is array
    0,  // array size
    false,  // is upper bound
    offsetof(g1_interfaces__msg__IKJointsComp, cost_total),  // bytes offset in struct
    NULL,  // default value
    NULL,  // size() function pointer
    NULL,  // get_const(index) function pointer
    NULL,  // get(index) function pointer
    NULL,  // fetch(index, &value) function pointer
    NULL,  // assign(index, value) function pointer
    NULL  // resize(index) function pointer
  },
  {
    "action_comp",  // name
    rosidl_typesupport_introspection_c__ROS_TYPE_MESSAGE,  // type
    0,  // upper bound of string
    NULL,  // members of sub message (initialized later)
    false,  // is array
    0,  // array size
    false,  // is upper bound
    offsetof(g1_interfaces__msg__IKJointsComp, action_comp),  // bytes offset in struct
    NULL,  // default value
    NULL,  // size() function pointer
    NULL,  // get_const(index) function pointer
    NULL,  // get(index) function pointer
    NULL,  // fetch(index, &value) function pointer
    NULL,  // assign(index, value) function pointer
    NULL  // resize(index) function pointer
  }
};

static const rosidl_typesupport_introspection_c__MessageMembers g1_interfaces__msg__IKJointsComp__rosidl_typesupport_introspection_c__IKJointsComp_message_members = {
  "g1_interfaces__msg",  // message namespace
  "IKJointsComp",  // message name
  6,  // number of fields
  sizeof(g1_interfaces__msg__IKJointsComp),
  g1_interfaces__msg__IKJointsComp__rosidl_typesupport_introspection_c__IKJointsComp_message_member_array,  // message members
  g1_interfaces__msg__IKJointsComp__rosidl_typesupport_introspection_c__IKJointsComp_init_function,  // function to initialize message memory (memory has to be allocated)
  g1_interfaces__msg__IKJointsComp__rosidl_typesupport_introspection_c__IKJointsComp_fini_function  // function to terminate message instance (will not free memory)
};

// this is not const since it must be initialized on first access
// since C does not allow non-integral compile-time constants
static rosidl_message_type_support_t g1_interfaces__msg__IKJointsComp__rosidl_typesupport_introspection_c__IKJointsComp_message_type_support_handle = {
  0,
  &g1_interfaces__msg__IKJointsComp__rosidl_typesupport_introspection_c__IKJointsComp_message_members,
  get_message_typesupport_handle_function,
};

ROSIDL_TYPESUPPORT_INTROSPECTION_C_EXPORT_g1_interfaces
const rosidl_message_type_support_t *
ROSIDL_TYPESUPPORT_INTERFACE__MESSAGE_SYMBOL_NAME(rosidl_typesupport_introspection_c, g1_interfaces, msg, IKJointsComp)() {
  g1_interfaces__msg__IKJointsComp__rosidl_typesupport_introspection_c__IKJointsComp_message_member_array[5].members_ =
    ROSIDL_TYPESUPPORT_INTERFACE__MESSAGE_SYMBOL_NAME(rosidl_typesupport_introspection_c, g1_interfaces, msg, ActionComp)();
  if (!g1_interfaces__msg__IKJointsComp__rosidl_typesupport_introspection_c__IKJointsComp_message_type_support_handle.typesupport_identifier) {
    g1_interfaces__msg__IKJointsComp__rosidl_typesupport_introspection_c__IKJointsComp_message_type_support_handle.typesupport_identifier =
      rosidl_typesupport_introspection_c__identifier;
  }
  return &g1_interfaces__msg__IKJointsComp__rosidl_typesupport_introspection_c__IKJointsComp_message_type_support_handle;
}
#ifdef __cplusplus
}
#endif
