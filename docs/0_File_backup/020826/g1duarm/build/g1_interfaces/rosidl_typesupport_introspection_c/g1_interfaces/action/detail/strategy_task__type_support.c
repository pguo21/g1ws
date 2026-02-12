// generated from rosidl_typesupport_introspection_c/resource/idl__type_support.c.em
// with input from g1_interfaces:action/StrategyTask.idl
// generated code does not contain a copyright notice

#include <stddef.h>
#include "g1_interfaces/action/detail/strategy_task__rosidl_typesupport_introspection_c.h"
#include "g1_interfaces/msg/rosidl_typesupport_introspection_c__visibility_control.h"
#include "rosidl_typesupport_introspection_c/field_types.h"
#include "rosidl_typesupport_introspection_c/identifier.h"
#include "rosidl_typesupport_introspection_c/message_introspection.h"
#include "g1_interfaces/action/detail/strategy_task__functions.h"
#include "g1_interfaces/action/detail/strategy_task__struct.h"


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

void g1_interfaces__action__StrategyTask_Goal__rosidl_typesupport_introspection_c__StrategyTask_Goal_init_function(
  void * message_memory, enum rosidl_runtime_c__message_initialization _init)
{
  // TODO(karsten1987): initializers are not yet implemented for typesupport c
  // see https://github.com/ros2/ros2/issues/397
  (void) _init;
  g1_interfaces__action__StrategyTask_Goal__init(message_memory);
}

void g1_interfaces__action__StrategyTask_Goal__rosidl_typesupport_introspection_c__StrategyTask_Goal_fini_function(void * message_memory)
{
  g1_interfaces__action__StrategyTask_Goal__fini(message_memory);
}

size_t g1_interfaces__action__StrategyTask_Goal__rosidl_typesupport_introspection_c__size_function__StrategyTask_Goal__grasp_targets(
  const void * untyped_member)
{
  const g1_interfaces__msg__GraspTarget__Sequence * member =
    (const g1_interfaces__msg__GraspTarget__Sequence *)(untyped_member);
  return member->size;
}

const void * g1_interfaces__action__StrategyTask_Goal__rosidl_typesupport_introspection_c__get_const_function__StrategyTask_Goal__grasp_targets(
  const void * untyped_member, size_t index)
{
  const g1_interfaces__msg__GraspTarget__Sequence * member =
    (const g1_interfaces__msg__GraspTarget__Sequence *)(untyped_member);
  return &member->data[index];
}

void * g1_interfaces__action__StrategyTask_Goal__rosidl_typesupport_introspection_c__get_function__StrategyTask_Goal__grasp_targets(
  void * untyped_member, size_t index)
{
  g1_interfaces__msg__GraspTarget__Sequence * member =
    (g1_interfaces__msg__GraspTarget__Sequence *)(untyped_member);
  return &member->data[index];
}

void g1_interfaces__action__StrategyTask_Goal__rosidl_typesupport_introspection_c__fetch_function__StrategyTask_Goal__grasp_targets(
  const void * untyped_member, size_t index, void * untyped_value)
{
  const g1_interfaces__msg__GraspTarget * item =
    ((const g1_interfaces__msg__GraspTarget *)
    g1_interfaces__action__StrategyTask_Goal__rosidl_typesupport_introspection_c__get_const_function__StrategyTask_Goal__grasp_targets(untyped_member, index));
  g1_interfaces__msg__GraspTarget * value =
    (g1_interfaces__msg__GraspTarget *)(untyped_value);
  *value = *item;
}

void g1_interfaces__action__StrategyTask_Goal__rosidl_typesupport_introspection_c__assign_function__StrategyTask_Goal__grasp_targets(
  void * untyped_member, size_t index, const void * untyped_value)
{
  g1_interfaces__msg__GraspTarget * item =
    ((g1_interfaces__msg__GraspTarget *)
    g1_interfaces__action__StrategyTask_Goal__rosidl_typesupport_introspection_c__get_function__StrategyTask_Goal__grasp_targets(untyped_member, index));
  const g1_interfaces__msg__GraspTarget * value =
    (const g1_interfaces__msg__GraspTarget *)(untyped_value);
  *item = *value;
}

bool g1_interfaces__action__StrategyTask_Goal__rosidl_typesupport_introspection_c__resize_function__StrategyTask_Goal__grasp_targets(
  void * untyped_member, size_t size)
{
  g1_interfaces__msg__GraspTarget__Sequence * member =
    (g1_interfaces__msg__GraspTarget__Sequence *)(untyped_member);
  g1_interfaces__msg__GraspTarget__Sequence__fini(member);
  return g1_interfaces__msg__GraspTarget__Sequence__init(member, size);
}

size_t g1_interfaces__action__StrategyTask_Goal__rosidl_typesupport_introspection_c__size_function__StrategyTask_Goal__place_targets(
  const void * untyped_member)
{
  const g1_interfaces__msg__PlaceTarget__Sequence * member =
    (const g1_interfaces__msg__PlaceTarget__Sequence *)(untyped_member);
  return member->size;
}

const void * g1_interfaces__action__StrategyTask_Goal__rosidl_typesupport_introspection_c__get_const_function__StrategyTask_Goal__place_targets(
  const void * untyped_member, size_t index)
{
  const g1_interfaces__msg__PlaceTarget__Sequence * member =
    (const g1_interfaces__msg__PlaceTarget__Sequence *)(untyped_member);
  return &member->data[index];
}

void * g1_interfaces__action__StrategyTask_Goal__rosidl_typesupport_introspection_c__get_function__StrategyTask_Goal__place_targets(
  void * untyped_member, size_t index)
{
  g1_interfaces__msg__PlaceTarget__Sequence * member =
    (g1_interfaces__msg__PlaceTarget__Sequence *)(untyped_member);
  return &member->data[index];
}

void g1_interfaces__action__StrategyTask_Goal__rosidl_typesupport_introspection_c__fetch_function__StrategyTask_Goal__place_targets(
  const void * untyped_member, size_t index, void * untyped_value)
{
  const g1_interfaces__msg__PlaceTarget * item =
    ((const g1_interfaces__msg__PlaceTarget *)
    g1_interfaces__action__StrategyTask_Goal__rosidl_typesupport_introspection_c__get_const_function__StrategyTask_Goal__place_targets(untyped_member, index));
  g1_interfaces__msg__PlaceTarget * value =
    (g1_interfaces__msg__PlaceTarget *)(untyped_value);
  *value = *item;
}

void g1_interfaces__action__StrategyTask_Goal__rosidl_typesupport_introspection_c__assign_function__StrategyTask_Goal__place_targets(
  void * untyped_member, size_t index, const void * untyped_value)
{
  g1_interfaces__msg__PlaceTarget * item =
    ((g1_interfaces__msg__PlaceTarget *)
    g1_interfaces__action__StrategyTask_Goal__rosidl_typesupport_introspection_c__get_function__StrategyTask_Goal__place_targets(untyped_member, index));
  const g1_interfaces__msg__PlaceTarget * value =
    (const g1_interfaces__msg__PlaceTarget *)(untyped_value);
  *item = *value;
}

bool g1_interfaces__action__StrategyTask_Goal__rosidl_typesupport_introspection_c__resize_function__StrategyTask_Goal__place_targets(
  void * untyped_member, size_t size)
{
  g1_interfaces__msg__PlaceTarget__Sequence * member =
    (g1_interfaces__msg__PlaceTarget__Sequence *)(untyped_member);
  g1_interfaces__msg__PlaceTarget__Sequence__fini(member);
  return g1_interfaces__msg__PlaceTarget__Sequence__init(member, size);
}

