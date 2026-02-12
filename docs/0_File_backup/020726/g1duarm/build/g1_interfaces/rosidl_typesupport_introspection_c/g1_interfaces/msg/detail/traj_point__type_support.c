// generated from rosidl_typesupport_introspection_c/resource/idl__type_support.c.em
// with input from g1_interfaces:msg/TrajPoint.idl
// generated code does not contain a copyright notice

#include <stddef.h>
#include "g1_interfaces/msg/detail/traj_point__rosidl_typesupport_introspection_c.h"
#include "g1_interfaces/msg/rosidl_typesupport_introspection_c__visibility_control.h"
#include "rosidl_typesupport_introspection_c/field_types.h"
#include "rosidl_typesupport_introspection_c/identifier.h"
#include "rosidl_typesupport_introspection_c/message_introspection.h"
#include "g1_interfaces/msg/detail/traj_point__functions.h"
#include "g1_interfaces/msg/detail/traj_point__struct.h"


// Include directives for member types
// Member `positions`
// Member `velocities`
// Member `accelerations`
#include "rosidl_runtime_c/primitives_sequence_functions.h"
// Member `time_from_start`
#include "builtin_interfaces/msg/duration.h"
// Member `time_from_start`
#include "builtin_interfaces/msg/detail/duration__rosidl_typesupport_introspection_c.h"

