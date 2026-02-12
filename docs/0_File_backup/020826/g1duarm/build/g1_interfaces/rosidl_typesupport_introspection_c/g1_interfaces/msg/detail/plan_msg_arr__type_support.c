// generated from rosidl_typesupport_introspection_c/resource/idl__type_support.c.em
// with input from g1_interfaces:msg/PlanMsgArr.idl
// generated code does not contain a copyright notice

#include <stddef.h>
#include "g1_interfaces/msg/detail/plan_msg_arr__rosidl_typesupport_introspection_c.h"
#include "g1_interfaces/msg/rosidl_typesupport_introspection_c__visibility_control.h"
#include "rosidl_typesupport_introspection_c/field_types.h"
#include "rosidl_typesupport_introspection_c/identifier.h"
#include "rosidl_typesupport_introspection_c/message_introspection.h"
#include "g1_interfaces/msg/detail/plan_msg_arr__functions.h"
#include "g1_interfaces/msg/detail/plan_msg_arr__struct.h"


// Include directives for member types
// Member `plans`
#include "g1_interfaces/msg/plan_msg.h"
// Member `plans`
#include "g1_interfaces/msg/detail/plan_msg__rosidl_typesupport_introspection_c.h"

#ifdef __cplusplus
extern "C"
{
#endif

void g1_interfaces__msg__PlanMsgArr__rosidl_typesupport_introspection_c__PlanMsgArr_init_function(
  void * message_memory, enum rosidl_runtime_c__message_initialization _init)
{
  // TODO(karsten1987): initializers are not yet implemented for typesupport c
  // see https://github.com/ros2/ros2/issues/397
  (void) _init;
  g1_interfaces__msg__PlanMsgArr__init(message_memory);
}

void g1_interfaces__msg__PlanMsgArr__rosidl_typesupport_introspection_c__PlanMsgArr_fini_function(void * message_memory)
{
  g1_interfaces__msg__PlanMsgArr__fini(message_memory);
}

size_t g1_interfaces__msg__PlanMsgArr__rosidl_typesupport_introspection_c__size_function__PlanMsgArr__plans(
  const void * untyped_member)
{
  const g1_interfaces__msg__PlanMsg__Sequence * member =
    (const g1_interfaces__msg__PlanMsg__Sequence *)(untyped_member);
  return member->size;
}

const void * g1_interfaces__msg__PlanMsgArr__rosidl_typesupport_introspection_c__get_const_function__PlanMsgArr__plans(
  const void * untyped_member, size_t index)
{
  const g1_interfaces__msg__PlanMsg__Sequence * member =
    (const g1_interfaces__msg__PlanMsg__Sequence *)(untyped_member);
  return &member->data[index];
}

void * g1_interfaces__msg__PlanMsgArr__rosidl_typesupport_introspection_c__get_function__PlanMsgArr__plans(
  void * untyped_member, size_t index)
{
  g1_interfaces__msg__PlanMsg__Sequence * member =
    (g1_interfaces__msg__PlanMsg__Sequence *)(untyped_member);
  return &member->data[index];
}

void g1_interfaces__msg__PlanMsgArr__rosidl_typesupport_introspection_c__fetch_function__PlanMsgArr__plans(
  const void * untyped_member, size_t index, void * untyped_value)
{
  const g1_interfaces__msg__PlanMsg * item =
    ((const g1_interfaces__msg__PlanMsg *)
    g1_interfaces__msg__PlanMsgArr__rosidl_typesupport_introspection_c__get_const_function__PlanMsgArr__plans(untyped_member, index));
  g1_interfaces__msg__PlanMsg * value =
    (g1_interfaces__msg__PlanMsg *)(untyped_value);
  *value = *item;
}

void g1_interfaces__msg__PlanMsgArr__rosidl_typesupport_introspection_c__assign_function__PlanMsgArr__plans(
  void * untyped_member, size_t index, const void * untyped_value)
{
  g1_interfaces__msg__PlanMsg * item =
    ((g1_interfaces__msg__PlanMsg *)
    g1_interfaces__msg__PlanMsgArr__rosidl_typesupport_introspection_c__get_function__PlanMsgArr__plans(untyped_member, index));
  const g1_interfaces__msg__PlanMsg * value =
    (const g1_interfaces__msg__PlanMsg *)(untyped_value);
  *item = *value;
}

bool g1_interfaces__msg__PlanMsgArr__rosidl_typesupport_introspection_c__resize_function__PlanMsgArr__plans(
  void * untyped_member, size_t size)
{
  g1_interfaces__msg__PlanMsg__Sequence * member =
    (g1_interfaces__msg__PlanMsg__Sequence *)(untyped_member);
  g1_interfaces__msg__PlanMsg__Sequence__fini(member);
  return g1_interfaces__msg__PlanMsg__Sequence__init(member, size);
}

static rosidl_typesupport_introspection_c__MessageMember g1_interfaces__msg__PlanMsgArr__rosidl_typesupport_introspection_c__PlanMsgArr_message_member_array[1] = {
  {
    "plans",  // name
    rosidl_typesupport_introspection_c__ROS_TYPE_MESSAGE,  // type
    0,  // upper bound of string
    NULL,  // members of sub message (initialized later)
    true,  // is array
    0,  // array size
    false,  // is upper bound
    offsetof(g1_interfaces__msg__PlanMsgArr, plans),  // bytes offset in struct
    NULL,  // default value
    g1_interfaces__msg__PlanMsgArr__rosidl_typesupport_introspection_c__size_function__PlanMsgArr__plans,  // size() function pointer
    g1_interfaces__msg__PlanMsgArr__rosidl_typesupport_introspection_c__get_const_function__PlanMsgArr__plans,  // get_const(index) function pointer
    g1_interfaces__msg__PlanMsgArr__rosidl_typesupport_introspection_c__get_function__PlanMsgArr__plans,  // get(index) function pointer
    g1_interfaces__msg__PlanMsgArr__rosidl_typesupport_introspection_c__fetch_function__PlanMsgArr__plans,  // fetch(index, &value) function pointer
    g1_interfaces__msg__PlanMsgArr__rosidl_typesupport_introspection_c__assign_function__PlanMsgArr__plans,  // assign(index, value) function pointer
    g1_interfaces__msg__PlanMsgArr__rosidl_typesupport_introspection_c__resize_function__PlanMsgArr__plans  // resize(index) function pointer
  }
};

static const rosidl_typesupport_introspection_c__MessageMembers g1_interfaces__msg__PlanMsgArr__rosidl_typesupport_introspection_c__PlanMsgArr_message_members = {
  "g1_interfaces__msg",  // message namespace
  "PlanMsgArr",  // message name
  1,  // number of fields
  sizeof(g1_interfaces__msg__PlanMsgArr),
  g1_interfaces__msg__PlanMsgArr__rosidl_typesupport_introspection_c__PlanMsgArr_message_member_array,  // message members
  g1_interfaces__msg__PlanMsgArr__rosidl_typesupport_introspection_c__PlanMsgArr_init_function,  // function to initialize message memory (memory has to be allocated)
  g1_interfaces__msg__PlanMsgArr__rosidl_typesupport_introspection_c__PlanMsgArr_fini_function  // function to terminate message instance (will not free memory)
};

// this is not const since it must be initialized on first access
// since C does not allow non-integral compile-time constants
static rosidl_message_type_support_t g1_interfaces__msg__PlanMsgArr__rosidl_typesupport_introspection_c__PlanMsgArr_message_type_support_handle = {
  0,
  &g1_interfaces__msg__PlanMsgArr__rosidl_typesupport_introspection_c__PlanMsgArr_message_members,
  get_message_typesupport_handle_function,
};

ROSIDL_TYPESUPPORT_INTROSPECTION_C_EXPORT_g1_interfaces
const rosidl_message_type_support_t *
ROSIDL_TYPESUPPORT_INTERFACE__MESSAGE_SYMBOL_NAME(rosidl_typesupport_introspection_c, g1_interfaces, msg, PlanMsgArr)() {
  g1_interfaces__msg__PlanMsgArr__rosidl_typesupport_introspection_c__PlanMsgArr_message_member_array[0].members_ =
    ROSIDL_TYPESUPPORT_INTERFACE__MESSAGE_SYMBOL_NAME(rosidl_typesupport_introspection_c, g1_interfaces, msg, PlanMsg)();
  if (!g1_interfaces__msg__PlanMsgArr__rosidl_typesupport_introspection_c__PlanMsgArr_message_type_support_handle.typesupport_identifier) {
    g1_interfaces__msg__PlanMsgArr__rosidl_typesupport_introspection_c__PlanMsgArr_message_type_support_handle.typesupport_identifier =
      rosidl_typesupport_introspection_c__identifier;
  }
  return &g1_interfaces__msg__PlanMsgArr__rosidl_typesupport_introspection_c__PlanMsgArr_message_type_support_handle;
}
#ifdef __cplusplus
}
#endif