static rosidl_typesupport_introspection_c__MessageMember g1_interfaces__action__StrategyTask_Goal__rosidl_typesupport_introspection_c__StrategyTask_Goal_message_member_array[6] = {
  {
    "header",  // name
    rosidl_typesupport_introspection_c__ROS_TYPE_MESSAGE,  // type
    0,  // upper bound of string
    NULL,  // members of sub message (initialized later)
    false,  // is array
    0,  // array size
    false,  // is upper bound
    offsetof(g1_interfaces__action__StrategyTask_Goal, header),  // bytes offset in struct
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
    offsetof(g1_interfaces__action__StrategyTask_Goal, scene_id),  // bytes offset in struct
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
    offsetof(g1_interfaces__action__StrategyTask_Goal, task_type),  // bytes offset in struct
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
    offsetof(g1_interfaces__action__StrategyTask_Goal, arm_num),  // bytes offset in struct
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
    offsetof(g1_interfaces__action__StrategyTask_Goal, grasp_targets),  // bytes offset in struct
    NULL,  // default value
    g1_interfaces__action__StrategyTask_Goal__rosidl_typesupport_introspection_c__size_function__StrategyTask_Goal__grasp_targets,  // size() function pointer
    g1_interfaces__action__StrategyTask_Goal__rosidl_typesupport_introspection_c__get_const_function__StrategyTask_Goal__grasp_targets,  // get_const(index) function pointer
    g1_interfaces__action__StrategyTask_Goal__rosidl_typesupport_introspection_c__get_function__StrategyTask_Goal__grasp_targets,  // get(index) function pointer
    g1_interfaces__action__StrategyTask_Goal__rosidl_typesupport_introspection_c__fetch_function__StrategyTask_Goal__grasp_targets,  // fetch(index, &value) function pointer
    g1_interfaces__action__StrategyTask_Goal__rosidl_typesupport_introspection_c__assign_function__StrategyTask_Goal__grasp_targets,  // assign(index, value) function pointer
    g1_interfaces__action__StrategyTask_Goal__rosidl_typesupport_introspection_c__resize_function__StrategyTask_Goal__grasp_targets  // resize(index) function pointer
  },
  {
    "place_targets",  // name
    rosidl_typesupport_introspection_c__ROS_TYPE_MESSAGE,  // type
    0,  // upper bound of string
    NULL,  // members of sub message (initialized later)
    true,  // is array
    0,  // array size
    false,  // is upper bound
    offsetof(g1_interfaces__action__StrategyTask_Goal, place_targets),  // bytes offset in struct
    NULL,  // default value
    g1_interfaces__action__StrategyTask_Goal__rosidl_typesupport_introspection_c__size_function__StrategyTask_Goal__place_targets,  // size() function pointer
    g1_interfaces__action__StrategyTask_Goal__rosidl_typesupport_introspection_c__get_const_function__StrategyTask_Goal__place_targets,  // get_const(index) function pointer
    g1_interfaces__action__StrategyTask_Goal__rosidl_typesupport_introspection_c__get_function__StrategyTask_Goal__place_targets,  // get(index) function pointer
    g1_interfaces__action__StrategyTask_Goal__rosidl_typesupport_introspection_c__fetch_function__StrategyTask_Goal__place_targets,  // fetch(index, &value) function pointer
    g1_interfaces__action__StrategyTask_Goal__rosidl_typesupport_introspection_c__assign_function__StrategyTask_Goal__place_targets,  // assign(index, value) function pointer
    g1_interfaces__action__StrategyTask_Goal__rosidl_typesupport_introspection_c__resize_function__StrategyTask_Goal__place_targets  // resize(index) function pointer
  }
};

static const rosidl_typesupport_introspection_c__MessageMembers g1_interfaces__action__StrategyTask_Goal__rosidl_typesupport_introspection_c__StrategyTask_Goal_message_members = {
  "g1_interfaces__action",  // message namespace
  "StrategyTask_Goal",  // message name
  6,  // number of fields
  sizeof(g1_interfaces__action__StrategyTask_Goal),
  g1_interfaces__action__StrategyTask_Goal__rosidl_typesupport_introspection_c__StrategyTask_Goal_message_member_array,  // message members
  g1_interfaces__action__StrategyTask_Goal__rosidl_typesupport_introspection_c__StrategyTask_Goal_init_function,  // function to initialize message memory (memory has to be allocated)
  g1_interfaces__action__StrategyTask_Goal__rosidl_typesupport_introspection_c__StrategyTask_Goal_fini_function  // function to terminate message instance (will not free memory)
};

// this is not const since it must be initialized on first access
// since C does not allow non-integral compile-time constants
static rosidl_message_type_support_t g1_interfaces__action__StrategyTask_Goal__rosidl_typesupport_introspection_c__StrategyTask_Goal_message_type_support_handle = {
  0,
  &g1_interfaces__action__StrategyTask_Goal__rosidl_typesupport_introspection_c__StrategyTask_Goal_message_members,
  get_message_typesupport_handle_function,
};

ROSIDL_TYPESUPPORT_INTROSPECTION_C_EXPORT_g1_interfaces
const rosidl_message_type_support_t *
ROSIDL_TYPESUPPORT_INTERFACE__MESSAGE_SYMBOL_NAME(rosidl_typesupport_introspection_c, g1_interfaces, action, StrategyTask_Goal)() {
  g1_interfaces__action__StrategyTask_Goal__rosidl_typesupport_introspection_c__StrategyTask_Goal_message_member_array[0].members_ =
    ROSIDL_TYPESUPPORT_INTERFACE__MESSAGE_SYMBOL_NAME(rosidl_typesupport_introspection_c, std_msgs, msg, Header)();
  g1_interfaces__action__StrategyTask_Goal__rosidl_typesupport_introspection_c__StrategyTask_Goal_message_member_array[4].members_ =
    ROSIDL_TYPESUPPORT_INTERFACE__MESSAGE_SYMBOL_NAME(rosidl_typesupport_introspection_c, g1_interfaces, msg, GraspTarget)();
  g1_interfaces__action__StrategyTask_Goal__rosidl_typesupport_introspection_c__StrategyTask_Goal_message_member_array[5].members_ =
    ROSIDL_TYPESUPPORT_INTERFACE__MESSAGE_SYMBOL_NAME(rosidl_typesupport_introspection_c, g1_interfaces, msg, PlaceTarget)();
  if (!g1_interfaces__action__StrategyTask_Goal__rosidl_typesupport_introspection_c__StrategyTask_Goal_message_type_support_handle.typesupport_identifier) {
    g1_interfaces__action__StrategyTask_Goal__rosidl_typesupport_introspection_c__StrategyTask_Goal_message_type_support_handle.typesupport_identifier =
      rosidl_typesupport_introspection_c__identifier;
  }
  return &g1_interfaces__action__StrategyTask_Goal__rosidl_typesupport_introspection_c__StrategyTask_Goal_message_type_support_handle;
}
#ifdef __cplusplus
}
#endif

// already included above
// #include <stddef.h>
// already included above
// #include "g1_interfaces/action/detail/strategy_task__rosidl_typesupport_introspection_c.h"
// already included above
// #include "g1_interfaces/msg/rosidl_typesupport_introspection_c__visibility_control.h"
// already included above
// #include "rosidl_typesupport_introspection_c/field_types.h"
// already included above
// #include "rosidl_typesupport_introspection_c/identifier.h"
// already included above
// #include "rosidl_typesupport_introspection_c/message_introspection.h"
// already included above
// #include "g1_interfaces/action/detail/strategy_task__functions.h"
// already included above
// #include "g1_interfaces/action/detail/strategy_task__struct.h"


// Include directives for member types
// Member `header`
// already included above
// #include "std_msgs/msg/header.h"
// Member `header`
// already included above
// #include "std_msgs/msg/detail/header__rosidl_typesupport_introspection_c.h"
// Member `action_info`
#include "g1_interfaces/msg/action_info.h"
// Member `action_info`
#include "g1_interfaces/msg/detail/action_info__rosidl_typesupport_introspection_c.h"
// Member `action_comp`
#include "g1_interfaces/msg/action_comp.h"
// Member `action_comp`
#include "g1_interfaces/msg/detail/action_comp__rosidl_typesupport_introspection_c.h"
// Member `task_module`
// already included above
// #include "rosidl_runtime_c/string_functions.h"
// Member `task_status`
#include "g1_interfaces/msg/task_status.h"
// Member `task_status`
#include "g1_interfaces/msg/detail/task_status__rosidl_typesupport_introspection_c.h"

