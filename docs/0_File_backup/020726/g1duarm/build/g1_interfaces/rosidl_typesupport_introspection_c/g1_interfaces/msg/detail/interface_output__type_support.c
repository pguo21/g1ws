// generated from rosidl_typesupport_introspection_c/resource/idl__type_support.c.em
// with input from g1_interfaces:msg/InterfaceOutput.idl
// generated code does not contain a copyright notice

#include <stddef.h>
#include "g1_interfaces/msg/detail/interface_output__rosidl_typesupport_introspection_c.h"
#include "g1_interfaces/msg/rosidl_typesupport_introspection_c__visibility_control.h"
#include "rosidl_typesupport_introspection_c/field_types.h"
#include "rosidl_typesupport_introspection_c/identifier.h"
#include "rosidl_typesupport_introspection_c/message_introspection.h"
#include "g1_interfaces/msg/detail/interface_output__functions.h"
#include "g1_interfaces/msg/detail/interface_output__struct.h"


// Include directives for member types
// Member `header`
#include "std_msgs/msg/header.h"
// Member `header`
#include "std_msgs/msg/detail/header__rosidl_typesupport_introspection_c.h"
// Member `task_type`
// Member `arm_num`
#include "rosidl_runtime_c/string_functions.h"
// Member `grasp_targets`
#include "g1_interfaces/msg/grasp_target.h"
// Member `grasp_targets`
#include "g1_interfaces/msg/detail/grasp_target__rosidl_typesupport_introspection_c.h"
// Member `place_targets`
#include "g1_interfaces/msg/place_target.h"
// Member `place_targets`
#include "g1_interfaces/msg/detail/place_target__rosidl_typesupport_introspection_c.h"

