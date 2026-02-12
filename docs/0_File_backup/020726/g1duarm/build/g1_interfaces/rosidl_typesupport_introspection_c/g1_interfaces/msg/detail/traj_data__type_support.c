// generated from rosidl_typesupport_introspection_c/resource/idl__type_support.c.em
// with input from g1_interfaces:msg/TrajData.idl
// generated code does not contain a copyright notice

#include <stddef.h>
#include "g1_interfaces/msg/detail/traj_data__rosidl_typesupport_introspection_c.h"
#include "g1_interfaces/msg/rosidl_typesupport_introspection_c__visibility_control.h"
#include "rosidl_typesupport_introspection_c/field_types.h"
#include "rosidl_typesupport_introspection_c/identifier.h"
#include "rosidl_typesupport_introspection_c/message_introspection.h"
#include "g1_interfaces/msg/detail/traj_data__functions.h"
#include "g1_interfaces/msg/detail/traj_data__struct.h"


// Include directives for member types
// Member `joint_names`
#include "rosidl_runtime_c/string_functions.h"
// Member `q_traj_start`
// Member `q_traj_end`
#include "rosidl_runtime_c/primitives_sequence_functions.h"
// Member `points`
#include "g1_interfaces/msg/traj_point.h"
// Member `points`
#include "g1_interfaces/msg/detail/traj_point__rosidl_typesupport_introspection_c.h"