#ifdef __cplusplus
extern "C"
{
#endif

void g1_interfaces__action__StrategyTask_Result__rosidl_typesupport_introspection_c__StrategyTask_Result_init_function(
  void * message_memory, enum rosidl_runtime_c__message_initialization _init)
{
  // TODO(karsten1987): initializers are not yet implemented for typesupport c
  // see https://github.com/ros2/ros2/issues/397
  (void) _init;
  g1_interfaces__action__StrategyTask_Result__init(message_memory);
}

void g1_interfaces__action__StrategyTask_Result__rosidl_typesupport_introspection_c__StrategyTask_Result_fini_function(void * message_memory)
{
  g1_interfaces__action__StrategyTask_Result__fini(message_memory);
}

static rosidl_typesupport_introspection_c__MessageMember g1_interfaces__action__StrategyTask_Result__rosidl_typesupport_introspection_c__StrategyTask_Result_message_member_array[5] = {
  {
    "header",  // name
    rosidl_typesupport_introspection_c__ROS_TYPE_MESSAGE,  // type
    0,  // upper bound of string
    NULL,  // members of sub message (initialized later)
    false,  // is array
    0,  // array size
    false,  // is upper bound
    offsetof(g1_interfaces__action__StrategyTask_Result, header),  // bytes offset in struct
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
    offsetof(g1_interfaces__action__StrategyTask_Result, action_info),  // bytes offset in struct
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
    offsetof(g1_interfaces__action__StrategyTask_Result, action_comp),  // bytes offset in struct
    NULL,  // default value
    NULL,  // size() function pointer
    NULL,  // get_const(index) function pointer
    NULL,  // get(index) function pointer
    NULL,  // fetch(index, &value) function pointer
    NULL,  // assign(index, value) function pointer
    NULL  // resize(index) function pointer
  },
  {
    "task_module",  // name
    rosidl_typesupport_introspection_c__ROS_TYPE_STRING,  // type
    0,  // upper bound of string
    NULL,  // members of sub message
    false,  // is array
    0,  // array size
    false,  // is upper bound
    offsetof(g1_interfaces__action__StrategyTask_Result, task_module),  // bytes offset in struct
    NULL,  // default value
    NULL,  // size() function pointer
    NULL,  // get_const(index) function pointer
    NULL,  // get(index) function pointer
    NULL,  // fetch(index, &value) function pointer
    NULL,  // assign(index, value) function pointer
    NULL  // resize(index) function pointer
  },
  {
    "task_status",  // name
    rosidl_typesupport_introspection_c__ROS_TYPE_MESSAGE,  // type
    0,  // upper bound of string
    NULL,  // members of sub message (initialized later)
    false,  // is array
    0,  // array size
    false,  // is upper bound
    offsetof(g1_interfaces__action__StrategyTask_Result, task_status),  // bytes offset in struct
    NULL,  // default value
    NULL,  // size() function pointer
    NULL,  // get_const(index) function pointer
    NULL,  // get(index) function pointer
    NULL,  // fetch(index, &value) function pointer
    NULL,  // assign(index, value) function pointer
    NULL  // resize(index) function pointer
  }
};

static const rosidl_typesupport_introspection_c__MessageMembers g1_interfaces__action__StrategyTask_Result__rosidl_typesupport_introspection_c__StrategyTask_Result_message_members = {
  "g1_interfaces__action",  // message namespace
  "StrategyTask_Result",  // message name
  5,  // number of fields
  sizeof(g1_interfaces__action__StrategyTask_Result),
  g1_interfaces__action__StrategyTask_Result__rosidl_typesupport_introspection_c__StrategyTask_Result_message_member_array,  // message members
  g1_interfaces__action__StrategyTask_Result__rosidl_typesupport_introspection_c__StrategyTask_Result_init_function,  // function to initialize message memory (memory has to be allocated)
  g1_interfaces__action__StrategyTask_Result__rosidl_typesupport_introspection_c__StrategyTask_Result_fini_function  // function to terminate message instance (will not free memory)
};

// this is not const since it must be initialized on first access
// since C does not allow non-integral compile-time constants
static rosidl_message_type_support_t g1_interfaces__action__StrategyTask_Result__rosidl_typesupport_introspection_c__StrategyTask_Result_message_type_support_handle = {
  0,
  &g1_interfaces__action__StrategyTask_Result__rosidl_typesupport_introspection_c__StrategyTask_Result_message_members,
  get_message_typesupport_handle_function,
};

ROSIDL_TYPESUPPORT_INTROSPECTION_C_EXPORT_g1_interfaces
const rosidl_message_type_support_t *
ROSIDL_TYPESUPPORT_INTERFACE__MESSAGE_SYMBOL_NAME(rosidl_typesupport_introspection_c, g1_interfaces, action, StrategyTask_Result)() {
  g1_interfaces__action__StrategyTask_Result__rosidl_typesupport_introspection_c__StrategyTask_Result_message_member_array[0].members_ =
    ROSIDL_TYPESUPPORT_INTERFACE__MESSAGE_SYMBOL_NAME(rosidl_typesupport_introspection_c, std_msgs, msg, Header)();
  g1_interfaces__action__StrategyTask_Result__rosidl_typesupport_introspection_c__StrategyTask_Result_message_member_array[1].members_ =
    ROSIDL_TYPESUPPORT_INTERFACE__MESSAGE_SYMBOL_NAME(rosidl_typesupport_introspection_c, g1_interfaces, msg, ActionInfo)();
  g1_interfaces__action__StrategyTask_Result__rosidl_typesupport_introspection_c__StrategyTask_Result_message_member_array[2].members_ =
    ROSIDL_TYPESUPPORT_INTERFACE__MESSAGE_SYMBOL_NAME(rosidl_typesupport_introspection_c, g1_interfaces, msg, ActionComp)();
  g1_interfaces__action__StrategyTask_Result__rosidl_typesupport_introspection_c__StrategyTask_Result_message_member_array[4].members_ =
    ROSIDL_TYPESUPPORT_INTERFACE__MESSAGE_SYMBOL_NAME(rosidl_typesupport_introspection_c, g1_interfaces, msg, TaskStatus)();
  if (!g1_interfaces__action__StrategyTask_Result__rosidl_typesupport_introspection_c__StrategyTask_Result_message_type_support_handle.typesupport_identifier) {
    g1_interfaces__action__StrategyTask_Result__rosidl_typesupport_introspection_c__StrategyTask_Result_message_type_support_handle.typesupport_identifier =
      rosidl_typesupport_introspection_c__identifier;
  }
  return &g1_interfaces__action__StrategyTask_Result__rosidl_typesupport_introspection_c__StrategyTask_Result_message_type_support_handle;
}
#ifdef __cplusplus
}
#endif

// already included above
// #include <stddef.h>
// already included above
// #include "g1_interfaces/action/detail/strategy_task__rosidl_typesupport_introspection_c.h"
// already included above
// #include "g1_interfaces/msg/rosidl_typesupport_introspection_c__visibility_control.h"
// already included above
// #include "rosidl_typesupport_introspection_c/field_types.h"
// already included above
// #include "rosidl_typesupport_introspection_c/identifier.h"
// already included above
// #include "rosidl_typesupport_introspection_c/message_introspection.h"
// already included above
// #include "g1_interfaces/action/detail/strategy_task__functions.h"
// already included above
// #include "g1_interfaces/action/detail/strategy_task__struct.h"


// Include directives for member types
// Member `header`
// already included above
// #include "std_msgs/msg/header.h"
// Member `header`
// already included above
// #include "std_msgs/msg/detail/header__rosidl_typesupport_introspection_c.h"
// Member `action_info`
// already included above
// #include "g1_interfaces/msg/action_info.h"
// Member `action_info`
// already included above
// #include "g1_interfaces/msg/detail/action_info__rosidl_typesupport_introspection_c.h"
// Member `action_comp`
// already included above
// #include "g1_interfaces/msg/action_comp.h"
// Member `action_comp`
// already included above
// #include "g1_interfaces/msg/detail/action_comp__rosidl_typesupport_introspection_c.h"
// Member `task_module`
// already included above
// #include "rosidl_runtime_c/string_functions.h"
// Member `task_status`
// already included above
// #include "g1_interfaces/msg/task_status.h"
// Member `task_status`
// already included above
// #include "g1_interfaces/msg/detail/task_status__rosidl_typesupport_introspection_c.h"