#ifdef __cplusplus
extern "C"
{
#endif

void g1_interfaces__msg__InterfaceOutput__rosidl_typesupport_introspection_c__InterfaceOutput_init_function(
  void * message_memory, enum rosidl_runtime_c__message_initialization _init)
{
  // TODO(karsten1987): initializers are not yet implemented for typesupport c
  // see https://github.com/ros2/ros2/issues/397
  (void) _init;
  g1_interfaces__msg__InterfaceOutput__init(message_memory);
}

void g1_interfaces__msg__InterfaceOutput__rosidl_typesupport_introspection_c__InterfaceOutput_fini_function(void * message_memory)
{
  g1_interfaces__msg__InterfaceOutput__fini(message_memory);
}

size_t g1_interfaces__msg__InterfaceOutput__rosidl_typesupport_introspection_c__size_function__InterfaceOutput__grasp_targets(
  const void * untyped_member)
{
  const g1_interfaces__msg__GraspTarget__Sequence * member =
    (const g1_interfaces__msg__GraspTarget__Sequence *)(untyped_member);
  return member->size;
}

const void * g1_interfaces__msg__InterfaceOutput__rosidl_typesupport_introspection_c__get_const_function__InterfaceOutput__grasp_targets(
  const void * untyped_member, size_t index)
{
  const g1_interfaces__msg__GraspTarget__Sequence * member =
    (const g1_interfaces__msg__GraspTarget__Sequence *)(untyped_member);
  return &member->data[index];
}

void * g1_interfaces__msg__InterfaceOutput__rosidl_typesupport_introspection_c__get_function__InterfaceOutput__grasp_targets(
  void * untyped_member, size_t index)
{
  g1_interfaces__msg__GraspTarget__Sequence * member =
    (g1_interfaces__msg__GraspTarget__Sequence *)(untyped_member);
  return &member->data[index];
}

void g1_interfaces__msg__InterfaceOutput__rosidl_typesupport_introspection_c__fetch_function__InterfaceOutput__grasp_targets(
  const void * untyped_member, size_t index, void * untyped_value)
{
  const g1_interfaces__msg__GraspTarget * item =
    ((const g1_interfaces__msg__GraspTarget *)
    g1_interfaces__msg__InterfaceOutput__rosidl_typesupport_introspection_c__get_const_function__InterfaceOutput__grasp_targets(untyped_member, index));
  g1_interfaces__msg__GraspTarget * value =
    (g1_interfaces__msg__GraspTarget *)(untyped_value);
  *value = *item;
}

void g1_interfaces__msg__InterfaceOutput__rosidl_typesupport_introspection_c__assign_function__InterfaceOutput__grasp_targets(
  void * untyped_member, size_t index, const void * untyped_value)
{
  g1_interfaces__msg__GraspTarget * item =
    ((g1_interfaces__msg__GraspTarget *)
    g1_interfaces__msg__InterfaceOutput__rosidl_typesupport_introspection_c__get_function__InterfaceOutput__grasp_targets(untyped_member, index));
  const g1_interfaces__msg__GraspTarget * value =
    (const g1_interfaces__msg__GraspTarget *)(untyped_value);
  *item = *value;
}

bool g1_interfaces__msg__InterfaceOutput__rosidl_typesupport_introspection_c__resize_function__InterfaceOutput__grasp_targets(
  void * untyped_member, size_t size)
{
  g1_interfaces__msg__GraspTarget__Sequence * member =
    (g1_interfaces__msg__GraspTarget__Sequence *)(untyped_member);
  g1_interfaces__msg__GraspTarget__Sequence__fini(member);
  return g1_interfaces__msg__GraspTarget__Sequence__init(member, size);
}

size_t g1_interfaces__msg__InterfaceOutput__rosidl_typesupport_introspection_c__size_function__InterfaceOutput__place_targets(
  const void * untyped_member)
{
  const g1_interfaces__msg__PlaceTarget__Sequence * member =
    (const g1_interfaces__msg__PlaceTarget__Sequence *)(untyped_member);
  return member->size;
}

const void * g1_interfaces__msg__InterfaceOutput__rosidl_typesupport_introspection_c__get_const_function__InterfaceOutput__place_targets(
  const void * untyped_member, size_t index)
{
  const g1_interfaces__msg__PlaceTarget__Sequence * member =
    (const g1_interfaces__msg__PlaceTarget__Sequence *)(untyped_member);
  return &member->data[index];
}

void * g1_interfaces__msg__InterfaceOutput__rosidl_typesupport_introspection_c__get_function__InterfaceOutput__place_targets(
  void * untyped_member, size_t index)
{
  g1_interfaces__msg__PlaceTarget__Sequence * member =
    (g1_interfaces__msg__PlaceTarget__Sequence *)(untyped_member);
  return &member->data[index];
}

void g1_interfaces__msg__InterfaceOutput__rosidl_typesupport_introspection_c__fetch_function__InterfaceOutput__place_targets(
  const void * untyped_member, size_t index, void * untyped_value)
{
  const g1_interfaces__msg__PlaceTarget * item =
    ((const g1_interfaces__msg__PlaceTarget *)
    g1_interfaces__msg__InterfaceOutput__rosidl_typesupport_introspection_c__get_const_function__InterfaceOutput__place_targets(untyped_member, index));
  g1_interfaces__msg__PlaceTarget * value =
    (g1_interfaces__msg__PlaceTarget *)(untyped_value);
  *value = *item;
}

void g1_interfaces__msg__InterfaceOutput__rosidl_typesupport_introspection_c__assign_function__InterfaceOutput__place_targets(
  void * untyped_member, size_t index, const void * untyped_value)
{
  g1_interfaces__msg__PlaceTarget * item =
    ((g1_interfaces__msg__PlaceTarget *)
    g1_interfaces__msg__InterfaceOutput__rosidl_typesupport_introspection_c__get_function__InterfaceOutput__place_targets(untyped_member, index));
  const g1_interfaces__msg__PlaceTarget * value =
    (const g1_interfaces__msg__PlaceTarget *)(untyped_value);
  *item = *value;
}

bool g1_interfaces__msg__InterfaceOutput__rosidl_typesupport_introspection_c__resize_function__InterfaceOutput__place_targets(
  void * untyped_member, size_t size)
{
  g1_interfaces__msg__PlaceTarget__Sequence * member =
    (g1_interfaces__msg__PlaceTarget__Sequence *)(untyped_member);
  g1_interfaces__msg__PlaceTarget__Sequence__fini(member);
  return g1_interfaces__msg__PlaceTarget__Sequence__init(member, size);
}

static rosidl_typesupport_introspection_c__MessageMember g1_interfaces__msg__InterfaceOutput__rosidl_typesupport_introspection_c__InterfaceOutput_message_member_array[6] = {
  {
    "header",  // name
    rosidl_typesupport_introspection_c__ROS_TYPE_MESSAGE,  // type
    0,  // upper bound of string
    NULL,  // members of sub message (initialized later)
    false,  // is array
    0,  // array size
    false,  // is upper bound
    offsetof(g1_interfaces__msg__InterfaceOutput, header),  // bytes offset in struct
    NULL,  // default value
    NULL,  // size() function pointer
    NULL,  // get_const(index) function pointer
    NULL,  // get(index) function pointer
    NULL,  // fetch(index, &value) function pointer
    NULL,  // assign(index, value) function pointer
    NULL  // resize(index) function pointer
  },
  {
    "scene_id",  // name
    rosidl_typesupport_introspection_c__ROS_TYPE_INT32,  // type
    0,  // upper bound of string
    NULL,  // members of sub message
    false,  // is array
    0,  // array size
    false,  // is upper bound
    offsetof(g1_interfaces__msg__InterfaceOutput, scene_id),  // bytes offset in struct
    NULL,  // default value
    NULL,  // size() function pointer
    NULL,  // get_const(index) function pointer
    NULL,  // get(index) function pointer
    NULL,  // fetch(index, &value) function pointer
    NULL,  // assign(index, value) function pointer
    NULL  // resize(index) function pointer
  },
  {
    "task_type",  // name
    rosidl_typesupport_introspection_c__ROS_TYPE_STRING,  // type
    0,  // upper bound of string
    NULL,  // members of sub message
    false,  // is array
    0,  // array size
    false,  // is upper bound
    offsetof(g1_interfaces__msg__InterfaceOutput, task_type),  // bytes offset in struct
    NULL,  // default value
    NULL,  // size() function pointer
    NULL,  // get_const(index) function pointer
    NULL,  // get(index) function pointer
    NULL,  // fetch(index, &value) function pointer
    NULL,  // assign(index, value) function pointer
    NULL  // resize(index) function pointer
  },
  {
    "arm_num",  // name
    rosidl_typesupport_introspection_c__ROS_TYPE_STRING,  // type
    0,  // upper bound of string
    NULL,  // members of sub message
    false,  // is array
    0,  // array size
    false,  // is upper bound
    offsetof(g1_interfaces__msg__InterfaceOutput, arm_num),  // bytes offset in struct
    NULL,  // default value
    NULL,  // size() function pointer
    NULL,  // get_const(index) function pointer
    NULL,  // get(index) function pointer
    NULL,  // fetch(index, &value) function pointer
    NULL,  // assign(index, value) function pointer
    NULL  // resize(index) function pointer
  },
  {
    "grasp_targets",  // name
    rosidl_typesupport_introspection_c__ROS_TYPE_MESSAGE,  // type
    0,  // upper bound of string
    NULL,  // members of sub message (initialized later)
    true,  // is array
    0,  // array size
    false,  // is upper bound
    offsetof(g1_interfaces__msg__InterfaceOutput, grasp_targets),  // bytes offset in struct
    NULL,  // default value
    g1_interfaces__msg__InterfaceOutput__rosidl_typesupport_introspection_c__size_function__InterfaceOutput__grasp_targets,  // size() function pointer
    g1_interfaces__msg__InterfaceOutput__rosidl_typesupport_introspection_c__get_const_function__InterfaceOutput__grasp_targets,  // get_const(index) function pointer
    g1_interfaces__msg__InterfaceOutput__rosidl_typesupport_introspection_c__get_function__InterfaceOutput__grasp_targets,  // get(index) function pointer
    g1_interfaces__msg__InterfaceOutput__rosidl_typesupport_introspection_c__fetch_function__InterfaceOutput__grasp_targets,  // fetch(index, &value) function pointer
    g1_interfaces__msg__InterfaceOutput__rosidl_typesupport_introspection_c__assign_function__InterfaceOutput__grasp_targets,  // assign(index, value) function pointer
    g1_interfaces__msg__InterfaceOutput__rosidl_typesupport_introspection_c__resize_function__InterfaceOutput__grasp_targets  // resize(index) function pointer
  },
  {
    "place_targets",  // name
    rosidl_typesupport_introspection_c__ROS_TYPE_MESSAGE,  // type
    0,  // upper bound of string
    NULL,  // members of sub message (initialized later)
    true,  // is array
    0,  // array size
    false,  // is upper bound
    offsetof(g1_interfaces__msg__InterfaceOutput, place_targets),  // bytes offset in struct
    NULL,  // default value
    g1_interfaces__msg__InterfaceOutput__rosidl_typesupport_introspection_c__size_function__InterfaceOutput__place_targets,  // size() function pointer
    g1_interfaces__msg__InterfaceOutput__rosidl_typesupport_introspection_c__get_const_function__InterfaceOutput__place_targets,  // get_const(index) function pointer
    g1_interfaces__msg__InterfaceOutput__rosidl_typesupport_introspection_c__get_function__InterfaceOutput__place_targets,  // get(index) function pointer
    g1_interfaces__msg__InterfaceOutput__rosidl_typesupport_introspection_c__fetch_function__InterfaceOutput__place_targets,  // fetch(index, &value) function pointer
    g1_interfaces__msg__InterfaceOutput__rosidl_typesupport_introspection_c__assign_function__InterfaceOutput__place_targets,  // assign(index, value) function pointer
    g1_interfaces__msg__InterfaceOutput__rosidl_typesupport_introspection_c__resize_function__InterfaceOutput__place_targets  // resize(index) function pointer
  }
};

static const rosidl_typesupport_introspection_c__MessageMembers g1_interfaces__msg__InterfaceOutput__rosidl_typesupport_introspection_c__InterfaceOutput_message_members = {
  "g1_interfaces__msg",  // message namespace
  "InterfaceOutput",  // message name
  6,  // number of fields
  sizeof(g1_interfaces__msg__InterfaceOutput),
  g1_interfaces__msg__InterfaceOutput__rosidl_typesupport_introspection_c__InterfaceOutput_message_member_array,  // message members
  g1_interfaces__msg__InterfaceOutput__rosidl_typesupport_introspection_c__InterfaceOutput_init_function,  // function to initialize message memory (memory has to be allocated)
  g1_interfaces__msg__InterfaceOutput__rosidl_typesupport_introspection_c__InterfaceOutput_fini_function  // function to terminate message instance (will not free memory)
};

// this is not const since it must be initialized on first access
// since C does not allow non-integral compile-time constants
static rosidl_message_type_support_t g1_interfaces__msg__InterfaceOutput__rosidl_typesupport_introspection_c__InterfaceOutput_message_type_support_handle = {
  0,
  &g1_interfaces__msg__InterfaceOutput__rosidl_typesupport_introspection_c__InterfaceOutput_message_members,
  get_message_typesupport_handle_function,
};

ROSIDL_TYPESUPPORT_INTROSPECTION_C_EXPORT_g1_interfaces
const rosidl_message_type_support_t *
ROSIDL_TYPESUPPORT_INTERFACE__MESSAGE_SYMBOL_NAME(rosidl_typesupport_introspection_c, g1_interfaces, msg, InterfaceOutput)() {
  g1_interfaces__msg__InterfaceOutput__rosidl_typesupport_introspection_c__InterfaceOutput_message_member_array[0].members_ =
    ROSIDL_TYPESUPPORT_INTERFACE__MESSAGE_SYMBOL_NAME(rosidl_typesupport_introspection_c, std_msgs, msg, Header)();
  g1_interfaces__msg__InterfaceOutput__rosidl_typesupport_introspection_c__InterfaceOutput_message_member_array[4].members_ =
    ROSIDL_TYPESUPPORT_INTERFACE__MESSAGE_SYMBOL_NAME(rosidl_typesupport_introspection_c, g1_interfaces, msg, GraspTarget)();
  g1_interfaces__msg__InterfaceOutput__rosidl_typesupport_introspection_c__InterfaceOutput_message_member_array[5].members_ =
    ROSIDL_TYPESUPPORT_INTERFACE__MESSAGE_SYMBOL_NAME(rosidl_typesupport_introspection_c, g1_interfaces, msg, PlaceTarget)();
  if (!g1_interfaces__msg__InterfaceOutput__rosidl_typesupport_introspection_c__InterfaceOutput_message_type_support_handle.typesupport_identifier) {
    g1_interfaces__msg__InterfaceOutput__rosidl_typesupport_introspection_c__InterfaceOutput_message_type_support_handle.typesupport_identifier =
      rosidl_typesupport_introspection_c__identifier;
  }
  return &g1_interfaces__msg__InterfaceOutput__rosidl_typesupport_introspection_c__InterfaceOutput_message_type_support_handle;
}
#ifdef __cplusplus
}
#endif
