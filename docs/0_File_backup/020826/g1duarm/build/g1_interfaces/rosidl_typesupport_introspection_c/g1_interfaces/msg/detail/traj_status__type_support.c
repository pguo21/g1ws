// generated from rosidl_typesupport_introspection_c/resource/idl__type_support.c.em
// with input from g1_interfaces:msg/TrajStatus.idl
// generated code does not contain a copyright notice

#include <stddef.h>
#include "g1_interfaces/msg/detail/traj_status__rosidl_typesupport_introspection_c.h"
#include "g1_interfaces/msg/rosidl_typesupport_introspection_c__visibility_control.h"
#include "rosidl_typesupport_introspection_c/field_types.h"
#include "rosidl_typesupport_introspection_c/identifier.h"
#include "rosidl_typesupport_introspection_c/message_introspection.h"
#include "g1_interfaces/msg/detail/traj_status__functions.h"
#include "g1_interfaces/msg/detail/traj_status__struct.h"


// Include directives for member types
// Member `time_use`
#include "builtin_interfaces/msg/duration.h"
// Member `time_use`
#include "builtin_interfaces/msg/detail/duration__rosidl_typesupport_introspection_c.h"
// Member `joint_names`
#include "rosidl_runtime_c/string_functions.h"
// Member `joint_actual`
// Member `joint_desired`
// Member `joint_error`
#include "g1_interfaces/msg/joint_quantity.h"
// Member `joint_actual`
// Member `joint_desired`
// Member `joint_error`
#include "g1_interfaces/msg/detail/joint_quantity__rosidl_typesupport_introspection_c.h"