#ifdef __cplusplus
extern "C"
{
#endif

void g1_interfaces__action__StrategyTask_Feedback__rosidl_typesupport_introspection_c__StrategyTask_Feedback_init_function(
  void * message_memory, enum rosidl_runtime_c__message_initialization _init)
{
  // TODO(karsten1987): initializers are not yet implemented for typesupport c
  // see https://github.com/ros2/ros2/issues/397
  (void) _init;
  g1_interfaces__action__StrategyTask_Feedback__init(message_memory);
}

void g1_interfaces__action__StrategyTask_Feedback__rosidl_typesupport_introspection_c__StrategyTask_Feedback_fini_function(void * message_memory)
{
  g1_interfaces__action__StrategyTask_Feedback__fini(message_memory);
}

static rosidl_typesupport_introspection_c__MessageMember g1_interfaces__action__StrategyTask_Feedback__rosidl_typesupport_introspection_c__StrategyTask_Feedback_message_member_array[5] = {
  {
    "header",  // name
    rosidl_typesupport_introspection_c__ROS_TYPE_MESSAGE,  // type
    0,  // upper bound of string
    NULL,  // members of sub message (initialized later)
    false,  // is array
    0,  // array size
    false,  // is upper bound
    offsetof(g1_interfaces__action__StrategyTask_Feedback, header),  // bytes offset in struct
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
    offsetof(g1_interfaces__action__StrategyTask_Feedback, action_info),  // bytes offset in struct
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
    offsetof(g1_interfaces__action__StrategyTask_Feedback, action_comp),  // bytes offset in struct
    NULL,  // default value
    NULL,  // size() function pointer
    NULL,  // get_const(index) function pointer
    NULL,  // get(index) function pointer
    NULL,  // fetch(index, &value) function pointer
    NULL,  // assign(index, value) function pointer
    NULL  // resize(index) function pointer
  },
  {
    "task_module",  // name
    rosidl_typesupport_introspection_c__ROS_TYPE_STRING,  // type
    0,  // upper bound of string
    NULL,  // members of sub message
    false,  // is array
    0,  // array size
    false,  // is upper bound
    offsetof(g1_interfaces__action__StrategyTask_Feedback, task_module),  // bytes offset in struct
    NULL,  // default value
    NULL,  // size() function pointer
    NULL,  // get_const(index) function pointer
    NULL,  // get(index) function pointer
    NULL,  // fetch(index, &value) function pointer
    NULL,  // assign(index, value) function pointer
    NULL  // resize(index) function pointer
  },
  {
    "task_status",  // name
    rosidl_typesupport_introspection_c__ROS_TYPE_MESSAGE,  // type
    0,  // upper bound of string
    NULL,  // members of sub message (initialized later)
    false,  // is array
    0,  // array size
    false,  // is upper bound
    offsetof(g1_interfaces__action__StrategyTask_Feedback, task_status),  // bytes offset in struct
    NULL,  // default value
    NULL,  // size() function pointer
    NULL,  // get_const(index) function pointer
    NULL,  // get(index) function pointer
    NULL,  // fetch(index, &value) function pointer
    NULL,  // assign(index, value) function pointer
    NULL  // resize(index) function pointer
  }
};

static const rosidl_typesupport_introspection_c__MessageMembers g1_interfaces__action__StrategyTask_Feedback__rosidl_typesupport_introspection_c__StrategyTask_Feedback_message_members = {
  "g1_interfaces__action",  // message namespace
  "StrategyTask_Feedback",  // message name
  5,  // number of fields
  sizeof(g1_interfaces__action__StrategyTask_Feedback),
  g1_interfaces__action__StrategyTask_Feedback__rosidl_typesupport_introspection_c__StrategyTask_Feedback_message_member_array,  // message members
  g1_interfaces__action__StrategyTask_Feedback__rosidl_typesupport_introspection_c__StrategyTask_Feedback_init_function,  // function to initialize message memory (memory has to be allocated)
  g1_interfaces__action__StrategyTask_Feedback__rosidl_typesupport_introspection_c__StrategyTask_Feedback_fini_function  // function to terminate message instance (will not free memory)
};

// this is not const since it must be initialized on first access
// since C does not allow non-integral compile-time constants
static rosidl_message_type_support_t g1_interfaces__action__StrategyTask_Feedback__rosidl_typesupport_introspection_c__StrategyTask_Feedback_message_type_support_handle = {
  0,
  &g1_interfaces__action__StrategyTask_Feedback__rosidl_typesupport_introspection_c__StrategyTask_Feedback_message_members,
  get_message_typesupport_handle_function,
};

ROSIDL_TYPESUPPORT_INTROSPECTION_C_EXPORT_g1_interfaces
const rosidl_message_type_support_t *
ROSIDL_TYPESUPPORT_INTERFACE__MESSAGE_SYMBOL_NAME(rosidl_typesupport_introspection_c, g1_interfaces, action, StrategyTask_Feedback)() {
  g1_interfaces__action__StrategyTask_Feedback__rosidl_typesupport_introspection_c__StrategyTask_Feedback_message_member_array[0].members_ =
    ROSIDL_TYPESUPPORT_INTERFACE__MESSAGE_SYMBOL_NAME(rosidl_typesupport_introspection_c, std_msgs, msg, Header)();
  g1_interfaces__action__StrategyTask_Feedback__rosidl_typesupport_introspection_c__StrategyTask_Feedback_message_member_array[1].members_ =
    ROSIDL_TYPESUPPORT_INTERFACE__MESSAGE_SYMBOL_NAME(rosidl_typesupport_introspection_c, g1_interfaces, msg, ActionInfo)();
  g1_interfaces__action__StrategyTask_Feedback__rosidl_typesupport_introspection_c__StrategyTask_Feedback_message_member_array[2].members_ =
    ROSIDL_TYPESUPPORT_INTERFACE__MESSAGE_SYMBOL_NAME(rosidl_typesupport_introspection_c, g1_interfaces, msg, ActionComp)();
  g1_interfaces__action__StrategyTask_Feedback__rosidl_typesupport_introspection_c__StrategyTask_Feedback_message_member_array[4].members_ =
    ROSIDL_TYPESUPPORT_INTERFACE__MESSAGE_SYMBOL_NAME(rosidl_typesupport_introspection_c, g1_interfaces, msg, TaskStatus)();
  if (!g1_interfaces__action__StrategyTask_Feedback__rosidl_typesupport_introspection_c__StrategyTask_Feedback_message_type_support_handle.typesupport_identifier) {
    g1_interfaces__action__StrategyTask_Feedback__rosidl_typesupport_introspection_c__StrategyTask_Feedback_message_type_support_handle.typesupport_identifier =
      rosidl_typesupport_introspection_c__identifier;
  }
  return &g1_interfaces__action__StrategyTask_Feedback__rosidl_typesupport_introspection_c__StrategyTask_Feedback_message_type_support_handle;
}
#ifdef __cplusplus
}
#endif

// already included above
// #include <stddef.h>
// already included above
// #include "g1_interfaces/action/detail/strategy_task__rosidl_typesupport_introspection_c.h"
// already included above
// #include "g1_interfaces/msg/rosidl_typesupport_introspection_c__visibility_control.h"
// already included above
// #include "rosidl_typesupport_introspection_c/field_types.h"
// already included above
// #include "rosidl_typesupport_introspection_c/identifier.h"
// already included above
// #include "rosidl_typesupport_introspection_c/message_introspection.h"
// already included above
// #include "g1_interfaces/action/detail/strategy_task__functions.h"
// already included above
// #include "g1_interfaces/action/detail/strategy_task__struct.h"


// Include directives for member types
// Member `goal_id`
#include "unique_identifier_msgs/msg/uuid.h"
// Member `goal_id`
#include "unique_identifier_msgs/msg/detail/uuid__rosidl_typesupport_introspection_c.h"
// Member `goal`
#include "g1_interfaces/action/strategy_task.h"
// Member `goal`
// already included above
// #include "g1_interfaces/action/detail/strategy_task__rosidl_typesupport_introspection_c.h"

#ifdef __cplusplus
extern "C"
{
#endif

void g1_interfaces__action__StrategyTask_SendGoal_Request__rosidl_typesupport_introspection_c__StrategyTask_SendGoal_Request_init_function(
  void * message_memory, enum rosidl_runtime_c__message_initialization _init)
{
  // TODO(karsten1987): initializers are not yet implemented for typesupport c
  // see https://github.com/ros2/ros2/issues/397
  (void) _init;
  g1_interfaces__action__StrategyTask_SendGoal_Request__init(message_memory);
}

void g1_interfaces__action__StrategyTask_SendGoal_Request__rosidl_typesupport_introspection_c__StrategyTask_SendGoal_Request_fini_function(void * message_memory)
{
  g1_interfaces__action__StrategyTask_SendGoal_Request__fini(message_memory);
}

static rosidl_typesupport_introspection_c__MessageMember g1_interfaces__action__StrategyTask_SendGoal_Request__rosidl_typesupport_introspection_c__StrategyTask_SendGoal_Request_message_member_array[2] = {
  {
    "goal_id",  // name
    rosidl_typesupport_introspection_c__ROS_TYPE_MESSAGE,  // type
    0,  // upper bound of string
    NULL,  // members of sub message (initialized later)
    false,  // is array
    0,  // array size
    false,  // is upper bound
    offsetof(g1_interfaces__action__StrategyTask_SendGoal_Request, goal_id),  // bytes offset in struct
    NULL,  // default value
    NULL,  // size() function pointer
    NULL,  // get_const(index) function pointer
    NULL,  // get(index) function pointer
    NULL,  // fetch(index, &value) function pointer
    NULL,  // assign(index, value) function pointer
    NULL  // resize(index) function pointer
  },
  {
    "goal",  // name
    rosidl_typesupport_introspection_c__ROS_TYPE_MESSAGE,  // type
    0,  // upper bound of string
    NULL,  // members of sub message (initialized later)
    false,  // is array
    0,  // array size
    false,  // is upper bound
    offsetof(g1_interfaces__action__StrategyTask_SendGoal_Request, goal),  // bytes offset in struct
    NULL,  // default value
    NULL,  // size() function pointer
    NULL,  // get_const(index) function pointer
    NULL,  // get(index) function pointer
    NULL,  // fetch(index, &value) function pointer
    NULL,  // assign(index, value) function pointer
    NULL  // resize(index) function pointer
  }
};

static const rosidl_typesupport_introspection_c__MessageMembers g1_interfaces__action__StrategyTask_SendGoal_Request__rosidl_typesupport_introspection_c__StrategyTask_SendGoal_Request_message_members = {
  "g1_interfaces__action",  // message namespace
  "StrategyTask_SendGoal_Request",  // message name
  2,  // number of fields
  sizeof(g1_interfaces__action__StrategyTask_SendGoal_Request),
  g1_interfaces__action__StrategyTask_SendGoal_Request__rosidl_typesupport_introspection_c__StrategyTask_SendGoal_Request_message_member_array,  // message members
  g1_interfaces__action__StrategyTask_SendGoal_Request__rosidl_typesupport_introspection_c__StrategyTask_SendGoal_Request_init_function,  // function to initialize message memory (memory has to be allocated)
  g1_interfaces__action__StrategyTask_SendGoal_Request__rosidl_typesupport_introspection_c__StrategyTask_SendGoal_Request_fini_function  // function to terminate message instance (will not free memory)
};

// this is not const since it must be initialized on first access
// since C does not allow non-integral compile-time constants
static rosidl_message_type_support_t g1_interfaces__action__StrategyTask_SendGoal_Request__rosidl_typesupport_introspection_c__StrategyTask_SendGoal_Request_message_type_support_handle = {
  0,
  &g1_interfaces__action__StrategyTask_SendGoal_Request__rosidl_typesupport_introspection_c__StrategyTask_SendGoal_Request_message_members,
  get_message_typesupport_handle_function,
};

ROSIDL_TYPESUPPORT_INTROSPECTION_C_EXPORT_g1_interfaces
const rosidl_message_type_support_t *
ROSIDL_TYPESUPPORT_INTERFACE__MESSAGE_SYMBOL_NAME(rosidl_typesupport_introspection_c, g1_interfaces, action, StrategyTask_SendGoal_Request)() {
  g1_interfaces__action__StrategyTask_SendGoal_Request__rosidl_typesupport_introspection_c__StrategyTask_SendGoal_Request_message_member_array[0].members_ =
    ROSIDL_TYPESUPPORT_INTERFACE__MESSAGE_SYMBOL_NAME(rosidl_typesupport_introspection_c, unique_identifier_msgs, msg, UUID)();
  g1_interfaces__action__StrategyTask_SendGoal_Request__rosidl_typesupport_introspection_c__StrategyTask_SendGoal_Request_message_member_array[1].members_ =
    ROSIDL_TYPESUPPORT_INTERFACE__MESSAGE_SYMBOL_NAME(rosidl_typesupport_introspection_c, g1_interfaces, action, StrategyTask_Goal)();
  if (!g1_interfaces__action__StrategyTask_SendGoal_Request__rosidl_typesupport_introspection_c__StrategyTask_SendGoal_Request_message_type_support_handle.typesupport_identifier) {
    g1_interfaces__action__StrategyTask_SendGoal_Request__rosidl_typesupport_introspection_c__StrategyTask_SendGoal_Request_message_type_support_handle.typesupport_identifier =
      rosidl_typesupport_introspection_c__identifier;
  }
  return &g1_interfaces__action__StrategyTask_SendGoal_Request__rosidl_typesupport_introspection_c__StrategyTask_SendGoal_Request_message_type_support_handle;
}
#ifdef __cplusplus
}
#endif

