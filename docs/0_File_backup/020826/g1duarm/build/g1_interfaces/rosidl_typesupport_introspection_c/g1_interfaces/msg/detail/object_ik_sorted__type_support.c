// generated from rosidl_typesupport_introspection_c/resource/idl__type_support.c.em
// with input from g1_interfaces:msg/ObjectIKSorted.idl
// generated code does not contain a copyright notice

#include <stddef.h>
#include "g1_interfaces/msg/detail/object_ik_sorted__rosidl_typesupport_introspection_c.h"
#include "g1_interfaces/msg/rosidl_typesupport_introspection_c__visibility_control.h"
#include "rosidl_typesupport_introspection_c/field_types.h"
#include "rosidl_typesupport_introspection_c/identifier.h"
#include "rosidl_typesupport_introspection_c/message_introspection.h"
#include "g1_interfaces/msg/detail/object_ik_sorted__functions.h"
#include "g1_interfaces/msg/detail/object_ik_sorted__struct.h"


// Include directives for member types
// Member `object_info`
#include "g1_interfaces/msg/object_info.h"
// Member `object_info`
#include "g1_interfaces/msg/detail/object_info__rosidl_typesupport_introspection_c.h"
// Member `action_info`
#include "g1_interfaces/msg/action_info.h"
// Member `action_info`
#include "g1_interfaces/msg/detail/action_info__rosidl_typesupport_introspection_c.h"
// Member `action_comp`
#include "g1_interfaces/msg/action_comp.h"
// Member `action_comp`
#include "g1_interfaces/msg/detail/action_comp__rosidl_typesupport_introspection_c.h"
// Member `grasp_target_variant`
// Member `grasp_offset_variant`
// Member `place_target_variant`
// Member `place_offset_variant`
#include "rosidl_runtime_c/string_functions.h"
// Member `q_grasp_target`
// Member `q_grasp_offset`
// Member `q_place_target`
// Member `q_place_offset`
// Member `q_offset`
// Member `q_target`
#include "rosidl_runtime_c/primitives_sequence_functions.h"
// Member `ik_grasp_target_comp`
// Member `ik_grasp_offset_comp`
// Member `ik_place_target_comp`
// Member `ik_place_offset_comp`
// Member `ik_offset_comp`
// Member `ik_target_comp`
#include "g1_interfaces/msg/ik_joints_comp.h"
// Member `ik_grasp_target_comp`
// Member `ik_grasp_offset_comp`
// Member `ik_place_target_comp`
// Member `ik_place_offset_comp`
// Member `ik_offset_comp`
// Member `ik_target_comp`
#include "g1_interfaces/msg/detail/ik_joints_comp__rosidl_typesupport_introspection_c.h"