#ifdef __cplusplus
extern "C"
{
#endif

void g1_interfaces__msg__TrajData__rosidl_typesupport_introspection_c__TrajData_init_function(
  void * message_memory, enum rosidl_runtime_c__message_initialization _init)
{
  // TODO(karsten1987): initializers are not yet implemented for typesupport c
  // see https://github.com/ros2/ros2/issues/397
  (void) _init;
  g1_interfaces__msg__TrajData__init(message_memory);
}

void g1_interfaces__msg__TrajData__rosidl_typesupport_introspection_c__TrajData_fini_function(void * message_memory)
{
  g1_interfaces__msg__TrajData__fini(message_memory);
}

size_t g1_interfaces__msg__TrajData__rosidl_typesupport_introspection_c__size_function__TrajData__joint_names(
  const void * untyped_member)
{
  const rosidl_runtime_c__String__Sequence * member =
    (const rosidl_runtime_c__String__Sequence *)(untyped_member);
  return member->size;
}

const void * g1_interfaces__msg__TrajData__rosidl_typesupport_introspection_c__get_const_function__TrajData__joint_names(
  const void * untyped_member, size_t index)
{
  const rosidl_runtime_c__String__Sequence * member =
    (const rosidl_runtime_c__String__Sequence *)(untyped_member);
  return &member->data[index];
}

void * g1_interfaces__msg__TrajData__rosidl_typesupport_introspection_c__get_function__TrajData__joint_names(
  void * untyped_member, size_t index)
{
  rosidl_runtime_c__String__Sequence * member =
    (rosidl_runtime_c__String__Sequence *)(untyped_member);
  return &member->data[index];
}

void g1_interfaces__msg__TrajData__rosidl_typesupport_introspection_c__fetch_function__TrajData__joint_names(
  const void * untyped_member, size_t index, void * untyped_value)
{
  const rosidl_runtime_c__String * item =
    ((const rosidl_runtime_c__String *)
    g1_interfaces__msg__TrajData__rosidl_typesupport_introspection_c__get_const_function__TrajData__joint_names(untyped_member, index));
  rosidl_runtime_c__String * value =
    (rosidl_runtime_c__String *)(untyped_value);
  *value = *item;
}

void g1_interfaces__msg__TrajData__rosidl_typesupport_introspection_c__assign_function__TrajData__joint_names(
  void * untyped_member, size_t index, const void * untyped_value)
{
  rosidl_runtime_c__String * item =
    ((rosidl_runtime_c__String *)
    g1_interfaces__msg__TrajData__rosidl_typesupport_introspection_c__get_function__TrajData__joint_names(untyped_member, index));
  const rosidl_runtime_c__String * value =
    (const rosidl_runtime_c__String *)(untyped_value);
  *item = *value;
}

bool g1_interfaces__msg__TrajData__rosidl_typesupport_introspection_c__resize_function__TrajData__joint_names(
  void * untyped_member, size_t size)
{
  rosidl_runtime_c__String__Sequence * member =
    (rosidl_runtime_c__String__Sequence *)(untyped_member);
  rosidl_runtime_c__String__Sequence__fini(member);
  return rosidl_runtime_c__String__Sequence__init(member, size);
}

size_t g1_interfaces__msg__TrajData__rosidl_typesupport_introspection_c__size_function__TrajData__q_traj_start(
  const void * untyped_member)
{
  const rosidl_runtime_c__double__Sequence * member =
    (const rosidl_runtime_c__double__Sequence *)(untyped_member);
  return member->size;
}

const void * g1_interfaces__msg__TrajData__rosidl_typesupport_introspection_c__get_const_function__TrajData__q_traj_start(
  const void * untyped_member, size_t index)
{
  const rosidl_runtime_c__double__Sequence * member =
    (const rosidl_runtime_c__double__Sequence *)(untyped_member);
  return &member->data[index];
}

void * g1_interfaces__msg__TrajData__rosidl_typesupport_introspection_c__get_function__TrajData__q_traj_start(
  void * untyped_member, size_t index)
{
  rosidl_runtime_c__double__Sequence * member =
    (rosidl_runtime_c__double__Sequence *)(untyped_member);
  return &member->data[index];
}

void g1_interfaces__msg__TrajData__rosidl_typesupport_introspection_c__fetch_function__TrajData__q_traj_start(
  const void * untyped_member, size_t index, void * untyped_value)
{
  const double * item =
    ((const double *)
    g1_interfaces__msg__TrajData__rosidl_typesupport_introspection_c__get_const_function__TrajData__q_traj_start(untyped_member, index));
  double * value =
    (double *)(untyped_value);
  *value = *item;
}

void g1_interfaces__msg__TrajData__rosidl_typesupport_introspection_c__assign_function__TrajData__q_traj_start(
  void * untyped_member, size_t index, const void * untyped_value)
{
  double * item =
    ((double *)
    g1_interfaces__msg__TrajData__rosidl_typesupport_introspection_c__get_function__TrajData__q_traj_start(untyped_member, index));
  const double * value =
    (const double *)(untyped_value);
  *item = *value;
}

bool g1_interfaces__msg__TrajData__rosidl_typesupport_introspection_c__resize_function__TrajData__q_traj_start(
  void * untyped_member, size_t size)
{
  rosidl_runtime_c__double__Sequence * member =
    (rosidl_runtime_c__double__Sequence *)(untyped_member);
  rosidl_runtime_c__double__Sequence__fini(member);
  return rosidl_runtime_c__double__Sequence__init(member, size);
}

size_t g1_interfaces__msg__TrajData__rosidl_typesupport_introspection_c__size_function__TrajData__q_traj_end(
  const void * untyped_member)
{
  const rosidl_runtime_c__double__Sequence * member =
    (const rosidl_runtime_c__double__Sequence *)(untyped_member);
  return member->size;
}

const void * g1_interfaces__msg__TrajData__rosidl_typesupport_introspection_c__get_const_function__TrajData__q_traj_end(
  const void * untyped_member, size_t index)
{
  const rosidl_runtime_c__double__Sequence * member =
    (const rosidl_runtime_c__double__Sequence *)(untyped_member);
  return &member->data[index];
}

void * g1_interfaces__msg__TrajData__rosidl_typesupport_introspection_c__get_function__TrajData__q_traj_end(
  void * untyped_member, size_t index)
{
  rosidl_runtime_c__double__Sequence * member =
    (rosidl_runtime_c__double__Sequence *)(untyped_member);
  return &member->data[index];
}

void g1_interfaces__msg__TrajData__rosidl_typesupport_introspection_c__fetch_function__TrajData__q_traj_end(
  const void * untyped_member, size_t index, void * untyped_value)
{
  const double * item =
    ((const double *)
    g1_interfaces__msg__TrajData__rosidl_typesupport_introspection_c__get_const_function__TrajData__q_traj_end(untyped_member, index));
  double * value =
    (double *)(untyped_value);
  *value = *item;
}

void g1_interfaces__msg__TrajData__rosidl_typesupport_introspection_c__assign_function__TrajData__q_traj_end(
  void * untyped_member, size_t index, const void * untyped_value)
{
  double * item =
    ((double *)
    g1_interfaces__msg__TrajData__rosidl_typesupport_introspection_c__get_function__TrajData__q_traj_end(untyped_member, index));
  const double * value =
    (const double *)(untyped_value);
  *item = *value;
}

bool g1_interfaces__msg__TrajData__rosidl_typesupport_introspection_c__resize_function__TrajData__q_traj_end(
  void * untyped_member, size_t size)
{
  rosidl_runtime_c__double__Sequence * member =
    (rosidl_runtime_c__double__Sequence *)(untyped_member);
  rosidl_runtime_c__double__Sequence__fini(member);
  return rosidl_runtime_c__double__Sequence__init(member, size);
}

size_t g1_interfaces__msg__TrajData__rosidl_typesupport_introspection_c__size_function__TrajData__points(
  const void * untyped_member)
{
  const g1_interfaces__msg__TrajPoint__Sequence * member =
    (const g1_interfaces__msg__TrajPoint__Sequence *)(untyped_member);
  return member->size;
}

const void * g1_interfaces__msg__TrajData__rosidl_typesupport_introspection_c__get_const_function__TrajData__points(
  const void * untyped_member, size_t index)
{
  const g1_interfaces__msg__TrajPoint__Sequence * member =
    (const g1_interfaces__msg__TrajPoint__Sequence *)(untyped_member);
  return &member->data[index];
}

void * g1_interfaces__msg__TrajData__rosidl_typesupport_introspection_c__get_function__TrajData__points(
  void * untyped_member, size_t index)
{
  g1_interfaces__msg__TrajPoint__Sequence * member =
    (g1_interfaces__msg__TrajPoint__Sequence *)(untyped_member);
  return &member->data[index];
}

void g1_interfaces__msg__TrajData__rosidl_typesupport_introspection_c__fetch_function__TrajData__points(
  const void * untyped_member, size_t index, void * untyped_value)
{
  const g1_interfaces__msg__TrajPoint * item =
    ((const g1_interfaces__msg__TrajPoint *)
    g1_interfaces__msg__TrajData__rosidl_typesupport_introspection_c__get_const_function__TrajData__points(untyped_member, index));
  g1_interfaces__msg__TrajPoint * value =
    (g1_interfaces__msg__TrajPoint *)(untyped_value);
  *value = *item;
}

void g1_interfaces__msg__TrajData__rosidl_typesupport_introspection_c__assign_function__TrajData__points(
  void * untyped_member, size_t index, const void * untyped_value)
{
  g1_interfaces__msg__TrajPoint * item =
    ((g1_interfaces__msg__TrajPoint *)
    g1_interfaces__msg__TrajData__rosidl_typesupport_introspection_c__get_function__TrajData__points(untyped_member, index));
  const g1_interfaces__msg__TrajPoint * value =
    (const g1_interfaces__msg__TrajPoint *)(untyped_value);
  *item = *value;
}

bool g1_interfaces__msg__TrajData__rosidl_typesupport_introspection_c__resize_function__TrajData__points(
  void * untyped_member, size_t size)
{
  g1_interfaces__msg__TrajPoint__Sequence * member =
    (g1_interfaces__msg__TrajPoint__Sequence *)(untyped_member);
  g1_interfaces__msg__TrajPoint__Sequence__fini(member);
  return g1_interfaces__msg__TrajPoint__Sequence__init(member, size);
}

static rosidl_typesupport_introspection_c__MessageMember g1_interfaces__msg__TrajData__rosidl_typesupport_introspection_c__TrajData_message_member_array[4] = {
  {
    "joint_names",  // name
    rosidl_typesupport_introspection_c__ROS_TYPE_STRING,  // type
    0,  // upper bound of string
    NULL,  // members of sub message
    true,  // is array
    0,  // array size
    false,  // is upper bound
    offsetof(g1_interfaces__msg__TrajData, joint_names),  // bytes offset in struct
    NULL,  // default value
    g1_interfaces__msg__TrajData__rosidl_typesupport_introspection_c__size_function__TrajData__joint_names,  // size() function pointer
    g1_interfaces__msg__TrajData__rosidl_typesupport_introspection_c__get_const_function__TrajData__joint_names,  // get_const(index) function pointer
    g1_interfaces__msg__TrajData__rosidl_typesupport_introspection_c__get_function__TrajData__joint_names,  // get(index) function pointer
    g1_interfaces__msg__TrajData__rosidl_typesupport_introspection_c__fetch_function__TrajData__joint_names,  // fetch(index, &value) function pointer
    g1_interfaces__msg__TrajData__rosidl_typesupport_introspection_c__assign_function__TrajData__joint_names,  // assign(index, value) function pointer
    g1_interfaces__msg__TrajData__rosidl_typesupport_introspection_c__resize_function__TrajData__joint_names  // resize(index) function pointer
  },
  {
    "q_traj_start",  // name
    rosidl_typesupport_introspection_c__ROS_TYPE_DOUBLE,  // type
    0,  // upper bound of string
    NULL,  // members of sub message
    true,  // is array
    0,  // array size
    false,  // is upper bound
    offsetof(g1_interfaces__msg__TrajData, q_traj_start),  // bytes offset in struct
    NULL,  // default value
    g1_interfaces__msg__TrajData__rosidl_typesupport_introspection_c__size_function__TrajData__q_traj_start,  // size() function pointer
    g1_interfaces__msg__TrajData__rosidl_typesupport_introspection_c__get_const_function__TrajData__q_traj_start,  // get_const(index) function pointer
    g1_interfaces__msg__TrajData__rosidl_typesupport_introspection_c__get_function__TrajData__q_traj_start,  // get(index) function pointer
    g1_interfaces__msg__TrajData__rosidl_typesupport_introspection_c__fetch_function__TrajData__q_traj_start,  // fetch(index, &value) function pointer
    g1_interfaces__msg__TrajData__rosidl_typesupport_introspection_c__assign_function__TrajData__q_traj_start,  // assign(index, value) function pointer
    g1_interfaces__msg__TrajData__rosidl_typesupport_introspection_c__resize_function__TrajData__q_traj_start  // resize(index) function pointer
  },
  {
    "q_traj_end",  // name
    rosidl_typesupport_introspection_c__ROS_TYPE_DOUBLE,  // type
    0,  // upper bound of string
    NULL,  // members of sub message
    true,  // is array
    0,  // array size
    false,  // is upper bound
    offsetof(g1_interfaces__msg__TrajData, q_traj_end),  // bytes offset in struct
    NULL,  // default value
    g1_interfaces__msg__TrajData__rosidl_typesupport_introspection_c__size_function__TrajData__q_traj_end,  // size() function pointer
    g1_interfaces__msg__TrajData__rosidl_typesupport_introspection_c__get_const_function__TrajData__q_traj_end,  // get_const(index) function pointer
    g1_interfaces__msg__TrajData__rosidl_typesupport_introspection_c__get_function__TrajData__q_traj_end,  // get(index) function pointer
    g1_interfaces__msg__TrajData__rosidl_typesupport_introspection_c__fetch_function__TrajData__q_traj_end,  // fetch(index, &value) function pointer
    g1_interfaces__msg__TrajData__rosidl_typesupport_introspection_c__assign_function__TrajData__q_traj_end,  // assign(index, value) function pointer
    g1_interfaces__msg__TrajData__rosidl_typesupport_introspection_c__resize_function__TrajData__q_traj_end  // resize(index) function pointer
  },
  {
    "points",  // name
    rosidl_typesupport_introspection_c__ROS_TYPE_MESSAGE,  // type
    0,  // upper bound of string
    NULL,  // members of sub message (initialized later)
    true,  // is array
    0,  // array size
    false,  // is upper bound
    offsetof(g1_interfaces__msg__TrajData, points),  // bytes offset in struct
    NULL,  // default value
    g1_interfaces__msg__TrajData__rosidl_typesupport_introspection_c__size_function__TrajData__points,  // size() function pointer
    g1_interfaces__msg__TrajData__rosidl_typesupport_introspection_c__get_const_function__TrajData__points,  // get_const(index) function pointer
    g1_interfaces__msg__TrajData__rosidl_typesupport_introspection_c__get_function__TrajData__points,  // get(index) function pointer
    g1_interfaces__msg__TrajData__rosidl_typesupport_introspection_c__fetch_function__TrajData__points,  // fetch(index, &value) function pointer
    g1_interfaces__msg__TrajData__rosidl_typesupport_introspection_c__assign_function__TrajData__points,  // assign(index, value) function pointer
    g1_interfaces__msg__TrajData__rosidl_typesupport_introspection_c__resize_function__TrajData__points  // resize(index) function pointer
  }
};

static const rosidl_typesupport_introspection_c__MessageMembers g1_interfaces__msg__TrajData__rosidl_typesupport_introspection_c__TrajData_message_members = {
  "g1_interfaces__msg",  // message namespace
  "TrajData",  // message name
  4,  // number of fields
  sizeof(g1_interfaces__msg__TrajData),
  g1_interfaces__msg__TrajData__rosidl_typesupport_introspection_c__TrajData_message_member_array,  // message members
  g1_interfaces__msg__TrajData__rosidl_typesupport_introspection_c__TrajData_init_function,  // function to initialize message memory (memory has to be allocated)
  g1_interfaces__msg__TrajData__rosidl_typesupport_introspection_c__TrajData_fini_function  // function to terminate message instance (will not free memory)
};

// this is not const since it must be initialized on first access
// since C does not allow non-integral compile-time constants
static rosidl_message_type_support_t g1_interfaces__msg__TrajData__rosidl_typesupport_introspection_c__TrajData_message_type_support_handle = {
  0,
  &g1_interfaces__msg__TrajData__rosidl_typesupport_introspection_c__TrajData_message_members,
  get_message_typesupport_handle_function,
};

ROSIDL_TYPESUPPORT_INTROSPECTION_C_EXPORT_g1_interfaces
const rosidl_message_type_support_t *
ROSIDL_TYPESUPPORT_INTERFACE__MESSAGE_SYMBOL_NAME(rosidl_typesupport_introspection_c, g1_interfaces, msg, TrajData)() {
  g1_interfaces__msg__TrajData__rosidl_typesupport_introspection_c__TrajData_message_member_array[3].members_ =
    ROSIDL_TYPESUPPORT_INTERFACE__MESSAGE_SYMBOL_NAME(rosidl_typesupport_introspection_c, g1_interfaces, msg, TrajPoint)();
  if (!g1_interfaces__msg__TrajData__rosidl_typesupport_introspection_c__TrajData_message_type_support_handle.typesupport_identifier) {
    g1_interfaces__msg__TrajData__rosidl_typesupport_introspection_c__TrajData_message_type_support_handle.typesupport_identifier =
      rosidl_typesupport_introspection_c__identifier;
  }
  return &g1_interfaces__msg__TrajData__rosidl_typesupport_introspection_c__TrajData_message_type_support_handle;
}
#ifdef __cplusplus
}
#endif