// already included above
// #include <stddef.h>
// already included above
// #include "g1_interfaces/action/detail/strategy_task__rosidl_typesupport_introspection_c.h"
// already included above
// #include "g1_interfaces/msg/rosidl_typesupport_introspection_c__visibility_control.h"
// already included above
// #include "rosidl_typesupport_introspection_c/field_types.h"
// already included above
// #include "rosidl_typesupport_introspection_c/identifier.h"
// already included above
// #include "rosidl_typesupport_introspection_c/message_introspection.h"
// already included above
// #include "g1_interfaces/action/detail/strategy_task__functions.h"
// already included above
// #include "g1_interfaces/action/detail/strategy_task__struct.h"


// Include directives for member types
// Member `stamp`
#include "builtin_interfaces/msg/time.h"
// Member `stamp`
#include "builtin_interfaces/msg/detail/time__rosidl_typesupport_introspection_c.h"

#ifdef __cplusplus
extern "C"
{
#endif

void g1_interfaces__action__StrategyTask_SendGoal_Response__rosidl_typesupport_introspection_c__StrategyTask_SendGoal_Response_init_function(
  void * message_memory, enum rosidl_runtime_c__message_initialization _init)
{
  // TODO(karsten1987): initializers are not yet implemented for typesupport c
  // see https://github.com/ros2/ros2/issues/397
  (void) _init;
  g1_interfaces__action__StrategyTask_SendGoal_Response__init(message_memory);
}

void g1_interfaces__action__StrategyTask_SendGoal_Response__rosidl_typesupport_introspection_c__StrategyTask_SendGoal_Response_fini_function(void * message_memory)
{
  g1_interfaces__action__StrategyTask_SendGoal_Response__fini(message_memory);
}

static rosidl_typesupport_introspection_c__MessageMember g1_interfaces__action__StrategyTask_SendGoal_Response__rosidl_typesupport_introspection_c__StrategyTask_SendGoal_Response_message_member_array[2] = {
  {
    "accepted",  // name
    rosidl_typesupport_introspection_c__ROS_TYPE_BOOLEAN,  // type
    0,  // upper bound of string
    NULL,  // members of sub message
    false,  // is array
    0,  // array size
    false,  // is upper bound
    offsetof(g1_interfaces__action__StrategyTask_SendGoal_Response, accepted),  // bytes offset in struct
    NULL,  // default value
    NULL,  // size() function pointer
    NULL,  // get_const(index) function pointer
    NULL,  // get(index) function pointer
    NULL,  // fetch(index, &value) function pointer
    NULL,  // assign(index, value) function pointer
    NULL  // resize(index) function pointer
  },
  {
    "stamp",  // name
    rosidl_typesupport_introspection_c__ROS_TYPE_MESSAGE,  // type
    0,  // upper bound of string
    NULL,  // members of sub message (initialized later)
    false,  // is array
    0,  // array size
    false,  // is upper bound
    offsetof(g1_interfaces__action__StrategyTask_SendGoal_Response, stamp),  // bytes offset in struct
    NULL,  // default value
    NULL,  // size() function pointer
    NULL,  // get_const(index) function pointer
    NULL,  // get(index) function pointer
    NULL,  // fetch(index, &value) function pointer
    NULL,  // assign(index, value) function pointer
    NULL  // resize(index) function pointer
  }
};

static const rosidl_typesupport_introspection_c__MessageMembers g1_interfaces__action__StrategyTask_SendGoal_Response__rosidl_typesupport_introspection_c__StrategyTask_SendGoal_Response_message_members = {
  "g1_interfaces__action",  // message namespace
  "StrategyTask_SendGoal_Response",  // message name
  2,  // number of fields
  sizeof(g1_interfaces__action__StrategyTask_SendGoal_Response),
  g1_interfaces__action__StrategyTask_SendGoal_Response__rosidl_typesupport_introspection_c__StrategyTask_SendGoal_Response_message_member_array,  // message members
  g1_interfaces__action__StrategyTask_SendGoal_Response__rosidl_typesupport_introspection_c__StrategyTask_SendGoal_Response_init_function,  // function to initialize message memory (memory has to be allocated)
  g1_interfaces__action__StrategyTask_SendGoal_Response__rosidl_typesupport_introspection_c__StrategyTask_SendGoal_Response_fini_function  // function to terminate message instance (will not free memory)
};

// this is not const since it must be initialized on first access
// since C does not allow non-integral compile-time constants
static rosidl_message_type_support_t g1_interfaces__action__StrategyTask_SendGoal_Response__rosidl_typesupport_introspection_c__StrategyTask_SendGoal_Response_message_type_support_handle = {
  0,
  &g1_interfaces__action__StrategyTask_SendGoal_Response__rosidl_typesupport_introspection_c__StrategyTask_SendGoal_Response_message_members,
  get_message_typesupport_handle_function,
};

ROSIDL_TYPESUPPORT_INTROSPECTION_C_EXPORT_g1_interfaces
const rosidl_message_type_support_t *
ROSIDL_TYPESUPPORT_INTERFACE__MESSAGE_SYMBOL_NAME(rosidl_typesupport_introspection_c, g1_interfaces, action, StrategyTask_SendGoal_Response)() {
  g1_interfaces__action__StrategyTask_SendGoal_Response__rosidl_typesupport_introspection_c__StrategyTask_SendGoal_Response_message_member_array[1].members_ =
    ROSIDL_TYPESUPPORT_INTERFACE__MESSAGE_SYMBOL_NAME(rosidl_typesupport_introspection_c, builtin_interfaces, msg, Time)();
  if (!g1_interfaces__action__StrategyTask_SendGoal_Response__rosidl_typesupport_introspection_c__StrategyTask_SendGoal_Response_message_type_support_handle.typesupport_identifier) {
    g1_interfaces__action__StrategyTask_SendGoal_Response__rosidl_typesupport_introspection_c__StrategyTask_SendGoal_Response_message_type_support_handle.typesupport_identifier =
      rosidl_typesupport_introspection_c__identifier;
  }
  return &g1_interfaces__action__StrategyTask_SendGoal_Response__rosidl_typesupport_introspection_c__StrategyTask_SendGoal_Response_message_type_support_handle;
}
#ifdef __cplusplus
}
#endif

