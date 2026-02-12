// generated from rosidl_typesupport_introspection_c/resource/idl__type_support.c.em
// with input from g1_interfaces:msg/PlanTargets.idl
// generated code does not contain a copyright notice

#include <stddef.h>
#include "g1_interfaces/msg/detail/plan_targets__rosidl_typesupport_introspection_c.h"
#include "g1_interfaces/msg/rosidl_typesupport_introspection_c__visibility_control.h"
#include "rosidl_typesupport_introspection_c/field_types.h"
#include "rosidl_typesupport_introspection_c/identifier.h"
#include "rosidl_typesupport_introspection_c/message_introspection.h"
#include "g1_interfaces/msg/detail/plan_targets__functions.h"
#include "g1_interfaces/msg/detail/plan_targets__struct.h"


// Include directives for member types
// Member `action_type`
// Member `arm`
#include "rosidl_runtime_c/string_functions.h"
// Member `action_comp`
#include "g1_interfaces/msg/action_comp.h"
// Member `action_comp`
#include "g1_interfaces/msg/detail/action_comp__rosidl_typesupport_introspection_c.h"
// Member `targets`
#include "g1_interfaces/msg/plan_target.h"
// Member `targets`
#include "g1_interfaces/msg/detail/plan_target__rosidl_typesupport_introspection_c.h"