#ifdef __cplusplus
extern "C"
{
#endif

void g1_interfaces__msg__TrajStatus__rosidl_typesupport_introspection_c__TrajStatus_init_function(
  void * message_memory, enum rosidl_runtime_c__message_initialization _init)
{
  // TODO(karsten1987): initializers are not yet implemented for typesupport c
  // see https://github.com/ros2/ros2/issues/397
  (void) _init;
  g1_interfaces__msg__TrajStatus__init(message_memory);
}

void g1_interfaces__msg__TrajStatus__rosidl_typesupport_introspection_c__TrajStatus_fini_function(void * message_memory)
{
  g1_interfaces__msg__TrajStatus__fini(message_memory);
}

size_t g1_interfaces__msg__TrajStatus__rosidl_typesupport_introspection_c__size_function__TrajStatus__joint_names(
  const void * untyped_member)
{
  const rosidl_runtime_c__String__Sequence * member =
    (const rosidl_runtime_c__String__Sequence *)(untyped_member);
  return member->size;
}

const void * g1_interfaces__msg__TrajStatus__rosidl_typesupport_introspection_c__get_const_function__TrajStatus__joint_names(
  const void * untyped_member, size_t index)
{
  const rosidl_runtime_c__String__Sequence * member =
    (const rosidl_runtime_c__String__Sequence *)(untyped_member);
  return &member->data[index];
}

void * g1_interfaces__msg__TrajStatus__rosidl_typesupport_introspection_c__get_function__TrajStatus__joint_names(
  void * untyped_member, size_t index)
{
  rosidl_runtime_c__String__Sequence * member =
    (rosidl_runtime_c__String__Sequence *)(untyped_member);
  return &member->data[index];
}

void g1_interfaces__msg__TrajStatus__rosidl_typesupport_introspection_c__fetch_function__TrajStatus__joint_names(
  const void * untyped_member, size_t index, void * untyped_value)
{
  const rosidl_runtime_c__String * item =
    ((const rosidl_runtime_c__String *)
    g1_interfaces__msg__TrajStatus__rosidl_typesupport_introspection_c__get_const_function__TrajStatus__joint_names(untyped_member, index));
  rosidl_runtime_c__String * value =
    (rosidl_runtime_c__String *)(untyped_value);
  *value = *item;
}

void g1_interfaces__msg__TrajStatus__rosidl_typesupport_introspection_c__assign_function__TrajStatus__joint_names(
  void * untyped_member, size_t index, const void * untyped_value)
{
  rosidl_runtime_c__String * item =
    ((rosidl_runtime_c__String *)
    g1_interfaces__msg__TrajStatus__rosidl_typesupport_introspection_c__get_function__TrajStatus__joint_names(untyped_member, index));
  const rosidl_runtime_c__String * value =
    (const rosidl_runtime_c__String *)(untyped_value);
  *item = *value;
}

bool g1_interfaces__msg__TrajStatus__rosidl_typesupport_introspection_c__resize_function__TrajStatus__joint_names(
  void * untyped_member, size_t size)
{
  rosidl_runtime_c__String__Sequence * member =
    (rosidl_runtime_c__String__Sequence *)(untyped_member);
  rosidl_runtime_c__String__Sequence__fini(member);
  return rosidl_runtime_c__String__Sequence__init(member, size);
}

size_t g1_interfaces__msg__TrajStatus__rosidl_typesupport_introspection_c__size_function__TrajStatus__joint_actual(
  const void * untyped_member)
{
  const g1_interfaces__msg__JointQuantity__Sequence * member =
    (const g1_interfaces__msg__JointQuantity__Sequence *)(untyped_member);
  return member->size;
}

const void * g1_interfaces__msg__TrajStatus__rosidl_typesupport_introspection_c__get_const_function__TrajStatus__joint_actual(
  const void * untyped_member, size_t index)
{
  const g1_interfaces__msg__JointQuantity__Sequence * member =
    (const g1_interfaces__msg__JointQuantity__Sequence *)(untyped_member);
  return &member->data[index];
}

void * g1_interfaces__msg__TrajStatus__rosidl_typesupport_introspection_c__get_function__TrajStatus__joint_actual(
  void * untyped_member, size_t index)
{
  g1_interfaces__msg__JointQuantity__Sequence * member =
    (g1_interfaces__msg__JointQuantity__Sequence *)(untyped_member);
  return &member->data[index];
}

void g1_interfaces__msg__TrajStatus__rosidl_typesupport_introspection_c__fetch_function__TrajStatus__joint_actual(
  const void * untyped_member, size_t index, void * untyped_value)
{
  const g1_interfaces__msg__JointQuantity * item =
    ((const g1_interfaces__msg__JointQuantity *)
    g1_interfaces__msg__TrajStatus__rosidl_typesupport_introspection_c__get_const_function__TrajStatus__joint_actual(untyped_member, index));
  g1_interfaces__msg__JointQuantity * value =
    (g1_interfaces__msg__JointQuantity *)(untyped_value);
  *value = *item;
}

void g1_interfaces__msg__TrajStatus__rosidl_typesupport_introspection_c__assign_function__TrajStatus__joint_actual(
  void * untyped_member, size_t index, const void * untyped_value)
{
  g1_interfaces__msg__JointQuantity * item =
    ((g1_interfaces__msg__JointQuantity *)
    g1_interfaces__msg__TrajStatus__rosidl_typesupport_introspection_c__get_function__TrajStatus__joint_actual(untyped_member, index));
  const g1_interfaces__msg__JointQuantity * value =
    (const g1_interfaces__msg__JointQuantity *)(untyped_value);
  *item = *value;
}

bool g1_interfaces__msg__TrajStatus__rosidl_typesupport_introspection_c__resize_function__TrajStatus__joint_actual(
  void * untyped_member, size_t size)
{
  g1_interfaces__msg__JointQuantity__Sequence * member =
    (g1_interfaces__msg__JointQuantity__Sequence *)(untyped_member);
  g1_interfaces__msg__JointQuantity__Sequence__fini(member);
  return g1_interfaces__msg__JointQuantity__Sequence__init(member, size);
}

size_t g1_interfaces__msg__TrajStatus__rosidl_typesupport_introspection_c__size_function__TrajStatus__joint_desired(
  const void * untyped_member)
{
  const g1_interfaces__msg__JointQuantity__Sequence * member =
    (const g1_interfaces__msg__JointQuantity__Sequence *)(untyped_member);
  return member->size;
}

const void * g1_interfaces__msg__TrajStatus__rosidl_typesupport_introspection_c__get_const_function__TrajStatus__joint_desired(
  const void * untyped_member, size_t index)
{
  const g1_interfaces__msg__JointQuantity__Sequence * member =
    (const g1_interfaces__msg__JointQuantity__Sequence *)(untyped_member);
  return &member->data[index];
}

void * g1_interfaces__msg__TrajStatus__rosidl_typesupport_introspection_c__get_function__TrajStatus__joint_desired(
  void * untyped_member, size_t index)
{
  g1_interfaces__msg__JointQuantity__Sequence * member =
    (g1_interfaces__msg__JointQuantity__Sequence *)(untyped_member);
  return &member->data[index];
}

void g1_interfaces__msg__TrajStatus__rosidl_typesupport_introspection_c__fetch_function__TrajStatus__joint_desired(
  const void * untyped_member, size_t index, void * untyped_value)
{
  const g1_interfaces__msg__JointQuantity * item =
    ((const g1_interfaces__msg__JointQuantity *)
    g1_interfaces__msg__TrajStatus__rosidl_typesupport_introspection_c__get_const_function__TrajStatus__joint_desired(untyped_member, index));
  g1_interfaces__msg__JointQuantity * value =
    (g1_interfaces__msg__JointQuantity *)(untyped_value);
  *value = *item;
}

void g1_interfaces__msg__TrajStatus__rosidl_typesupport_introspection_c__assign_function__TrajStatus__joint_desired(
  void * untyped_member, size_t index, const void * untyped_value)
{
  g1_interfaces__msg__JointQuantity * item =
    ((g1_interfaces__msg__JointQuantity *)
    g1_interfaces__msg__TrajStatus__rosidl_typesupport_introspection_c__get_function__TrajStatus__joint_desired(untyped_member, index));
  const g1_interfaces__msg__JointQuantity * value =
    (const g1_interfaces__msg__JointQuantity *)(untyped_value);
  *item = *value;
}

bool g1_interfaces__msg__TrajStatus__rosidl_typesupport_introspection_c__resize_function__TrajStatus__joint_desired(
  void * untyped_member, size_t size)
{
  g1_interfaces__msg__JointQuantity__Sequence * member =
    (g1_interfaces__msg__JointQuantity__Sequence *)(untyped_member);
  g1_interfaces__msg__JointQuantity__Sequence__fini(member);
  return g1_interfaces__msg__JointQuantity__Sequence__init(member, size);
}

size_t g1_interfaces__msg__TrajStatus__rosidl_typesupport_introspection_c__size_function__TrajStatus__joint_error(
  const void * untyped_member)
{
  const g1_interfaces__msg__JointQuantity__Sequence * member =
    (const g1_interfaces__msg__JointQuantity__Sequence *)(untyped_member);
  return member->size;
}

const void * g1_interfaces__msg__TrajStatus__rosidl_typesupport_introspection_c__get_const_function__TrajStatus__joint_error(
  const void * untyped_member, size_t index)
{
  const g1_interfaces__msg__JointQuantity__Sequence * member =
    (const g1_interfaces__msg__JointQuantity__Sequence *)(untyped_member);
  return &member->data[index];
}

void * g1_interfaces__msg__TrajStatus__rosidl_typesupport_introspection_c__get_function__TrajStatus__joint_error(
  void * untyped_member, size_t index)
{
  g1_interfaces__msg__JointQuantity__Sequence * member =
    (g1_interfaces__msg__JointQuantity__Sequence *)(untyped_member);
  return &member->data[index];
}

void g1_interfaces__msg__TrajStatus__rosidl_typesupport_introspection_c__fetch_function__TrajStatus__joint_error(
  const void * untyped_member, size_t index, void * untyped_value)
{
  const g1_interfaces__msg__JointQuantity * item =
    ((const g1_interfaces__msg__JointQuantity *)
    g1_interfaces__msg__TrajStatus__rosidl_typesupport_introspection_c__get_const_function__TrajStatus__joint_error(untyped_member, index));
  g1_interfaces__msg__JointQuantity * value =
    (g1_interfaces__msg__JointQuantity *)(untyped_value);
  *value = *item;
}

void g1_interfaces__msg__TrajStatus__rosidl_typesupport_introspection_c__assign_function__TrajStatus__joint_error(
  void * untyped_member, size_t index, const void * untyped_value)
{
  g1_interfaces__msg__JointQuantity * item =
    ((g1_interfaces__msg__JointQuantity *)
    g1_interfaces__msg__TrajStatus__rosidl_typesupport_introspection_c__get_function__TrajStatus__joint_error(untyped_member, index));
  const g1_interfaces__msg__JointQuantity * value =
    (const g1_interfaces__msg__JointQuantity *)(untyped_value);
  *item = *value;
}

bool g1_interfaces__msg__TrajStatus__rosidl_typesupport_introspection_c__resize_function__TrajStatus__joint_error(
  void * untyped_member, size_t size)
{
  g1_interfaces__msg__JointQuantity__Sequence * member =
    (g1_interfaces__msg__JointQuantity__Sequence *)(untyped_member);
  g1_interfaces__msg__JointQuantity__Sequence__fini(member);
  return g1_interfaces__msg__JointQuantity__Sequence__init(member, size);
}

static rosidl_typesupport_introspection_c__MessageMember g1_interfaces__msg__TrajStatus__rosidl_typesupport_introspection_c__TrajStatus_message_member_array[5] = {
  {
    "time_use",  // name
    rosidl_typesupport_introspection_c__ROS_TYPE_MESSAGE,  // type
    0,  // upper bound of string
    NULL,  // members of sub message (initialized later)
    false,  // is array
    0,  // array size
    false,  // is upper bound
    offsetof(g1_interfaces__msg__TrajStatus, time_use),  // bytes offset in struct
    NULL,  // default value
    NULL,  // size() function pointer
    NULL,  // get_const(index) function pointer
    NULL,  // get(index) function pointer
    NULL,  // fetch(index, &value) function pointer
    NULL,  // assign(index, value) function pointer
    NULL  // resize(index) function pointer
  },
  {
    "joint_names",  // name
    rosidl_typesupport_introspection_c__ROS_TYPE_STRING,  // type
    0,  // upper bound of string
    NULL,  // members of sub message
    true,  // is array
    0,  // array size
    false,  // is upper bound
    offsetof(g1_interfaces__msg__TrajStatus, joint_names),  // bytes offset in struct
    NULL,  // default value
    g1_interfaces__msg__TrajStatus__rosidl_typesupport_introspection_c__size_function__TrajStatus__joint_names,  // size() function pointer
    g1_interfaces__msg__TrajStatus__rosidl_typesupport_introspection_c__get_const_function__TrajStatus__joint_names,  // get_const(index) function pointer
    g1_interfaces__msg__TrajStatus__rosidl_typesupport_introspection_c__get_function__TrajStatus__joint_names,  // get(index) function pointer
    g1_interfaces__msg__TrajStatus__rosidl_typesupport_introspection_c__fetch_function__TrajStatus__joint_names,  // fetch(index, &value) function pointer
    g1_interfaces__msg__TrajStatus__rosidl_typesupport_introspection_c__assign_function__TrajStatus__joint_names,  // assign(index, value) function pointer
    g1_interfaces__msg__TrajStatus__rosidl_typesupport_introspection_c__resize_function__TrajStatus__joint_names  // resize(index) function pointer
  },
  {
    "joint_actual",  // name
    rosidl_typesupport_introspection_c__ROS_TYPE_MESSAGE,  // type
    0,  // upper bound of string
    NULL,  // members of sub message (initialized later)
    true,  // is array
    0,  // array size
    false,  // is upper bound
    offsetof(g1_interfaces__msg__TrajStatus, joint_actual),  // bytes offset in struct
    NULL,  // default value
    g1_interfaces__msg__TrajStatus__rosidl_typesupport_introspection_c__size_function__TrajStatus__joint_actual,  // size() function pointer
    g1_interfaces__msg__TrajStatus__rosidl_typesupport_introspection_c__get_const_function__TrajStatus__joint_actual,  // get_const(index) function pointer
    g1_interfaces__msg__TrajStatus__rosidl_typesupport_introspection_c__get_function__TrajStatus__joint_actual,  // get(index) function pointer
    g1_interfaces__msg__TrajStatus__rosidl_typesupport_introspection_c__fetch_function__TrajStatus__joint_actual,  // fetch(index, &value) function pointer
    g1_interfaces__msg__TrajStatus__rosidl_typesupport_introspection_c__assign_function__TrajStatus__joint_actual,  // assign(index, value) function pointer
    g1_interfaces__msg__TrajStatus__rosidl_typesupport_introspection_c__resize_function__TrajStatus__joint_actual  // resize(index) function pointer
  },
  {
    "joint_desired",  // name
    rosidl_typesupport_introspection_c__ROS_TYPE_MESSAGE,  // type
    0,  // upper bound of string
    NULL,  // members of sub message (initialized later)
    true,  // is array
    0,  // array size
    false,  // is upper bound
    offsetof(g1_interfaces__msg__TrajStatus, joint_desired),  // bytes offset in struct
    NULL,  // default value
    g1_interfaces__msg__TrajStatus__rosidl_typesupport_introspection_c__size_function__TrajStatus__joint_desired,  // size() function pointer
    g1_interfaces__msg__TrajStatus__rosidl_typesupport_introspection_c__get_const_function__TrajStatus__joint_desired,  // get_const(index) function pointer
    g1_interfaces__msg__TrajStatus__rosidl_typesupport_introspection_c__get_function__TrajStatus__joint_desired,  // get(index) function pointer
    g1_interfaces__msg__TrajStatus__rosidl_typesupport_introspection_c__fetch_function__TrajStatus__joint_desired,  // fetch(index, &value) function pointer
    g1_interfaces__msg__TrajStatus__rosidl_typesupport_introspection_c__assign_function__TrajStatus__joint_desired,  // assign(index, value) function pointer
    g1_interfaces__msg__TrajStatus__rosidl_typesupport_introspection_c__resize_function__TrajStatus__joint_desired  // resize(index) function pointer
  },
  {
    "joint_error",  // name
    rosidl_typesupport_introspection_c__ROS_TYPE_MESSAGE,  // type
    0,  // upper bound of string
    NULL,  // members of sub message (initialized later)
    true,  // is array
    0,  // array size
    false,  // is upper bound
    offsetof(g1_interfaces__msg__TrajStatus, joint_error),  // bytes offset in struct
    NULL,  // default value
    g1_interfaces__msg__TrajStatus__rosidl_typesupport_introspection_c__size_function__TrajStatus__joint_error,  // size() function pointer
    g1_interfaces__msg__TrajStatus__rosidl_typesupport_introspection_c__get_const_function__TrajStatus__joint_error,  // get_const(index) function pointer
    g1_interfaces__msg__TrajStatus__rosidl_typesupport_introspection_c__get_function__TrajStatus__joint_error,  // get(index) function pointer
    g1_interfaces__msg__TrajStatus__rosidl_typesupport_introspection_c__fetch_function__TrajStatus__joint_error,  // fetch(index, &value) function pointer
    g1_interfaces__msg__TrajStatus__rosidl_typesupport_introspection_c__assign_function__TrajStatus__joint_error,  // assign(index, value) function pointer
    g1_interfaces__msg__TrajStatus__rosidl_typesupport_introspection_c__resize_function__TrajStatus__joint_error  // resize(index) function pointer
  }
};

static const rosidl_typesupport_introspection_c__MessageMembers g1_interfaces__msg__TrajStatus__rosidl_typesupport_introspection_c__TrajStatus_message_members = {
  "g1_interfaces__msg",  // message namespace
  "TrajStatus",  // message name
  5,  // number of fields
  sizeof(g1_interfaces__msg__TrajStatus),
  g1_interfaces__msg__TrajStatus__rosidl_typesupport_introspection_c__TrajStatus_message_member_array,  // message members
  g1_interfaces__msg__TrajStatus__rosidl_typesupport_introspection_c__TrajStatus_init_function,  // function to initialize message memory (memory has to be allocated)
  g1_interfaces__msg__TrajStatus__rosidl_typesupport_introspection_c__TrajStatus_fini_function  // function to terminate message instance (will not free memory)
};

// this is not const since it must be initialized on first access
// since C does not allow non-integral compile-time constants
static rosidl_message_type_support_t g1_interfaces__msg__TrajStatus__rosidl_typesupport_introspection_c__TrajStatus_message_type_support_handle = {
  0,
  &g1_interfaces__msg__TrajStatus__rosidl_typesupport_introspection_c__TrajStatus_message_members,
  get_message_typesupport_handle_function,
};

ROSIDL_TYPESUPPORT_INTROSPECTION_C_EXPORT_g1_interfaces
const rosidl_message_type_support_t *
ROSIDL_TYPESUPPORT_INTERFACE__MESSAGE_SYMBOL_NAME(rosidl_typesupport_introspection_c, g1_interfaces, msg, TrajStatus)() {
  g1_interfaces__msg__TrajStatus__rosidl_typesupport_introspection_c__TrajStatus_message_member_array[0].members_ =
    ROSIDL_TYPESUPPORT_INTERFACE__MESSAGE_SYMBOL_NAME(rosidl_typesupport_introspection_c, builtin_interfaces, msg, Duration)();
  g1_interfaces__msg__TrajStatus__rosidl_typesupport_introspection_c__TrajStatus_message_member_array[2].members_ =
    ROSIDL_TYPESUPPORT_INTERFACE__MESSAGE_SYMBOL_NAME(rosidl_typesupport_introspection_c, g1_interfaces, msg, JointQuantity)();
  g1_interfaces__msg__TrajStatus__rosidl_typesupport_introspection_c__TrajStatus_message_member_array[3].members_ =
    ROSIDL_TYPESUPPORT_INTERFACE__MESSAGE_SYMBOL_NAME(rosidl_typesupport_introspection_c, g1_interfaces, msg, JointQuantity)();
  g1_interfaces__msg__TrajStatus__rosidl_typesupport_introspection_c__TrajStatus_message_member_array[4].members_ =
    ROSIDL_TYPESUPPORT_INTERFACE__MESSAGE_SYMBOL_NAME(rosidl_typesupport_introspection_c, g1_interfaces, msg, JointQuantity)();
  if (!g1_interfaces__msg__TrajStatus__rosidl_typesupport_introspection_c__TrajStatus_message_type_support_handle.typesupport_identifier) {
    g1_interfaces__msg__TrajStatus__rosidl_typesupport_introspection_c__TrajStatus_message_type_support_handle.typesupport_identifier =
      rosidl_typesupport_introspection_c__identifier;
  }
  return &g1_interfaces__msg__TrajStatus__rosidl_typesupport_introspection_c__TrajStatus_message_type_support_handle;
}
#ifdef __cplusplus
}
#endif