#include "rosidl_runtime_c/service_type_support_struct.h"
// already included above
// #include "g1_interfaces/msg/rosidl_typesupport_introspection_c__visibility_control.h"
// already included above
// #include "g1_interfaces/action/detail/strategy_task__rosidl_typesupport_introspection_c.h"
// already included above
// #include "rosidl_typesupport_introspection_c/identifier.h"
#include "rosidl_typesupport_introspection_c/service_introspection.h"

// this is intentionally not const to allow initialization later to prevent an initialization race
static rosidl_typesupport_introspection_c__ServiceMembers g1_interfaces__action__detail__strategy_task__rosidl_typesupport_introspection_c__StrategyTask_SendGoal_service_members = {
  "g1_interfaces__action",  // service namespace
  "StrategyTask_SendGoal",  // service name
  // these two fields are initialized below on the first access
  NULL,  // request message
  // g1_interfaces__action__detail__strategy_task__rosidl_typesupport_introspection_c__StrategyTask_SendGoal_Request_message_type_support_handle,
  NULL  // response message
  // g1_interfaces__action__detail__strategy_task__rosidl_typesupport_introspection_c__StrategyTask_SendGoal_Response_message_type_support_handle
};

static rosidl_service_type_support_t g1_interfaces__action__detail__strategy_task__rosidl_typesupport_introspection_c__StrategyTask_SendGoal_service_type_support_handle = {
  0,
  &g1_interfaces__action__detail__strategy_task__rosidl_typesupport_introspection_c__StrategyTask_SendGoal_service_members,
  get_service_typesupport_handle_function,
};

// Forward declaration of request/response type support functions
const rosidl_message_type_support_t *
ROSIDL_TYPESUPPORT_INTERFACE__MESSAGE_SYMBOL_NAME(rosidl_typesupport_introspection_c, g1_interfaces, action, StrategyTask_SendGoal_Request)();

const rosidl_message_type_support_t *
ROSIDL_TYPESUPPORT_INTERFACE__MESSAGE_SYMBOL_NAME(rosidl_typesupport_introspection_c, g1_interfaces, action, StrategyTask_SendGoal_Response)();

ROSIDL_TYPESUPPORT_INTROSPECTION_C_EXPORT_g1_interfaces
const rosidl_service_type_support_t *
ROSIDL_TYPESUPPORT_INTERFACE__SERVICE_SYMBOL_NAME(rosidl_typesupport_introspection_c, g1_interfaces, action, StrategyTask_SendGoal)() {
  if (!g1_interfaces__action__detail__strategy_task__rosidl_typesupport_introspection_c__StrategyTask_SendGoal_service_type_support_handle.typesupport_identifier) {
    g1_interfaces__action__detail__strategy_task__rosidl_typesupport_introspection_c__StrategyTask_SendGoal_service_type_support_handle.typesupport_identifier =
      rosidl_typesupport_introspection_c__identifier;
  }
  rosidl_typesupport_introspection_c__ServiceMembers * service_members =
    (rosidl_typesupport_introspection_c__ServiceMembers *)g1_interfaces__action__detail__strategy_task__rosidl_typesupport_introspection_c__StrategyTask_SendGoal_service_type_support_handle.data;

  if (!service_members->request_members_) {
    service_members->request_members_ =
      (const rosidl_typesupport_introspection_c__MessageMembers *)
      ROSIDL_TYPESUPPORT_INTERFACE__MESSAGE_SYMBOL_NAME(rosidl_typesupport_introspection_c, g1_interfaces, action, StrategyTask_SendGoal_Request)()->data;
  }
  if (!service_members->response_members_) {
    service_members->response_members_ =
      (const rosidl_typesupport_introspection_c__MessageMembers *)
      ROSIDL_TYPESUPPORT_INTERFACE__MESSAGE_SYMBOL_NAME(rosidl_typesupport_introspection_c, g1_interfaces, action, StrategyTask_SendGoal_Response)()->data;
  }

  return &g1_interfaces__action__detail__strategy_task__rosidl_typesupport_introspection_c__StrategyTask_SendGoal_service_type_support_handle;
}

// already included above
// #include <stddef.h>
// already included above
// #include "g1_interfaces/action/detail/strategy_task__rosidl_typesupport_introspection_c.h"
// already included above
// #include "g1_interfaces/msg/rosidl_typesupport_introspection_c__visibility_control.h"
// already included above
// #include "rosidl_typesupport_introspection_c/field_types.h"
// already included above
// #include "rosidl_typesupport_introspection_c/identifier.h"
// already included above
// #include "rosidl_typesupport_introspection_c/message_introspection.h"
// already included above
// #include "g1_interfaces/action/detail/strategy_task__functions.h"
// already included above
// #include "g1_interfaces/action/detail/strategy_task__struct.h"


// Include directives for member types
// Member `goal_id`
// already included above
// #include "unique_identifier_msgs/msg/uuid.h"
// Member `goal_id`
// already included above
// #include "unique_identifier_msgs/msg/detail/uuid__rosidl_typesupport_introspection_c.h"

#ifdef __cplusplus
extern "C"
{
#endif

void g1_interfaces__action__StrategyTask_GetResult_Request__rosidl_typesupport_introspection_c__StrategyTask_GetResult_Request_init_function(
  void * message_memory, enum rosidl_runtime_c__message_initialization _init)
{
  // TODO(karsten1987): initializers are not yet implemented for typesupport c
  // see https://github.com/ros2/ros2/issues/397
  (void) _init;
  g1_interfaces__action__StrategyTask_GetResult_Request__init(message_memory);
}

void g1_interfaces__action__StrategyTask_GetResult_Request__rosidl_typesupport_introspection_c__StrategyTask_GetResult_Request_fini_function(void * message_memory)
{
  g1_interfaces__action__StrategyTask_GetResult_Request__fini(message_memory);
}

static rosidl_typesupport_introspection_c__MessageMember g1_interfaces__action__StrategyTask_GetResult_Request__rosidl_typesupport_introspection_c__StrategyTask_GetResult_Request_message_member_array[1] = {
  {
    "goal_id",  // name
    rosidl_typesupport_introspection_c__ROS_TYPE_MESSAGE,  // type
    0,  // upper bound of string
    NULL,  // members of sub message (initialized later)
    false,  // is array
    0,  // array size
    false,  // is upper bound
    offsetof(g1_interfaces__action__StrategyTask_GetResult_Request, goal_id),  // bytes offset in struct
    NULL,  // default value
    NULL,  // size() function pointer
    NULL,  // get_const(index) function pointer
    NULL,  // get(index) function pointer
    NULL,  // fetch(index, &value) function pointer
    NULL,  // assign(index, value) function pointer
    NULL  // resize(index) function pointer
  }
};

static const rosidl_typesupport_introspection_c__MessageMembers g1_interfaces__action__StrategyTask_GetResult_Request__rosidl_typesupport_introspection_c__StrategyTask_GetResult_Request_message_members = {
  "g1_interfaces__action",  // message namespace
  "StrategyTask_GetResult_Request",  // message name
  1,  // number of fields
  sizeof(g1_interfaces__action__StrategyTask_GetResult_Request),
  g1_interfaces__action__StrategyTask_GetResult_Request__rosidl_typesupport_introspection_c__StrategyTask_GetResult_Request_message_member_array,  // message members
  g1_interfaces__action__StrategyTask_GetResult_Request__rosidl_typesupport_introspection_c__StrategyTask_GetResult_Request_init_function,  // function to initialize message memory (memory has to be allocated)
  g1_interfaces__action__StrategyTask_GetResult_Request__rosidl_typesupport_introspection_c__StrategyTask_GetResult_Request_fini_function  // function to terminate message instance (will not free memory)
};

// this is not const since it must be initialized on first access
// since C does not allow non-integral compile-time constants
static rosidl_message_type_support_t g1_interfaces__action__StrategyTask_GetResult_Request__rosidl_typesupport_introspection_c__StrategyTask_GetResult_Request_message_type_support_handle = {
  0,
  &g1_interfaces__action__StrategyTask_GetResult_Request__rosidl_typesupport_introspection_c__StrategyTask_GetResult_Request_message_members,
  get_message_typesupport_handle_function,
};

ROSIDL_TYPESUPPORT_INTROSPECTION_C_EXPORT_g1_interfaces
const rosidl_message_type_support_t *
ROSIDL_TYPESUPPORT_INTERFACE__MESSAGE_SYMBOL_NAME(rosidl_typesupport_introspection_c, g1_interfaces, action, StrategyTask_GetResult_Request)() {
  g1_interfaces__action__StrategyTask_GetResult_Request__rosidl_typesupport_introspection_c__StrategyTask_GetResult_Request_message_member_array[0].members_ =
    ROSIDL_TYPESUPPORT_INTERFACE__MESSAGE_SYMBOL_NAME(rosidl_typesupport_introspection_c, unique_identifier_msgs, msg, UUID)();
  if (!g1_interfaces__action__StrategyTask_GetResult_Request__rosidl_typesupport_introspection_c__StrategyTask_GetResult_Request_message_type_support_handle.typesupport_identifier) {
    g1_interfaces__action__StrategyTask_GetResult_Request__rosidl_typesupport_introspection_c__StrategyTask_GetResult_Request_message_type_support_handle.typesupport_identifier =
      rosidl_typesupport_introspection_c__identifier;
  }
  return &g1_interfaces__action__StrategyTask_GetResult_Request__rosidl_typesupport_introspection_c__StrategyTask_GetResult_Request_message_type_support_handle;
}
#ifdef __cplusplus
}
#endif