#ifdef __cplusplus
extern "C"
{
#endif

void g1_interfaces__msg__PlanTargets__rosidl_typesupport_introspection_c__PlanTargets_init_function(
  void * message_memory, enum rosidl_runtime_c__message_initialization _init)
{
  // TODO(karsten1987): initializers are not yet implemented for typesupport c
  // see https://github.com/ros2/ros2/issues/397
  (void) _init;
  g1_interfaces__msg__PlanTargets__init(message_memory);
}

void g1_interfaces__msg__PlanTargets__rosidl_typesupport_introspection_c__PlanTargets_fini_function(void * message_memory)
{
  g1_interfaces__msg__PlanTargets__fini(message_memory);
}

size_t g1_interfaces__msg__PlanTargets__rosidl_typesupport_introspection_c__size_function__PlanTargets__targets(
  const void * untyped_member)
{
  const g1_interfaces__msg__PlanTarget__Sequence * member =
    (const g1_interfaces__msg__PlanTarget__Sequence *)(untyped_member);
  return member->size;
}

const void * g1_interfaces__msg__PlanTargets__rosidl_typesupport_introspection_c__get_const_function__PlanTargets__targets(
  const void * untyped_member, size_t index)
{
  const g1_interfaces__msg__PlanTarget__Sequence * member =
    (const g1_interfaces__msg__PlanTarget__Sequence *)(untyped_member);
  return &member->data[index];
}

void * g1_interfaces__msg__PlanTargets__rosidl_typesupport_introspection_c__get_function__PlanTargets__targets(
  void * untyped_member, size_t index)
{
  g1_interfaces__msg__PlanTarget__Sequence * member =
    (g1_interfaces__msg__PlanTarget__Sequence *)(untyped_member);
  return &member->data[index];
}

void g1_interfaces__msg__PlanTargets__rosidl_typesupport_introspection_c__fetch_function__PlanTargets__targets(
  const void * untyped_member, size_t index, void * untyped_value)
{
  const g1_interfaces__msg__PlanTarget * item =
    ((const g1_interfaces__msg__PlanTarget *)
    g1_interfaces__msg__PlanTargets__rosidl_typesupport_introspection_c__get_const_function__PlanTargets__targets(untyped_member, index));
  g1_interfaces__msg__PlanTarget * value =
    (g1_interfaces__msg__PlanTarget *)(untyped_value);
  *value = *item;
}

void g1_interfaces__msg__PlanTargets__rosidl_typesupport_introspection_c__assign_function__PlanTargets__targets(
  void * untyped_member, size_t index, const void * untyped_value)
{
  g1_interfaces__msg__PlanTarget * item =
    ((g1_interfaces__msg__PlanTarget *)
    g1_interfaces__msg__PlanTargets__rosidl_typesupport_introspection_c__get_function__PlanTargets__targets(untyped_member, index));
  const g1_interfaces__msg__PlanTarget * value =
    (const g1_interfaces__msg__PlanTarget *)(untyped_value);
  *item = *value;
}

bool g1_interfaces__msg__PlanTargets__rosidl_typesupport_introspection_c__resize_function__PlanTargets__targets(
  void * untyped_member, size_t size)
{
  g1_interfaces__msg__PlanTarget__Sequence * member =
    (g1_interfaces__msg__PlanTarget__Sequence *)(untyped_member);
  g1_interfaces__msg__PlanTarget__Sequence__fini(member);
  return g1_interfaces__msg__PlanTarget__Sequence__init(member, size);
}

static rosidl_typesupport_introspection_c__MessageMember g1_interfaces__msg__PlanTargets__rosidl_typesupport_introspection_c__PlanTargets_message_member_array[4] = {
  {
    "action_type",  // name
    rosidl_typesupport_introspection_c__ROS_TYPE_STRING,  // type
    0,  // upper bound of string
    NULL,  // members of sub message
    false,  // is array
    0,  // array size
    false,  // is upper bound
    offsetof(g1_interfaces__msg__PlanTargets, action_type),  // bytes offset in struct
    NULL,  // default value
    NULL,  // size() function pointer
    NULL,  // get_const(index) function pointer
    NULL,  // get(index) function pointer
    NULL,  // fetch(index, &value) function pointer
    NULL,  // assign(index, value) function pointer
    NULL  // resize(index) function pointer
  },
  {
    "arm",  // name
    rosidl_typesupport_introspection_c__ROS_TYPE_STRING,  // type
    0,  // upper bound of string
    NULL,  // members of sub message
    false,  // is array
    0,  // array size
    false,  // is upper bound
    offsetof(g1_interfaces__msg__PlanTargets, arm),  // bytes offset in struct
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
    offsetof(g1_interfaces__msg__PlanTargets, action_comp),  // bytes offset in struct
    NULL,  // default value
    NULL,  // size() function pointer
    NULL,  // get_const(index) function pointer
    NULL,  // get(index) function pointer
    NULL,  // fetch(index, &value) function pointer
    NULL,  // assign(index, value) function pointer
    NULL  // resize(index) function pointer
  },
  {
    "targets",  // name
    rosidl_typesupport_introspection_c__ROS_TYPE_MESSAGE,  // type
    0,  // upper bound of string
    NULL,  // members of sub message (initialized later)
    true,  // is array
    0,  // array size
    false,  // is upper bound
    offsetof(g1_interfaces__msg__PlanTargets, targets),  // bytes offset in struct
    NULL,  // default value
    g1_interfaces__msg__PlanTargets__rosidl_typesupport_introspection_c__size_function__PlanTargets__targets,  // size() function pointer
    g1_interfaces__msg__PlanTargets__rosidl_typesupport_introspection_c__get_const_function__PlanTargets__targets,  // get_const(index) function pointer
    g1_interfaces__msg__PlanTargets__rosidl_typesupport_introspection_c__get_function__PlanTargets__targets,  // get(index) function pointer
    g1_interfaces__msg__PlanTargets__rosidl_typesupport_introspection_c__fetch_function__PlanTargets__targets,  // fetch(index, &value) function pointer
    g1_interfaces__msg__PlanTargets__rosidl_typesupport_introspection_c__assign_function__PlanTargets__targets,  // assign(index, value) function pointer
    g1_interfaces__msg__PlanTargets__rosidl_typesupport_introspection_c__resize_function__PlanTargets__targets  // resize(index) function pointer
  }
};

static const rosidl_typesupport_introspection_c__MessageMembers g1_interfaces__msg__PlanTargets__rosidl_typesupport_introspection_c__PlanTargets_message_members = {
  "g1_interfaces__msg",  // message namespace
  "PlanTargets",  // message name
  4,  // number of fields
  sizeof(g1_interfaces__msg__PlanTargets),
  g1_interfaces__msg__PlanTargets__rosidl_typesupport_introspection_c__PlanTargets_message_member_array,  // message members
  g1_interfaces__msg__PlanTargets__rosidl_typesupport_introspection_c__PlanTargets_init_function,  // function to initialize message memory (memory has to be allocated)
  g1_interfaces__msg__PlanTargets__rosidl_typesupport_introspection_c__PlanTargets_fini_function  // function to terminate message instance (will not free memory)
};

// this is not const since it must be initialized on first access
// since C does not allow non-integral compile-time constants
static rosidl_message_type_support_t g1_interfaces__msg__PlanTargets__rosidl_typesupport_introspection_c__PlanTargets_message_type_support_handle = {
  0,
  &g1_interfaces__msg__PlanTargets__rosidl_typesupport_introspection_c__PlanTargets_message_members,
  get_message_typesupport_handle_function,
};

ROSIDL_TYPESUPPORT_INTROSPECTION_C_EXPORT_g1_interfaces
const rosidl_message_type_support_t *
ROSIDL_TYPESUPPORT_INTERFACE__MESSAGE_SYMBOL_NAME(rosidl_typesupport_introspection_c, g1_interfaces, msg, PlanTargets)() {
  g1_interfaces__msg__PlanTargets__rosidl_typesupport_introspection_c__PlanTargets_message_member_array[2].members_ =
    ROSIDL_TYPESUPPORT_INTERFACE__MESSAGE_SYMBOL_NAME(rosidl_typesupport_introspection_c, g1_interfaces, msg, ActionComp)();
  g1_interfaces__msg__PlanTargets__rosidl_typesupport_introspection_c__PlanTargets_message_member_array[3].members_ =
    ROSIDL_TYPESUPPORT_INTERFACE__MESSAGE_SYMBOL_NAME(rosidl_typesupport_introspection_c, g1_interfaces, msg, PlanTarget)();
  if (!g1_interfaces__msg__PlanTargets__rosidl_typesupport_introspection_c__PlanTargets_message_type_support_handle.typesupport_identifier) {
    g1_interfaces__msg__PlanTargets__rosidl_typesupport_introspection_c__PlanTargets_message_type_support_handle.typesupport_identifier =
      rosidl_typesupport_introspection_c__identifier;
  }
  return &g1_interfaces__msg__PlanTargets__rosidl_typesupport_introspection_c__PlanTargets_message_type_support_handle;
}
#ifdef __cplusplus
}
#endif