#ifdef __cplusplus
extern "C"
{
#endif

void g1_interfaces__msg__ObjectIKSorted__rosidl_typesupport_introspection_c__ObjectIKSorted_init_function(
  void * message_memory, enum rosidl_runtime_c__message_initialization _init)
{
  // TODO(karsten1987): initializers are not yet implemented for typesupport c
  // see https://github.com/ros2/ros2/issues/397
  (void) _init;
  g1_interfaces__msg__ObjectIKSorted__init(message_memory);
}

void g1_interfaces__msg__ObjectIKSorted__rosidl_typesupport_introspection_c__ObjectIKSorted_fini_function(void * message_memory)
{
  g1_interfaces__msg__ObjectIKSorted__fini(message_memory);
}

size_t g1_interfaces__msg__ObjectIKSorted__rosidl_typesupport_introspection_c__size_function__ObjectIKSorted__q_grasp_target(
  const void * untyped_member)
{
  const rosidl_runtime_c__double__Sequence * member =
    (const rosidl_runtime_c__double__Sequence *)(untyped_member);
  return member->size;
}

const void * g1_interfaces__msg__ObjectIKSorted__rosidl_typesupport_introspection_c__get_const_function__ObjectIKSorted__q_grasp_target(
  const void * untyped_member, size_t index)
{
  const rosidl_runtime_c__double__Sequence * member =
    (const rosidl_runtime_c__double__Sequence *)(untyped_member);
  return &member->data[index];
}

void * g1_interfaces__msg__ObjectIKSorted__rosidl_typesupport_introspection_c__get_function__ObjectIKSorted__q_grasp_target(
  void * untyped_member, size_t index)
{
  rosidl_runtime_c__double__Sequence * member =
    (rosidl_runtime_c__double__Sequence *)(untyped_member);
  return &member->data[index];
}

void g1_interfaces__msg__ObjectIKSorted__rosidl_typesupport_introspection_c__fetch_function__ObjectIKSorted__q_grasp_target(
  const void * untyped_member, size_t index, void * untyped_value)
{
  const double * item =
    ((const double *)
    g1_interfaces__msg__ObjectIKSorted__rosidl_typesupport_introspection_c__get_const_function__ObjectIKSorted__q_grasp_target(untyped_member, index));
  double * value =
    (double *)(untyped_value);
  *value = *item;
}

void g1_interfaces__msg__ObjectIKSorted__rosidl_typesupport_introspection_c__assign_function__ObjectIKSorted__q_grasp_target(
  void * untyped_member, size_t index, const void * untyped_value)
{
  double * item =
    ((double *)
    g1_interfaces__msg__ObjectIKSorted__rosidl_typesupport_introspection_c__get_function__ObjectIKSorted__q_grasp_target(untyped_member, index));
  const double * value =
    (const double *)(untyped_value);
  *item = *value;
}

bool g1_interfaces__msg__ObjectIKSorted__rosidl_typesupport_introspection_c__resize_function__ObjectIKSorted__q_grasp_target(
  void * untyped_member, size_t size)
{
  rosidl_runtime_c__double__Sequence * member =
    (rosidl_runtime_c__double__Sequence *)(untyped_member);
  rosidl_runtime_c__double__Sequence__fini(member);
  return rosidl_runtime_c__double__Sequence__init(member, size);
}

size_t g1_interfaces__msg__ObjectIKSorted__rosidl_typesupport_introspection_c__size_function__ObjectIKSorted__q_grasp_offset(
  const void * untyped_member)
{
  const rosidl_runtime_c__double__Sequence * member =
    (const rosidl_runtime_c__double__Sequence *)(untyped_member);
  return member->size;
}

const void * g1_interfaces__msg__ObjectIKSorted__rosidl_typesupport_introspection_c__get_const_function__ObjectIKSorted__q_grasp_offset(
  const void * untyped_member, size_t index)
{
  const rosidl_runtime_c__double__Sequence * member =
    (const rosidl_runtime_c__double__Sequence *)(untyped_member);
  return &member->data[index];
}

void * g1_interfaces__msg__ObjectIKSorted__rosidl_typesupport_introspection_c__get_function__ObjectIKSorted__q_grasp_offset(
  void * untyped_member, size_t index)
{
  rosidl_runtime_c__double__Sequence * member =
    (rosidl_runtime_c__double__Sequence *)(untyped_member);
  return &member->data[index];
}

void g1_interfaces__msg__ObjectIKSorted__rosidl_typesupport_introspection_c__fetch_function__ObjectIKSorted__q_grasp_offset(
  const void * untyped_member, size_t index, void * untyped_value)
{
  const double * item =
    ((const double *)
    g1_interfaces__msg__ObjectIKSorted__rosidl_typesupport_introspection_c__get_const_function__ObjectIKSorted__q_grasp_offset(untyped_member, index));
  double * value =
    (double *)(untyped_value);
  *value = *item;
}

void g1_interfaces__msg__ObjectIKSorted__rosidl_typesupport_introspection_c__assign_function__ObjectIKSorted__q_grasp_offset(
  void * untyped_member, size_t index, const void * untyped_value)
{
  double * item =
    ((double *)
    g1_interfaces__msg__ObjectIKSorted__rosidl_typesupport_introspection_c__get_function__ObjectIKSorted__q_grasp_offset(untyped_member, index));
  const double * value =
    (const double *)(untyped_value);
  *item = *value;
}

bool g1_interfaces__msg__ObjectIKSorted__rosidl_typesupport_introspection_c__resize_function__ObjectIKSorted__q_grasp_offset(
  void * untyped_member, size_t size)
{
  rosidl_runtime_c__double__Sequence * member =
    (rosidl_runtime_c__double__Sequence *)(untyped_member);
  rosidl_runtime_c__double__Sequence__fini(member);
  return rosidl_runtime_c__double__Sequence__init(member, size);
}

size_t g1_interfaces__msg__ObjectIKSorted__rosidl_typesupport_introspection_c__size_function__ObjectIKSorted__q_place_target(
  const void * untyped_member)
{
  const rosidl_runtime_c__double__Sequence * member =
    (const rosidl_runtime_c__double__Sequence *)(untyped_member);
  return member->size;
}

const void * g1_interfaces__msg__ObjectIKSorted__rosidl_typesupport_introspection_c__get_const_function__ObjectIKSorted__q_place_target(
  const void * untyped_member, size_t index)
{
  const rosidl_runtime_c__double__Sequence * member =
    (const rosidl_runtime_c__double__Sequence *)(untyped_member);
  return &member->data[index];
}

void * g1_interfaces__msg__ObjectIKSorted__rosidl_typesupport_introspection_c__get_function__ObjectIKSorted__q_place_target(
  void * untyped_member, size_t index)
{
  rosidl_runtime_c__double__Sequence * member =
    (rosidl_runtime_c__double__Sequence *)(untyped_member);
  return &member->data[index];
}

void g1_interfaces__msg__ObjectIKSorted__rosidl_typesupport_introspection_c__fetch_function__ObjectIKSorted__q_place_target(
  const void * untyped_member, size_t index, void * untyped_value)
{
  const double * item =
    ((const double *)
    g1_interfaces__msg__ObjectIKSorted__rosidl_typesupport_introspection_c__get_const_function__ObjectIKSorted__q_place_target(untyped_member, index));
  double * value =
    (double *)(untyped_value);
  *value = *item;
}

void g1_interfaces__msg__ObjectIKSorted__rosidl_typesupport_introspection_c__assign_function__ObjectIKSorted__q_place_target(
  void * untyped_member, size_t index, const void * untyped_value)
{
  double * item =
    ((double *)
    g1_interfaces__msg__ObjectIKSorted__rosidl_typesupport_introspection_c__get_function__ObjectIKSorted__q_place_target(untyped_member, index));
  const double * value =
    (const double *)(untyped_value);
  *item = *value;
}

bool g1_interfaces__msg__ObjectIKSorted__rosidl_typesupport_introspection_c__resize_function__ObjectIKSorted__q_place_target(
  void * untyped_member, size_t size)
{
  rosidl_runtime_c__double__Sequence * member =
    (rosidl_runtime_c__double__Sequence *)(untyped_member);
  rosidl_runtime_c__double__Sequence__fini(member);
  return rosidl_runtime_c__double__Sequence__init(member, size);
}

size_t g1_interfaces__msg__ObjectIKSorted__rosidl_typesupport_introspection_c__size_function__ObjectIKSorted__q_place_offset(
  const void * untyped_member)
{
  const rosidl_runtime_c__double__Sequence * member =
    (const rosidl_runtime_c__double__Sequence *)(untyped_member);
  return member->size;
}

const void * g1_interfaces__msg__ObjectIKSorted__rosidl_typesupport_introspection_c__get_const_function__ObjectIKSorted__q_place_offset(
  const void * untyped_member, size_t index)
{
  const rosidl_runtime_c__double__Sequence * member =
    (const rosidl_runtime_c__double__Sequence *)(untyped_member);
  return &member->data[index];
}

void * g1_interfaces__msg__ObjectIKSorted__rosidl_typesupport_introspection_c__get_function__ObjectIKSorted__q_place_offset(
  void * untyped_member, size_t index)
{
  rosidl_runtime_c__double__Sequence * member =
    (rosidl_runtime_c__double__Sequence *)(untyped_member);
  return &member->data[index];
}

void g1_interfaces__msg__ObjectIKSorted__rosidl_typesupport_introspection_c__fetch_function__ObjectIKSorted__q_place_offset(
  const void * untyped_member, size_t index, void * untyped_value)
{
  const double * item =
    ((const double *)
    g1_interfaces__msg__ObjectIKSorted__rosidl_typesupport_introspection_c__get_const_function__ObjectIKSorted__q_place_offset(untyped_member, index));
  double * value =
    (double *)(untyped_value);
  *value = *item;
}

void g1_interfaces__msg__ObjectIKSorted__rosidl_typesupport_introspection_c__assign_function__ObjectIKSorted__q_place_offset(
  void * untyped_member, size_t index, const void * untyped_value)
{
  double * item =
    ((double *)
    g1_interfaces__msg__ObjectIKSorted__rosidl_typesupport_introspection_c__get_function__ObjectIKSorted__q_place_offset(untyped_member, index));
  const double * value =
    (const double *)(untyped_value);
  *item = *value;
}

bool g1_interfaces__msg__ObjectIKSorted__rosidl_typesupport_introspection_c__resize_function__ObjectIKSorted__q_place_offset(
  void * untyped_member, size_t size)
{
  rosidl_runtime_c__double__Sequence * member =
    (rosidl_runtime_c__double__Sequence *)(untyped_member);
  rosidl_runtime_c__double__Sequence__fini(member);
  return rosidl_runtime_c__double__Sequence__init(member, size);
}

size_t g1_interfaces__msg__ObjectIKSorted__rosidl_typesupport_introspection_c__size_function__ObjectIKSorted__q_offset(
  const void * untyped_member)
{
  const rosidl_runtime_c__double__Sequence * member =
    (const rosidl_runtime_c__double__Sequence *)(untyped_member);
  return member->size;
}

const void * g1_interfaces__msg__ObjectIKSorted__rosidl_typesupport_introspection_c__get_const_function__ObjectIKSorted__q_offset(
  const void * untyped_member, size_t index)
{
  const rosidl_runtime_c__double__Sequence * member =
    (const rosidl_runtime_c__double__Sequence *)(untyped_member);
  return &member->data[index];
}

void * g1_interfaces__msg__ObjectIKSorted__rosidl_typesupport_introspection_c__get_function__ObjectIKSorted__q_offset(
  void * untyped_member, size_t index)
{
  rosidl_runtime_c__double__Sequence * member =
    (rosidl_runtime_c__double__Sequence *)(untyped_member);
  return &member->data[index];
}

void g1_interfaces__msg__ObjectIKSorted__rosidl_typesupport_introspection_c__fetch_function__ObjectIKSorted__q_offset(
  const void * untyped_member, size_t index, void * untyped_value)
{
  const double * item =
    ((const double *)
    g1_interfaces__msg__ObjectIKSorted__rosidl_typesupport_introspection_c__get_const_function__ObjectIKSorted__q_offset(untyped_member, index));
  double * value =
    (double *)(untyped_value);
  *value = *item;
}

void g1_interfaces__msg__ObjectIKSorted__rosidl_typesupport_introspection_c__assign_function__ObjectIKSorted__q_offset(
  void * untyped_member, size_t index, const void * untyped_value)
{
  double * item =
    ((double *)
    g1_interfaces__msg__ObjectIKSorted__rosidl_typesupport_introspection_c__get_function__ObjectIKSorted__q_offset(untyped_member, index));
  const double * value =
    (const double *)(untyped_value);
  *item = *value;
}

bool g1_interfaces__msg__ObjectIKSorted__rosidl_typesupport_introspection_c__resize_function__ObjectIKSorted__q_offset(
  void * untyped_member, size_t size)
{
  rosidl_runtime_c__double__Sequence * member =
    (rosidl_runtime_c__double__Sequence *)(untyped_member);
  rosidl_runtime_c__double__Sequence__fini(member);
  return rosidl_runtime_c__double__Sequence__init(member, size);
}

size_t g1_interfaces__msg__ObjectIKSorted__rosidl_typesupport_introspection_c__size_function__ObjectIKSorted__q_target(
  const void * untyped_member)
{
  const rosidl_runtime_c__double__Sequence * member =
    (const rosidl_runtime_c__double__Sequence *)(untyped_member);
  return member->size;
}

const void * g1_interfaces__msg__ObjectIKSorted__rosidl_typesupport_introspection_c__get_const_function__ObjectIKSorted__q_target(
  const void * untyped_member, size_t index)
{
  const rosidl_runtime_c__double__Sequence * member =
    (const rosidl_runtime_c__double__Sequence *)(untyped_member);
  return &member->data[index];
}

void * g1_interfaces__msg__ObjectIKSorted__rosidl_typesupport_introspection_c__get_function__ObjectIKSorted__q_target(
  void * untyped_member, size_t index)
{
  rosidl_runtime_c__double__Sequence * member =
    (rosidl_runtime_c__double__Sequence *)(untyped_member);
  return &member->data[index];
}

void g1_interfaces__msg__ObjectIKSorted__rosidl_typesupport_introspection_c__fetch_function__ObjectIKSorted__q_target(
  const void * untyped_member, size_t index, void * untyped_value)
{
  const double * item =
    ((const double *)
    g1_interfaces__msg__ObjectIKSorted__rosidl_typesupport_introspection_c__get_const_function__ObjectIKSorted__q_target(untyped_member, index));
  double * value =
    (double *)(untyped_value);
  *value = *item;
}

void g1_interfaces__msg__ObjectIKSorted__rosidl_typesupport_introspection_c__assign_function__ObjectIKSorted__q_target(
  void * untyped_member, size_t index, const void * untyped_value)
{
  double * item =
    ((double *)
    g1_interfaces__msg__ObjectIKSorted__rosidl_typesupport_introspection_c__get_function__ObjectIKSorted__q_target(untyped_member, index));
  const double * value =
    (const double *)(untyped_value);
  *item = *value;
}

bool g1_interfaces__msg__ObjectIKSorted__rosidl_typesupport_introspection_c__resize_function__ObjectIKSorted__q_target(
  void * untyped_member, size_t size)
{
  rosidl_runtime_c__double__Sequence * member =
    (rosidl_runtime_c__double__Sequence *)(untyped_member);
  rosidl_runtime_c__double__Sequence__fini(member);
  return rosidl_runtime_c__double__Sequence__init(member, size);
}

static rosidl_typesupport_introspection_c__MessageMember g1_interfaces__msg__ObjectIKSorted__rosidl_typesupport_introspection_c__ObjectIKSorted_message_member_array[24] = {
  {
    "ik_success",  // name
    rosidl_typesupport_introspection_c__ROS_TYPE_BOOLEAN,  // type
    0,  // upper bound of string
    NULL,  // members of sub message
    false,  // is array
    0,  // array size
    false,  // is upper bound
    offsetof(g1_interfaces__msg__ObjectIKSorted, ik_success),  // bytes offset in struct
    NULL,  // default value
    NULL,  // size() function pointer
    NULL,  // get_const(index) function pointer
    NULL,  // get(index) function pointer
    NULL,  // fetch(index, &value) function pointer
    NULL,  // assign(index, value) function pointer
    NULL  // resize(index) function pointer
  },
  {
    "object_info",  // name
    rosidl_typesupport_introspection_c__ROS_TYPE_MESSAGE,  // type
    0,  // upper bound of string
    NULL,  // members of sub message (initialized later)
    false,  // is array
    0,  // array size
    false,  // is upper bound
    offsetof(g1_interfaces__msg__ObjectIKSorted, object_info),  // bytes offset in struct
    NULL,  // default value
    NULL,  // size() function pointer
    NULL,  // get_const(index) function pointer
    NULL,  // get(index) function pointer
    NULL,  // fetch(index, &value) function pointer
    NULL,  // assign(index, value) function pointer
    NULL  // resize(index) function pointer
  },
  {
    "action_info",  // name
    rosidl_typesupport_introspection_c__ROS_TYPE_MESSAGE,  // type
    0,  // upper bound of string
    NULL,  // members of sub message (initialized later)
    false,  // is array
    0,  // array size
    false,  // is upper bound
    offsetof(g1_interfaces__msg__ObjectIKSorted, action_info),  // bytes offset in struct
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
    offsetof(g1_interfaces__msg__ObjectIKSorted, action_comp),  // bytes offset in struct
    NULL,  // default value
    NULL,  // size() function pointer
    NULL,  // get_const(index) function pointer
    NULL,  // get(index) function pointer
    NULL,  // fetch(index, &value) function pointer
    NULL,  // assign(index, value) function pointer
    NULL  // resize(index) function pointer
  },
  {
    "q_sol_id",  // name
    rosidl_typesupport_introspection_c__ROS_TYPE_INT32,  // type
    0,  // upper bound of string
    NULL,  // members of sub message
    false,  // is array
    0,  // array size
    false,  // is upper bound
    offsetof(g1_interfaces__msg__ObjectIKSorted, q_sol_id),  // bytes offset in struct
    NULL,  // default value
    NULL,  // size() function pointer
    NULL,  // get_const(index) function pointer
    NULL,  // get(index) function pointer
    NULL,  // fetch(index, &value) function pointer
    NULL,  // assign(index, value) function pointer
    NULL  // resize(index) function pointer
  },
  {
    "grasp_target_variant",  // name
    rosidl_typesupport_introspection_c__ROS_TYPE_STRING,  // type
    0,  // upper bound of string
    NULL,  // members of sub message
    false,  // is array
    0,  // array size
    false,  // is upper bound
    offsetof(g1_interfaces__msg__ObjectIKSorted, grasp_target_variant),  // bytes offset in struct
    NULL,  // default value
    NULL,  // size() function pointer
    NULL,  // get_const(index) function pointer
    NULL,  // get(index) function pointer
    NULL,  // fetch(index, &value) function pointer
    NULL,  // assign(index, value) function pointer
    NULL  // resize(index) function pointer
  },
  {
    "grasp_offset_variant",  // name
    rosidl_typesupport_introspection_c__ROS_TYPE_STRING,  // type
    0,  // upper bound of string
    NULL,  // members of sub message
    false,  // is array
    0,  // array size
    false,  // is upper bound
    offsetof(g1_interfaces__msg__ObjectIKSorted, grasp_offset_variant),  // bytes offset in struct
    NULL,  // default value
    NULL,  // size() function pointer
    NULL,  // get_const(index) function pointer
    NULL,  // get(index) function pointer
    NULL,  // fetch(index, &value) function pointer
    NULL,  // assign(index, value) function pointer
    NULL  // resize(index) function pointer
  },
  {
    "q_grasp_target",  // name
    rosidl_typesupport_introspection_c__ROS_TYPE_DOUBLE,  // type
    0,  // upper bound of string
    NULL,  // members of sub message
    true,  // is array
    0,  // array size
    false,  // is upper bound
    offsetof(g1_interfaces__msg__ObjectIKSorted, q_grasp_target),  // bytes offset in struct
    NULL,  // default value
    g1_interfaces__msg__ObjectIKSorted__rosidl_typesupport_introspection_c__size_function__ObjectIKSorted__q_grasp_target,  // size() function pointer
    g1_interfaces__msg__ObjectIKSorted__rosidl_typesupport_introspection_c__get_const_function__ObjectIKSorted__q_grasp_target,  // get_const(index) function pointer
    g1_interfaces__msg__ObjectIKSorted__rosidl_typesupport_introspection_c__get_function__ObjectIKSorted__q_grasp_target,  // get(index) function pointer
    g1_interfaces__msg__ObjectIKSorted__rosidl_typesupport_introspection_c__fetch_function__ObjectIKSorted__q_grasp_target,  // fetch(index, &value) function pointer
    g1_interfaces__msg__ObjectIKSorted__rosidl_typesupport_introspection_c__assign_function__ObjectIKSorted__q_grasp_target,  // assign(index, value) function pointer
    g1_interfaces__msg__ObjectIKSorted__rosidl_typesupport_introspection_c__resize_function__ObjectIKSorted__q_grasp_target  // resize(index) function pointer
  },
  {
    "q_grasp_offset",  // name
    rosidl_typesupport_introspection_c__ROS_TYPE_DOUBLE,  // type
    0,  // upper bound of string
    NULL,  // members of sub message
    true,  // is array
    0,  // array size
    false,  // is upper bound
    offsetof(g1_interfaces__msg__ObjectIKSorted, q_grasp_offset),  // bytes offset in struct
    NULL,  // default value
    g1_interfaces__msg__ObjectIKSorted__rosidl_typesupport_introspection_c__size_function__ObjectIKSorted__q_grasp_offset,  // size() function pointer
    g1_interfaces__msg__ObjectIKSorted__rosidl_typesupport_introspection_c__get_const_function__ObjectIKSorted__q_grasp_offset,  // get_const(index) function pointer
    g1_interfaces__msg__ObjectIKSorted__rosidl_typesupport_introspection_c__get_function__ObjectIKSorted__q_grasp_offset,  // get(index) function pointer
    g1_interfaces__msg__ObjectIKSorted__rosidl_typesupport_introspection_c__fetch_function__ObjectIKSorted__q_grasp_offset,  // fetch(index, &value) function pointer
    g1_interfaces__msg__ObjectIKSorted__rosidl_typesupport_introspection_c__assign_function__ObjectIKSorted__q_grasp_offset,  // assign(index, value) function pointer
    g1_interfaces__msg__ObjectIKSorted__rosidl_typesupport_introspection_c__resize_function__ObjectIKSorted__q_grasp_offset  // resize(index) function pointer
  },
  {
    "ik_grasp_target_comp",  // name
    rosidl_typesupport_introspection_c__ROS_TYPE_MESSAGE,  // type
    0,  // upper bound of string
    NULL,  // members of sub message (initialized later)
    false,  // is array
    0,  // array size
    false,  // is upper bound
    offsetof(g1_interfaces__msg__ObjectIKSorted, ik_grasp_target_comp),  // bytes offset in struct
    NULL,  // default value
    NULL,  // size() function pointer
    NULL,  // get_const(index) function pointer
    NULL,  // get(index) function pointer
    NULL,  // fetch(index, &value) function pointer
    NULL,  // assign(index, value) function pointer
    NULL  // resize(index) function pointer
  },
  {
    "ik_grasp_offset_comp",  // name
    rosidl_typesupport_introspection_c__ROS_TYPE_MESSAGE,  // type
    0,  // upper bound of string
    NULL,  // members of sub message (initialized later)
    false,  // is array
    0,  // array size
    false,  // is upper bound
    offsetof(g1_interfaces__msg__ObjectIKSorted, ik_grasp_offset_comp),  // bytes offset in struct
    NULL,  // default value
    NULL,  // size() function pointer
    NULL,  // get_const(index) function pointer
    NULL,  // get(index) function pointer
    NULL,  // fetch(index, &value) function pointer
    NULL,  // assign(index, value) function pointer
    NULL  // resize(index) function pointer
  },
  {
    "grasp_total_cost",  // name
    rosidl_typesupport_introspection_c__ROS_TYPE_DOUBLE,  // type
    0,  // upper bound of string
    NULL,  // members of sub message
    false,  // is array
    0,  // array size
    false,  // is upper bound
    offsetof(g1_interfaces__msg__ObjectIKSorted, grasp_total_cost),  // bytes offset in struct
    NULL,  // default value
    NULL,  // size() function pointer
    NULL,  // get_const(index) function pointer
    NULL,  // get(index) function pointer
    NULL,  // fetch(index, &value) function pointer
    NULL,  // assign(index, value) function pointer
    NULL  // resize(index) function pointer
  },
  {
    "place_target_variant",  // name
    rosidl_typesupport_introspection_c__ROS_TYPE_STRING,  // type
    0,  // upper bound of string
    NULL,  // members of sub message
    false,  // is array
    0,  // array size
    false,  // is upper bound
    offsetof(g1_interfaces__msg__ObjectIKSorted, place_target_variant),  // bytes offset in struct
    NULL,  // default value
    NULL,  // size() function pointer
    NULL,  // get_const(index) function pointer
    NULL,  // get(index) function pointer
    NULL,  // fetch(index, &value) function pointer
    NULL,  // assign(index, value) function pointer
    NULL  // resize(index) function pointer
  },
  {
    "place_offset_variant",  // name
    rosidl_typesupport_introspection_c__ROS_TYPE_STRING,  // type
    0,  // upper bound of string
    NULL,  // members of sub message
    false,  // is array
    0,  // array size
    false,  // is upper bound
    offsetof(g1_interfaces__msg__ObjectIKSorted, place_offset_variant),  // bytes offset in struct
    NULL,  // default value
    NULL,  // size() function pointer
    NULL,  // get_const(index) function pointer
    NULL,  // get(index) function pointer
    NULL,  // fetch(index, &value) function pointer
    NULL,  // assign(index, value) function pointer
    NULL  // resize(index) function pointer
  },
  {
    "q_place_target",  // name
    rosidl_typesupport_introspection_c__ROS_TYPE_DOUBLE,  // type
    0,  // upper bound of string
    NULL,  // members of sub message
    true,  // is array
    0,  // array size
    false,  // is upper bound
    offsetof(g1_interfaces__msg__ObjectIKSorted, q_place_target),  // bytes offset in struct
    NULL,  // default value
    g1_interfaces__msg__ObjectIKSorted__rosidl_typesupport_introspection_c__size_function__ObjectIKSorted__q_place_target,  // size() function pointer
    g1_interfaces__msg__ObjectIKSorted__rosidl_typesupport_introspection_c__get_const_function__ObjectIKSorted__q_place_target,  // get_const(index) function pointer
    g1_interfaces__msg__ObjectIKSorted__rosidl_typesupport_introspection_c__get_function__ObjectIKSorted__q_place_target,  // get(index) function pointer
    g1_interfaces__msg__ObjectIKSorted__rosidl_typesupport_introspection_c__fetch_function__ObjectIKSorted__q_place_target,  // fetch(index, &value) function pointer
    g1_interfaces__msg__ObjectIKSorted__rosidl_typesupport_introspection_c__assign_function__ObjectIKSorted__q_place_target,  // assign(index, value) function pointer
    g1_interfaces__msg__ObjectIKSorted__rosidl_typesupport_introspection_c__resize_function__ObjectIKSorted__q_place_target  // resize(index) function pointer
  },
  {
    "q_place_offset",  // name
    rosidl_typesupport_introspection_c__ROS_TYPE_DOUBLE,  // type
    0,  // upper bound of string
    NULL,  // members of sub message
    true,  // is array
    0,  // array size
    false,  // is upper bound
    offsetof(g1_interfaces__msg__ObjectIKSorted, q_place_offset),  // bytes offset in struct
    NULL,  // default value
    g1_interfaces__msg__ObjectIKSorted__rosidl_typesupport_introspection_c__size_function__ObjectIKSorted__q_place_offset,  // size() function pointer
    g1_interfaces__msg__ObjectIKSorted__rosidl_typesupport_introspection_c__get_const_function__ObjectIKSorted__q_place_offset,  // get_const(index) function pointer
    g1_interfaces__msg__ObjectIKSorted__rosidl_typesupport_introspection_c__get_function__ObjectIKSorted__q_place_offset,  // get(index) function pointer
    g1_interfaces__msg__ObjectIKSorted__rosidl_typesupport_introspection_c__fetch_function__ObjectIKSorted__q_place_offset,  // fetch(index, &value) function pointer
    g1_interfaces__msg__ObjectIKSorted__rosidl_typesupport_introspection_c__assign_function__ObjectIKSorted__q_place_offset,  // assign(index, value) function pointer
    g1_interfaces__msg__ObjectIKSorted__rosidl_typesupport_introspection_c__resize_function__ObjectIKSorted__q_place_offset  // resize(index) function pointer
  },
  {
    "ik_place_target_comp",  // name
    rosidl_typesupport_introspection_c__ROS_TYPE_MESSAGE,  // type
    0,  // upper bound of string
    NULL,  // members of sub message (initialized later)
    false,  // is array
    0,  // array size
    false,  // is upper bound
    offsetof(g1_interfaces__msg__ObjectIKSorted, ik_place_target_comp),  // bytes offset in struct
    NULL,  // default value
    NULL,  // size() function pointer
    NULL,  // get_const(index) function pointer
    NULL,  // get(index) function pointer
    NULL,  // fetch(index, &value) function pointer
    NULL,  // assign(index, value) function pointer
    NULL  // resize(index) function pointer
  },
  {
    "ik_place_offset_comp",  // name
    rosidl_typesupport_introspection_c__ROS_TYPE_MESSAGE,  // type
    0,  // upper bound of string
    NULL,  // members of sub message (initialized later)
    false,  // is array
    0,  // array size
    false,  // is upper bound
    offsetof(g1_interfaces__msg__ObjectIKSorted, ik_place_offset_comp),  // bytes offset in struct
    NULL,  // default value
    NULL,  // size() function pointer
    NULL,  // get_const(index) function pointer
    NULL,  // get(index) function pointer
    NULL,  // fetch(index, &value) function pointer
    NULL,  // assign(index, value) function pointer
    NULL  // resize(index) function pointer
  },
  {
    "place_total_cost",  // name
    rosidl_typesupport_introspection_c__ROS_TYPE_DOUBLE,  // type
    0,  // upper bound of string
    NULL,  // members of sub message
    false,  // is array
    0,  // array size
    false,  // is upper bound
    offsetof(g1_interfaces__msg__ObjectIKSorted, place_total_cost),  // bytes offset in struct
    NULL,  // default value
    NULL,  // size() function pointer
    NULL,  // get_const(index) function pointer
    NULL,  // get(index) function pointer
    NULL,  // fetch(index, &value) function pointer
    NULL,  // assign(index, value) function pointer
    NULL  // resize(index) function pointer
  },
  {
    "q_offset",  // name
    rosidl_typesupport_introspection_c__ROS_TYPE_DOUBLE,  // type
    0,  // upper bound of string
    NULL,  // members of sub message
    true,  // is array
    0,  // array size
    false,  // is upper bound
    offsetof(g1_interfaces__msg__ObjectIKSorted, q_offset),  // bytes offset in struct
    NULL,  // default value
    g1_interfaces__msg__ObjectIKSorted__rosidl_typesupport_introspection_c__size_function__ObjectIKSorted__q_offset,  // size() function pointer
    g1_interfaces__msg__ObjectIKSorted__rosidl_typesupport_introspection_c__get_const_function__ObjectIKSorted__q_offset,  // get_const(index) function pointer
    g1_interfaces__msg__ObjectIKSorted__rosidl_typesupport_introspection_c__get_function__ObjectIKSorted__q_offset,  // get(index) function pointer
    g1_interfaces__msg__ObjectIKSorted__rosidl_typesupport_introspection_c__fetch_function__ObjectIKSorted__q_offset,  // fetch(index, &value) function pointer
    g1_interfaces__msg__ObjectIKSorted__rosidl_typesupport_introspection_c__assign_function__ObjectIKSorted__q_offset,  // assign(index, value) function pointer
    g1_interfaces__msg__ObjectIKSorted__rosidl_typesupport_introspection_c__resize_function__ObjectIKSorted__q_offset  // resize(index) function pointer
  },
  {
    "q_target",  // name
    rosidl_typesupport_introspection_c__ROS_TYPE_DOUBLE,  // type
    0,  // upper bound of string
    NULL,  // members of sub message
    true,  // is array
    0,  // array size
    false,  // is upper bound
    offsetof(g1_interfaces__msg__ObjectIKSorted, q_target),  // bytes offset in struct
    NULL,  // default value
    g1_interfaces__msg__ObjectIKSorted__rosidl_typesupport_introspection_c__size_function__ObjectIKSorted__q_target,  // size() function pointer
    g1_interfaces__msg__ObjectIKSorted__rosidl_typesupport_introspection_c__get_const_function__ObjectIKSorted__q_target,  // get_const(index) function pointer
    g1_interfaces__msg__ObjectIKSorted__rosidl_typesupport_introspection_c__get_function__ObjectIKSorted__q_target,  // get(index) function pointer
    g1_interfaces__msg__ObjectIKSorted__rosidl_typesupport_introspection_c__fetch_function__ObjectIKSorted__q_target,  // fetch(index, &value) function pointer
    g1_interfaces__msg__ObjectIKSorted__rosidl_typesupport_introspection_c__assign_function__ObjectIKSorted__q_target,  // assign(index, value) function pointer
    g1_interfaces__msg__ObjectIKSorted__rosidl_typesupport_introspection_c__resize_function__ObjectIKSorted__q_target  // resize(index) function pointer
  },
  {
    "ik_offset_comp",  // name
    rosidl_typesupport_introspection_c__ROS_TYPE_MESSAGE,  // type
    0,  // upper bound of string
    NULL,  // members of sub message (initialized later)
    false,  // is array
    0,  // array size
    false,  // is upper bound
    offsetof(g1_interfaces__msg__ObjectIKSorted, ik_offset_comp),  // bytes offset in struct
    NULL,  // default value
    NULL,  // size() function pointer
    NULL,  // get_const(index) function pointer
    NULL,  // get(index) function pointer
    NULL,  // fetch(index, &value) function pointer
    NULL,  // assign(index, value) function pointer
    NULL  // resize(index) function pointer
  },
  {
    "ik_target_comp",  // name
    rosidl_typesupport_introspection_c__ROS_TYPE_MESSAGE,  // type
    0,  // upper bound of string
    NULL,  // members of sub message (initialized later)
    false,  // is array
    0,  // array size
    false,  // is upper bound
    offsetof(g1_interfaces__msg__ObjectIKSorted, ik_target_comp),  // bytes offset in struct
    NULL,  // default value
    NULL,  // size() function pointer
    NULL,  // get_const(index) function pointer
    NULL,  // get(index) function pointer
    NULL,  // fetch(index, &value) function pointer
    NULL,  // assign(index, value) function pointer
    NULL  // resize(index) function pointer
  },
  {
    "sort_cost",  // name
    rosidl_typesupport_introspection_c__ROS_TYPE_DOUBLE,  // type
    0,  // upper bound of string
    NULL,  // members of sub message
    false,  // is array
    0,  // array size
    false,  // is upper bound
    offsetof(g1_interfaces__msg__ObjectIKSorted, sort_cost),  // bytes offset in struct
    NULL,  // default value
    NULL,  // size() function pointer
    NULL,  // get_const(index) function pointer
    NULL,  // get(index) function pointer
    NULL,  // fetch(index, &value) function pointer
    NULL,  // assign(index, value) function pointer
    NULL  // resize(index) function pointer
  }
};

static const rosidl_typesupport_introspection_c__MessageMembers g1_interfaces__msg__ObjectIKSorted__rosidl_typesupport_introspection_c__ObjectIKSorted_message_members = {
  "g1_interfaces__msg",  // message namespace
  "ObjectIKSorted",  // message name
  24,  // number of fields
  sizeof(g1_interfaces__msg__ObjectIKSorted),
  g1_interfaces__msg__ObjectIKSorted__rosidl_typesupport_introspection_c__ObjectIKSorted_message_member_array,  // message members
  g1_interfaces__msg__ObjectIKSorted__rosidl_typesupport_introspection_c__ObjectIKSorted_init_function,  // function to initialize message memory (memory has to be allocated)
  g1_interfaces__msg__ObjectIKSorted__rosidl_typesupport_introspection_c__ObjectIKSorted_fini_function  // function to terminate message instance (will not free memory)
};

// this is not const since it must be initialized on first access
// since C does not allow non-integral compile-time constants
static rosidl_message_type_support_t g1_interfaces__msg__ObjectIKSorted__rosidl_typesupport_introspection_c__ObjectIKSorted_message_type_support_handle = {
  0,
  &g1_interfaces__msg__ObjectIKSorted__rosidl_typesupport_introspection_c__ObjectIKSorted_message_members,
  get_message_typesupport_handle_function,
};

ROSIDL_TYPESUPPORT_INTROSPECTION_C_EXPORT_g1_interfaces
const rosidl_message_type_support_t *
ROSIDL_TYPESUPPORT_INTERFACE__MESSAGE_SYMBOL_NAME(rosidl_typesupport_introspection_c, g1_interfaces, msg, ObjectIKSorted)() {
  g1_interfaces__msg__ObjectIKSorted__rosidl_typesupport_introspection_c__ObjectIKSorted_message_member_array[1].members_ =
    ROSIDL_TYPESUPPORT_INTERFACE__MESSAGE_SYMBOL_NAME(rosidl_typesupport_introspection_c, g1_interfaces, msg, ObjectInfo)();
  g1_interfaces__msg__ObjectIKSorted__rosidl_typesupport_introspection_c__ObjectIKSorted_message_member_array[2].members_ =
    ROSIDL_TYPESUPPORT_INTERFACE__MESSAGE_SYMBOL_NAME(rosidl_typesupport_introspection_c, g1_interfaces, msg, ActionInfo)();
  g1_interfaces__msg__ObjectIKSorted__rosidl_typesupport_introspection_c__ObjectIKSorted_message_member_array[3].members_ =
    ROSIDL_TYPESUPPORT_INTERFACE__MESSAGE_SYMBOL_NAME(rosidl_typesupport_introspection_c, g1_interfaces, msg, ActionComp)();
  g1_interfaces__msg__ObjectIKSorted__rosidl_typesupport_introspection_c__ObjectIKSorted_message_member_array[9].members_ =
    ROSIDL_TYPESUPPORT_INTERFACE__MESSAGE_SYMBOL_NAME(rosidl_typesupport_introspection_c, g1_interfaces, msg, IKJointsComp)();
  g1_interfaces__msg__ObjectIKSorted__rosidl_typesupport_introspection_c__ObjectIKSorted_message_member_array[10].members_ =
    ROSIDL_TYPESUPPORT_INTERFACE__MESSAGE_SYMBOL_NAME(rosidl_typesupport_introspection_c, g1_interfaces, msg, IKJointsComp)();
  g1_interfaces__msg__ObjectIKSorted__rosidl_typesupport_introspection_c__ObjectIKSorted_message_member_array[16].members_ =
    ROSIDL_TYPESUPPORT_INTERFACE__MESSAGE_SYMBOL_NAME(rosidl_typesupport_introspection_c, g1_interfaces, msg, IKJointsComp)();
  g1_interfaces__msg__ObjectIKSorted__rosidl_typesupport_introspection_c__ObjectIKSorted_message_member_array[17].members_ =
    ROSIDL_TYPESUPPORT_INTERFACE__MESSAGE_SYMBOL_NAME(rosidl_typesupport_introspection_c, g1_interfaces, msg, IKJointsComp)();
  g1_interfaces__msg__ObjectIKSorted__rosidl_typesupport_introspection_c__ObjectIKSorted_message_member_array[21].members_ =
    ROSIDL_TYPESUPPORT_INTERFACE__MESSAGE_SYMBOL_NAME(rosidl_typesupport_introspection_c, g1_interfaces, msg, IKJointsComp)();
  g1_interfaces__msg__ObjectIKSorted__rosidl_typesupport_introspection_c__ObjectIKSorted_message_member_array[22].members_ =
    ROSIDL_TYPESUPPORT_INTERFACE__MESSAGE_SYMBOL_NAME(rosidl_typesupport_introspection_c, g1_interfaces, msg, IKJointsComp)();
  if (!g1_interfaces__msg__ObjectIKSorted__rosidl_typesupport_introspection_c__ObjectIKSorted_message_type_support_handle.typesupport_identifier) {
    g1_interfaces__msg__ObjectIKSorted__rosidl_typesupport_introspection_c__ObjectIKSorted_message_type_support_handle.typesupport_identifier =
      rosidl_typesupport_introspection_c__identifier;
  }
  return &g1_interfaces__msg__ObjectIKSorted__rosidl_typesupport_introspection_c__ObjectIKSorted_message_type_support_handle;
}
#ifdef __cplusplus
}
#endif