// already included above
// #include <stddef.h>
// already included above
// #include "g1_interfaces/action/detail/strategy_task__rosidl_typesupport_introspection_c.h"
// already included above
// #include "g1_interfaces/msg/rosidl_typesupport_introspection_c__visibility_control.h"
// already included above
// #include "rosidl_typesupport_introspection_c/field_types.h"
// already included above
// #include "rosidl_typesupport_introspection_c/identifier.h"
// already included above
// #include "rosidl_typesupport_introspection_c/message_introspection.h"
// already included above
// #include "g1_interfaces/action/detail/strategy_task__functions.h"
// already included above
// #include "g1_interfaces/action/detail/strategy_task__struct.h"


// Include directives for member types
// Member `result`
// already included above
// #include "g1_interfaces/action/strategy_task.h"
// Member `result`
// already included above
// #include "g1_interfaces/action/detail/strategy_task__rosidl_typesupport_introspection_c.h"

#ifdef __cplusplus
extern "C"
{
#endif

void g1_interfaces__action__StrategyTask_GetResult_Response__rosidl_typesupport_introspection_c__StrategyTask_GetResult_Response_init_function(
  void * message_memory, enum rosidl_runtime_c__message_initialization _init)
{
  // TODO(karsten1987): initializers are not yet implemented for typesupport c
  // see https://github.com/ros2/ros2/issues/397
  (void) _init;
  g1_interfaces__action__StrategyTask_GetResult_Response__init(message_memory);
}

void g1_interfaces__action__StrategyTask_GetResult_Response__rosidl_typesupport_introspection_c__StrategyTask_GetResult_Response_fini_function(void * message_memory)
{
  g1_interfaces__action__StrategyTask_GetResult_Response__fini(message_memory);
}

static rosidl_typesupport_introspection_c__MessageMember g1_interfaces__action__StrategyTask_GetResult_Response__rosidl_typesupport_introspection_c__StrategyTask_GetResult_Response_message_member_array[2] = {
  {
    "status",  // name
    rosidl_typesupport_introspection_c__ROS_TYPE_INT8,  // type
    0,  // upper bound of string
    NULL,  // members of sub message
    false,  // is array
    0,  // array size
    false,  // is upper bound
    offsetof(g1_interfaces__action__StrategyTask_GetResult_Response, status),  // bytes offset in struct
    NULL,  // default value
    NULL,  // size() function pointer
    NULL,  // get_const(index) function pointer
    NULL,  // get(index) function pointer
    NULL,  // fetch(index, &value) function pointer
    NULL,  // assign(index, value) function pointer
    NULL  // resize(index) function pointer
  },
  {
    "result",  // name
    rosidl_typesupport_introspection_c__ROS_TYPE_MESSAGE,  // type
    0,  // upper bound of string
    NULL,  // members of sub message (initialized later)
    false,  // is array
    0,  // array size
    false,  // is upper bound
    offsetof(g1_interfaces__action__StrategyTask_GetResult_Response, result),  // bytes offset in struct
    NULL,  // default value
    NULL,  // size() function pointer
    NULL,  // get_const(index) function pointer
    NULL,  // get(index) function pointer
    NULL,  // fetch(index, &value) function pointer
    NULL,  // assign(index, value) function pointer
    NULL  // resize(index) function pointer
  }
};

static const rosidl_typesupport_introspection_c__MessageMembers g1_interfaces__action__StrategyTask_GetResult_Response__rosidl_typesupport_introspection_c__StrategyTask_GetResult_Response_message_members = {
  "g1_interfaces__action",  // message namespace
  "StrategyTask_GetResult_Response",  // message name
  2,  // number of fields
  sizeof(g1_interfaces__action__StrategyTask_GetResult_Response),
  g1_interfaces__action__StrategyTask_GetResult_Response__rosidl_typesupport_introspection_c__StrategyTask_GetResult_Response_message_member_array,  // message members
  g1_interfaces__action__StrategyTask_GetResult_Response__rosidl_typesupport_introspection_c__StrategyTask_GetResult_Response_init_function,  // function to initialize message memory (memory has to be allocated)
  g1_interfaces__action__StrategyTask_GetResult_Response__rosidl_typesupport_introspection_c__StrategyTask_GetResult_Response_fini_function  // function to terminate message instance (will not free memory)
};

// this is not const since it must be initialized on first access
// since C does not allow non-integral compile-time constants
static rosidl_message_type_support_t g1_interfaces__action__StrategyTask_GetResult_Response__rosidl_typesupport_introspection_c__StrategyTask_GetResult_Response_message_type_support_handle = {
  0,
  &g1_interfaces__action__StrategyTask_GetResult_Response__rosidl_typesupport_introspection_c__StrategyTask_GetResult_Response_message_members,
  get_message_typesupport_handle_function,
};

ROSIDL_TYPESUPPORT_INTROSPECTION_C_EXPORT_g1_interfaces
const rosidl_message_type_support_t *
ROSIDL_TYPESUPPORT_INTERFACE__MESSAGE_SYMBOL_NAME(rosidl_typesupport_introspection_c, g1_interfaces, action, StrategyTask_GetResult_Response)() {
  g1_interfaces__action__StrategyTask_GetResult_Response__rosidl_typesupport_introspection_c__StrategyTask_GetResult_Response_message_member_array[1].members_ =
    ROSIDL_TYPESUPPORT_INTERFACE__MESSAGE_SYMBOL_NAME(rosidl_typesupport_introspection_c, g1_interfaces, action, StrategyTask_Result)();
  if (!g1_interfaces__action__StrategyTask_GetResult_Response__rosidl_typesupport_introspection_c__StrategyTask_GetResult_Response_message_type_support_handle.typesupport_identifier) {
    g1_interfaces__action__StrategyTask_GetResult_Response__rosidl_typesupport_introspection_c__StrategyTask_GetResult_Response_message_type_support_handle.typesupport_identifier =
      rosidl_typesupport_introspection_c__identifier;
  }
  return &g1_interfaces__action__StrategyTask_GetResult_Response__rosidl_typesupport_introspection_c__StrategyTask_GetResult_Response_message_type_support_handle;
}
#ifdef __cplusplus
}
#endif

// already included above
// #include "rosidl_runtime_c/service_type_support_struct.h"
// already included above
// #include "g1_interfaces/msg/rosidl_typesupport_introspection_c__visibility_control.h"
// already included above
// #include "g1_interfaces/action/detail/strategy_task__rosidl_typesupport_introspection_c.h"
// already included above
// #include "rosidl_typesupport_introspection_c/identifier.h"
// already included above
// #include "rosidl_typesupport_introspection_c/service_introspection.h"

// this is intentionally not const to allow initialization later to prevent an initialization race
static rosidl_typesupport_introspection_c__ServiceMembers g1_interfaces__action__detail__strategy_task__rosidl_typesupport_introspection_c__StrategyTask_GetResult_service_members = {
  "g1_interfaces__action",  // service namespace
  "StrategyTask_GetResult",  // service name
  // these two fields are initialized below on the first access
  NULL,  // request message
  // g1_interfaces__action__detail__strategy_task__rosidl_typesupport_introspection_c__StrategyTask_GetResult_Request_message_type_support_handle,
  NULL  // response message
  // g1_interfaces__action__detail__strategy_task__rosidl_typesupport_introspection_c__StrategyTask_GetResult_Response_message_type_support_handle
};

static rosidl_service_type_support_t g1_interfaces__action__detail__strategy_task__rosidl_typesupport_introspection_c__StrategyTask_GetResult_service_type_support_handle = {
  0,
  &g1_interfaces__action__detail__strategy_task__rosidl_typesupport_introspection_c__StrategyTask_GetResult_service_members,
  get_service_typesupport_handle_function,
};

// Forward declaration of request/response type support functions
const rosidl_message_type_support_t *
ROSIDL_TYPESUPPORT_INTERFACE__MESSAGE_SYMBOL_NAME(rosidl_typesupport_introspection_c, g1_interfaces, action, StrategyTask_GetResult_Request)();

const rosidl_message_type_support_t *
ROSIDL_TYPESUPPORT_INTERFACE__MESSAGE_SYMBOL_NAME(rosidl_typesupport_introspection_c, g1_interfaces, action, StrategyTask_GetResult_Response)();