#ifdef __cplusplus
extern "C"
{
#endif

void g1_interfaces__msg__TrajPoint__rosidl_typesupport_introspection_c__TrajPoint_init_function(
  void * message_memory, enum rosidl_runtime_c__message_initialization _init)
{
  // TODO(karsten1987): initializers are not yet implemented for typesupport c
  // see https://github.com/ros2/ros2/issues/397
  (void) _init;
  g1_interfaces__msg__TrajPoint__init(message_memory);
}

void g1_interfaces__msg__TrajPoint__rosidl_typesupport_introspection_c__TrajPoint_fini_function(void * message_memory)
{
  g1_interfaces__msg__TrajPoint__fini(message_memory);
}

size_t g1_interfaces__msg__TrajPoint__rosidl_typesupport_introspection_c__size_function__TrajPoint__positions(
  const void * untyped_member)
{
  const rosidl_runtime_c__double__Sequence * member =
    (const rosidl_runtime_c__double__Sequence *)(untyped_member);
  return member->size;
}

const void * g1_interfaces__msg__TrajPoint__rosidl_typesupport_introspection_c__get_const_function__TrajPoint__positions(
  const void * untyped_member, size_t index)
{
  const rosidl_runtime_c__double__Sequence * member =
    (const rosidl_runtime_c__double__Sequence *)(untyped_member);
  return &member->data[index];
}

void * g1_interfaces__msg__TrajPoint__rosidl_typesupport_introspection_c__get_function__TrajPoint__positions(
  void * untyped_member, size_t index)
{
  rosidl_runtime_c__double__Sequence * member =
    (rosidl_runtime_c__double__Sequence *)(untyped_member);
  return &member->data[index];
}

void g1_interfaces__msg__TrajPoint__rosidl_typesupport_introspection_c__fetch_function__TrajPoint__positions(
  const void * untyped_member, size_t index, void * untyped_value)
{
  const double * item =
    ((const double *)
    g1_interfaces__msg__TrajPoint__rosidl_typesupport_introspection_c__get_const_function__TrajPoint__positions(untyped_member, index));
  double * value =
    (double *)(untyped_value);
  *value = *item;
}

void g1_interfaces__msg__TrajPoint__rosidl_typesupport_introspection_c__assign_function__TrajPoint__positions(
  void * untyped_member, size_t index, const void * untyped_value)
{
  double * item =
    ((double *)
    g1_interfaces__msg__TrajPoint__rosidl_typesupport_introspection_c__get_function__TrajPoint__positions(untyped_member, index));
  const double * value =
    (const double *)(untyped_value);
  *item = *value;
}

bool g1_interfaces__msg__TrajPoint__rosidl_typesupport_introspection_c__resize_function__TrajPoint__positions(
  void * untyped_member, size_t size)
{
  rosidl_runtime_c__double__Sequence * member =
    (rosidl_runtime_c__double__Sequence *)(untyped_member);
  rosidl_runtime_c__double__Sequence__fini(member);
  return rosidl_runtime_c__double__Sequence__init(member, size);
}

size_t g1_interfaces__msg__TrajPoint__rosidl_typesupport_introspection_c__size_function__TrajPoint__velocities(
  const void * untyped_member)
{
  const rosidl_runtime_c__double__Sequence * member =
    (const rosidl_runtime_c__double__Sequence *)(untyped_member);
  return member->size;
}

const void * g1_interfaces__msg__TrajPoint__rosidl_typesupport_introspection_c__get_const_function__TrajPoint__velocities(
  const void * untyped_member, size_t index)
{
  const rosidl_runtime_c__double__Sequence * member =
    (const rosidl_runtime_c__double__Sequence *)(untyped_member);
  return &member->data[index];
}

void * g1_interfaces__msg__TrajPoint__rosidl_typesupport_introspection_c__get_function__TrajPoint__velocities(
  void * untyped_member, size_t index)
{
  rosidl_runtime_c__double__Sequence * member =
    (rosidl_runtime_c__double__Sequence *)(untyped_member);
  return &member->data[index];
}

void g1_interfaces__msg__TrajPoint__rosidl_typesupport_introspection_c__fetch_function__TrajPoint__velocities(
  const void * untyped_member, size_t index, void * untyped_value)
{
  const double * item =
    ((const double *)
    g1_interfaces__msg__TrajPoint__rosidl_typesupport_introspection_c__get_const_function__TrajPoint__velocities(untyped_member, index));
  double * value =
    (double *)(untyped_value);
  *value = *item;
}

void g1_interfaces__msg__TrajPoint__rosidl_typesupport_introspection_c__assign_function__TrajPoint__velocities(
  void * untyped_member, size_t index, const void * untyped_value)
{
  double * item =
    ((double *)
    g1_interfaces__msg__TrajPoint__rosidl_typesupport_introspection_c__get_function__TrajPoint__velocities(untyped_member, index));
  const double * value =
    (const double *)(untyped_value);
  *item = *value;
}

bool g1_interfaces__msg__TrajPoint__rosidl_typesupport_introspection_c__resize_function__TrajPoint__velocities(
  void * untyped_member, size_t size)
{
  rosidl_runtime_c__double__Sequence * member =
    (rosidl_runtime_c__double__Sequence *)(untyped_member);
  rosidl_runtime_c__double__Sequence__fini(member);
  return rosidl_runtime_c__double__Sequence__init(member, size);
}

size_t g1_interfaces__msg__TrajPoint__rosidl_typesupport_introspection_c__size_function__TrajPoint__accelerations(
  const void * untyped_member)
{
  const rosidl_runtime_c__double__Sequence * member =
    (const rosidl_runtime_c__double__Sequence *)(untyped_member);
  return member->size;
}

const void * g1_interfaces__msg__TrajPoint__rosidl_typesupport_introspection_c__get_const_function__TrajPoint__accelerations(
  const void * untyped_member, size_t index)
{
  const rosidl_runtime_c__double__Sequence * member =
    (const rosidl_runtime_c__double__Sequence *)(untyped_member);
  return &member->data[index];
}

void * g1_interfaces__msg__TrajPoint__rosidl_typesupport_introspection_c__get_function__TrajPoint__accelerations(
  void * untyped_member, size_t index)
{
  rosidl_runtime_c__double__Sequence * member =
    (rosidl_runtime_c__double__Sequence *)(untyped_member);
  return &member->data[index];
}

void g1_interfaces__msg__TrajPoint__rosidl_typesupport_introspection_c__fetch_function__TrajPoint__accelerations(
  const void * untyped_member, size_t index, void * untyped_value)
{
  const double * item =
    ((const double *)
    g1_interfaces__msg__TrajPoint__rosidl_typesupport_introspection_c__get_const_function__TrajPoint__accelerations(untyped_member, index));
  double * value =
    (double *)(untyped_value);
  *value = *item;
}

void g1_interfaces__msg__TrajPoint__rosidl_typesupport_introspection_c__assign_function__TrajPoint__accelerations(
  void * untyped_member, size_t index, const void * untyped_value)
{
  double * item =
    ((double *)
    g1_interfaces__msg__TrajPoint__rosidl_typesupport_introspection_c__get_function__TrajPoint__accelerations(untyped_member, index));
  const double * value =
    (const double *)(untyped_value);
  *item = *value;
}

bool g1_interfaces__msg__TrajPoint__rosidl_typesupport_introspection_c__resize_function__TrajPoint__accelerations(
  void * untyped_member, size_t size)
{
  rosidl_runtime_c__double__Sequence * member =
    (rosidl_runtime_c__double__Sequence *)(untyped_member);
  rosidl_runtime_c__double__Sequence__fini(member);
  return rosidl_runtime_c__double__Sequence__init(member, size);
}

static rosidl_typesupport_introspection_c__MessageMember g1_interfaces__msg__TrajPoint__rosidl_typesupport_introspection_c__TrajPoint_message_member_array[4] = {
  {
    "positions",  // name
    rosidl_typesupport_introspection_c__ROS_TYPE_DOUBLE,  // type
    0,  // upper bound of string
    NULL,  // members of sub message
    true,  // is array
    0,  // array size
    false,  // is upper bound
    offsetof(g1_interfaces__msg__TrajPoint, positions),  // bytes offset in struct
    NULL,  // default value
    g1_interfaces__msg__TrajPoint__rosidl_typesupport_introspection_c__size_function__TrajPoint__positions,  // size() function pointer
    g1_interfaces__msg__TrajPoint__rosidl_typesupport_introspection_c__get_const_function__TrajPoint__positions,  // get_const(index) function pointer
    g1_interfaces__msg__TrajPoint__rosidl_typesupport_introspection_c__get_function__TrajPoint__positions,  // get(index) function pointer
    g1_interfaces__msg__TrajPoint__rosidl_typesupport_introspection_c__fetch_function__TrajPoint__positions,  // fetch(index, &value) function pointer
    g1_interfaces__msg__TrajPoint__rosidl_typesupport_introspection_c__assign_function__TrajPoint__positions,  // assign(index, value) function pointer
    g1_interfaces__msg__TrajPoint__rosidl_typesupport_introspection_c__resize_function__TrajPoint__positions  // resize(index) function pointer
  },
  {
    "velocities",  // name
    rosidl_typesupport_introspection_c__ROS_TYPE_DOUBLE,  // type
    0,  // upper bound of string
    NULL,  // members of sub message
    true,  // is array
    0,  // array size
    false,  // is upper bound
    offsetof(g1_interfaces__msg__TrajPoint, velocities),  // bytes offset in struct
    NULL,  // default value
    g1_interfaces__msg__TrajPoint__rosidl_typesupport_introspection_c__size_function__TrajPoint__velocities,  // size() function pointer
    g1_interfaces__msg__TrajPoint__rosidl_typesupport_introspection_c__get_const_function__TrajPoint__velocities,  // get_const(index) function pointer
    g1_interfaces__msg__TrajPoint__rosidl_typesupport_introspection_c__get_function__TrajPoint__velocities,  // get(index) function pointer
    g1_interfaces__msg__TrajPoint__rosidl_typesupport_introspection_c__fetch_function__TrajPoint__velocities,  // fetch(index, &value) function pointer
    g1_interfaces__msg__TrajPoint__rosidl_typesupport_introspection_c__assign_function__TrajPoint__velocities,  // assign(index, value) function pointer
    g1_interfaces__msg__TrajPoint__rosidl_typesupport_introspection_c__resize_function__TrajPoint__velocities  // resize(index) function pointer
  },
  {
    "accelerations",  // name
    rosidl_typesupport_introspection_c__ROS_TYPE_DOUBLE,  // type
    0,  // upper bound of string
    NULL,  // members of sub message
    true,  // is array
    0,  // array size
    false,  // is upper bound
    offsetof(g1_interfaces__msg__TrajPoint, accelerations),  // bytes offset in struct
    NULL,  // default value
    g1_interfaces__msg__TrajPoint__rosidl_typesupport_introspection_c__size_function__TrajPoint__accelerations,  // size() function pointer
    g1_interfaces__msg__TrajPoint__rosidl_typesupport_introspection_c__get_const_function__TrajPoint__accelerations,  // get_const(index) function pointer
    g1_interfaces__msg__TrajPoint__rosidl_typesupport_introspection_c__get_function__TrajPoint__accelerations,  // get(index) function pointer
    g1_interfaces__msg__TrajPoint__rosidl_typesupport_introspection_c__fetch_function__TrajPoint__accelerations,  // fetch(index, &value) function pointer
    g1_interfaces__msg__TrajPoint__rosidl_typesupport_introspection_c__assign_function__TrajPoint__accelerations,  // assign(index, value) function pointer
    g1_interfaces__msg__TrajPoint__rosidl_typesupport_introspection_c__resize_function__TrajPoint__accelerations  // resize(index) function pointer
  },
  {
    "time_from_start",  // name
    rosidl_typesupport_introspection_c__ROS_TYPE_MESSAGE,  // type
    0,  // upper bound of string
    NULL,  // members of sub message (initialized later)
    false,  // is array
    0,  // array size
    false,  // is upper bound
    offsetof(g1_interfaces__msg__TrajPoint, time_from_start),  // bytes offset in struct
    NULL,  // default value
    NULL,  // size() function pointer
    NULL,  // get_const(index) function pointer
    NULL,  // get(index) function pointer
    NULL,  // fetch(index, &value) function pointer
    NULL,  // assign(index, value) function pointer
    NULL  // resize(index) function pointer
  }
};

static const rosidl_typesupport_introspection_c__MessageMembers g1_interfaces__msg__TrajPoint__rosidl_typesupport_introspection_c__TrajPoint_message_members = {
  "g1_interfaces__msg",  // message namespace
  "TrajPoint",  // message name
  4,  // number of fields
  sizeof(g1_interfaces__msg__TrajPoint),
  g1_interfaces__msg__TrajPoint__rosidl_typesupport_introspection_c__TrajPoint_message_member_array,  // message members
  g1_interfaces__msg__TrajPoint__rosidl_typesupport_introspection_c__TrajPoint_init_function,  // function to initialize message memory (memory has to be allocated)
  g1_interfaces__msg__TrajPoint__rosidl_typesupport_introspection_c__TrajPoint_fini_function  // function to terminate message instance (will not free memory)
};

// this is not const since it must be initialized on first access
// since C does not allow non-integral compile-time constants
static rosidl_message_type_support_t g1_interfaces__msg__TrajPoint__rosidl_typesupport_introspection_c__TrajPoint_message_type_support_handle = {
  0,
  &g1_interfaces__msg__TrajPoint__rosidl_typesupport_introspection_c__TrajPoint_message_members,
  get_message_typesupport_handle_function,
};

ROSIDL_TYPESUPPORT_INTROSPECTION_C_EXPORT_g1_interfaces
const rosidl_message_type_support_t *
ROSIDL_TYPESUPPORT_INTERFACE__MESSAGE_SYMBOL_NAME(rosidl_typesupport_introspection_c, g1_interfaces, msg, TrajPoint)() {
  g1_interfaces__msg__TrajPoint__rosidl_typesupport_introspection_c__TrajPoint_message_member_array[3].members_ =
    ROSIDL_TYPESUPPORT_INTERFACE__MESSAGE_SYMBOL_NAME(rosidl_typesupport_introspection_c, builtin_interfaces, msg, Duration)();
  if (!g1_interfaces__msg__TrajPoint__rosidl_typesupport_introspection_c__TrajPoint_message_type_support_handle.typesupport_identifier) {
    g1_interfaces__msg__TrajPoint__rosidl_typesupport_introspection_c__TrajPoint_message_type_support_handle.typesupport_identifier =
      rosidl_typesupport_introspection_c__identifier;
  }
  return &g1_interfaces__msg__TrajPoint__rosidl_typesupport_introspection_c__TrajPoint_message_type_support_handle;
}
#ifdef __cplusplus
}
#endif