ROSIDL_TYPESUPPORT_INTROSPECTION_C_EXPORT_g1_interfaces
const rosidl_service_type_support_t *
ROSIDL_TYPESUPPORT_INTERFACE__SERVICE_SYMBOL_NAME(rosidl_typesupport_introspection_c, g1_interfaces, action, StrategyTask_GetResult)() {
  if (!g1_interfaces__action__detail__strategy_task__rosidl_typesupport_introspection_c__StrategyTask_GetResult_service_type_support_handle.typesupport_identifier) {
    g1_interfaces__action__detail__strategy_task__rosidl_typesupport_introspection_c__StrategyTask_GetResult_service_type_support_handle.typesupport_identifier =
      rosidl_typesupport_introspection_c__identifier;
  }
  rosidl_typesupport_introspection_c__ServiceMembers * service_members =
    (rosidl_typesupport_introspection_c__ServiceMembers *)g1_interfaces__action__detail__strategy_task__rosidl_typesupport_introspection_c__StrategyTask_GetResult_service_type_support_handle.data;

  if (!service_members->request_members_) {
    service_members->request_members_ =
      (const rosidl_typesupport_introspection_c__MessageMembers *)
      ROSIDL_TYPESUPPORT_INTERFACE__MESSAGE_SYMBOL_NAME(rosidl_typesupport_introspection_c, g1_interfaces, action, StrategyTask_GetResult_Request)()->data;
  }
  if (!service_members->response_members_) {
    service_members->response_members_ =
      (const rosidl_typesupport_introspection_c__MessageMembers *)
      ROSIDL_TYPESUPPORT_INTERFACE__MESSAGE_SYMBOL_NAME(rosidl_typesupport_introspection_c, g1_interfaces, action, StrategyTask_GetResult_Response)()->data;
  }

  return &g1_interfaces__action__detail__strategy_task__rosidl_typesupport_introspection_c__StrategyTask_GetResult_service_type_support_handle;
}

// already included above
// #include <stddef.h>
// already included above
// #include "g1_interfaces/action/detail/strategy_task__rosidl_typesupport_introspection_c.h"
// already included above
// #include "g1_interfaces/msg/rosidl_typesupport_introspection_c__visibility_control.h"
// already included above
// #include "rosidl_typesupport_introspection_c/field_types.h"
// already included above
// #include "rosidl_typesupport_introspection_c/identifier.h"
// already included above
// #include "rosidl_typesupport_introspection_c/message_introspection.h"
// already included above
// #include "g1_interfaces/action/detail/strategy_task__functions.h"
// already included above
// #include "g1_interfaces/action/detail/strategy_task__struct.h"


// Include directives for member types
// Member `goal_id`
// already included above
// #include "unique_identifier_msgs/msg/uuid.h"
// Member `goal_id`
// already included above
// #include "unique_identifier_msgs/msg/detail/uuid__rosidl_typesupport_introspection_c.h"
// Member `feedback`
// already included above
// #include "g1_interfaces/action/strategy_task.h"
// Member `feedback`
// already included above
// #include "g1_interfaces/action/detail/strategy_task__rosidl_typesupport_introspection_c.h"

#ifdef __cplusplus
extern "C"
{
#endif

void g1_interfaces__action__StrategyTask_FeedbackMessage__rosidl_typesupport_introspection_c__StrategyTask_FeedbackMessage_init_function(
  void * message_memory, enum rosidl_runtime_c__message_initialization _init)
{
  // TODO(karsten1987): initializers are not yet implemented for typesupport c
  // see https://github.com/ros2/ros2/issues/397
  (void) _init;
  g1_interfaces__action__StrategyTask_FeedbackMessage__init(message_memory);
}

void g1_interfaces__action__StrategyTask_FeedbackMessage__rosidl_typesupport_introspection_c__StrategyTask_FeedbackMessage_fini_function(void * message_memory)
{
  g1_interfaces__action__StrategyTask_FeedbackMessage__fini(message_memory);
}

static rosidl_typesupport_introspection_c__MessageMember g1_interfaces__action__StrategyTask_FeedbackMessage__rosidl_typesupport_introspection_c__StrategyTask_FeedbackMessage_message_member_array[2] = {
  {
    "goal_id",  // name
    rosidl_typesupport_introspection_c__ROS_TYPE_MESSAGE,  // type
    0,  // upper bound of string
    NULL,  // members of sub message (initialized later)
    false,  // is array
    0,  // array size
    false,  // is upper bound
    offsetof(g1_interfaces__action__StrategyTask_FeedbackMessage, goal_id),  // bytes offset in struct
    NULL,  // default value
    NULL,  // size() function pointer
    NULL,  // get_const(index) function pointer
    NULL,  // get(index) function pointer
    NULL,  // fetch(index, &value) function pointer
    NULL,  // assign(index, value) function pointer
    NULL  // resize(index) function pointer
  },
  {
    "feedback",  // name
    rosidl_typesupport_introspection_c__ROS_TYPE_MESSAGE,  // type
    0,  // upper bound of string
    NULL,  // members of sub message (initialized later)
    false,  // is array
    0,  // array size
    false,  // is upper bound
    offsetof(g1_interfaces__action__StrategyTask_FeedbackMessage, feedback),  // bytes offset in struct
    NULL,  // default value
    NULL,  // size() function pointer
    NULL,  // get_const(index) function pointer
    NULL,  // get(index) function pointer
    NULL,  // fetch(index, &value) function pointer
    NULL,  // assign(index, value) function pointer
    NULL  // resize(index) function pointer
  }
};

static const rosidl_typesupport_introspection_c__MessageMembers g1_interfaces__action__StrategyTask_FeedbackMessage__rosidl_typesupport_introspection_c__StrategyTask_FeedbackMessage_message_members = {
  "g1_interfaces__action",  // message namespace
  "StrategyTask_FeedbackMessage",  // message name
  2,  // number of fields
  sizeof(g1_interfaces__action__StrategyTask_FeedbackMessage),
  g1_interfaces__action__StrategyTask_FeedbackMessage__rosidl_typesupport_introspection_c__StrategyTask_FeedbackMessage_message_member_array,  // message members
  g1_interfaces__action__StrategyTask_FeedbackMessage__rosidl_typesupport_introspection_c__StrategyTask_FeedbackMessage_init_function,  // function to initialize message memory (memory has to be allocated)
  g1_interfaces__action__StrategyTask_FeedbackMessage__rosidl_typesupport_introspection_c__StrategyTask_FeedbackMessage_fini_function  // function to terminate message instance (will not free memory)
};

// this is not const since it must be initialized on first access
// since C does not allow non-integral compile-time constants
static rosidl_message_type_support_t g1_interfaces__action__StrategyTask_FeedbackMessage__rosidl_typesupport_introspection_c__StrategyTask_FeedbackMessage_message_type_support_handle = {
  0,
  &g1_interfaces__action__StrategyTask_FeedbackMessage__rosidl_typesupport_introspection_c__StrategyTask_FeedbackMessage_message_members,
  get_message_typesupport_handle_function,
};

ROSIDL_TYPESUPPORT_INTROSPECTION_C_EXPORT_g1_interfaces
const rosidl_message_type_support_t *
ROSIDL_TYPESUPPORT_INTERFACE__MESSAGE_SYMBOL_NAME(rosidl_typesupport_introspection_c, g1_interfaces, action, StrategyTask_FeedbackMessage)() {
  g1_interfaces__action__StrategyTask_FeedbackMessage__rosidl_typesupport_introspection_c__StrategyTask_FeedbackMessage_message_member_array[0].members_ =
    ROSIDL_TYPESUPPORT_INTERFACE__MESSAGE_SYMBOL_NAME(rosidl_typesupport_introspection_c, unique_identifier_msgs, msg, UUID)();
  g1_interfaces__action__StrategyTask_FeedbackMessage__rosidl_typesupport_introspection_c__StrategyTask_FeedbackMessage_message_member_array[1].members_ =
    ROSIDL_TYPESUPPORT_INTERFACE__MESSAGE_SYMBOL_NAME(rosidl_typesupport_introspection_c, g1_interfaces, action, StrategyTask_Feedback)();
  if (!g1_interfaces__action__StrategyTask_FeedbackMessage__rosidl_typesupport_introspection_c__StrategyTask_FeedbackMessage_message_type_support_handle.typesupport_identifier) {
    g1_interfaces__action__StrategyTask_FeedbackMessage__rosidl_typesupport_introspection_c__StrategyTask_FeedbackMessage_message_type_support_handle.typesupport_identifier =
      rosidl_typesupport_introspection_c__identifier;
  }
  return &g1_interfaces__action__StrategyTask_FeedbackMessage__rosidl_typesupport_introspection_c__StrategyTask_FeedbackMessage_message_type_support_handle;
}
#ifdef __cplusplus
}
#endif
