// generated from rosidl_typesupport_introspection_c/resource/idl__type_support.c.em
// with input from g1_interfaces:msg/YoloGraspPoseArray.idl
// generated code does not contain a copyright notice

#include <stddef.h>
#include "g1_interfaces/msg/detail/yolo_grasp_pose_array__rosidl_typesupport_introspection_c.h"
#include "g1_interfaces/msg/rosidl_typesupport_introspection_c__visibility_control.h"
#include "rosidl_typesupport_introspection_c/field_types.h"
#include "rosidl_typesupport_introspection_c/identifier.h"
#include "rosidl_typesupport_introspection_c/message_introspection.h"
#include "g1_interfaces/msg/detail/yolo_grasp_pose_array__functions.h"
#include "g1_interfaces/msg/detail/yolo_grasp_pose_array__struct.h"


// Include directives for member types
// Member `header`
#include "std_msgs/msg/header.h"
// Member `header`
#include "std_msgs/msg/detail/header__rosidl_typesupport_introspection_c.h"
// Member `detections`
#include "g1_interfaces/msg/yolo_grasp_pose.h"
// Member `detections`
#include "g1_interfaces/msg/detail/yolo_grasp_pose__rosidl_typesupport_introspection_c.h"

#ifdef __cplusplus
extern "C"
{
#endif

void g1_interfaces__msg__YoloGraspPoseArray__rosidl_typesupport_introspection_c__YoloGraspPoseArray_init_function(
  void * message_memory, enum rosidl_runtime_c__message_initialization _init)
{
  // TODO(karsten1987): initializers are not yet implemented for typesupport c
  // see https://github.com/ros2/ros2/issues/397
  (void) _init;
  g1_interfaces__msg__YoloGraspPoseArray__init(message_memory);
}

void g1_interfaces__msg__YoloGraspPoseArray__rosidl_typesupport_introspection_c__YoloGraspPoseArray_fini_function(void * message_memory)
{
  g1_interfaces__msg__YoloGraspPoseArray__fini(message_memory);
}

size_t g1_interfaces__msg__YoloGraspPoseArray__rosidl_typesupport_introspection_c__size_function__YoloGraspPoseArray__detections(
  const void * untyped_member)
{
  const g1_interfaces__msg__YoloGraspPose__Sequence * member =
    (const g1_interfaces__msg__YoloGraspPose__Sequence *)(untyped_member);
  return member->size;
}

const void * g1_interfaces__msg__YoloGraspPoseArray__rosidl_typesupport_introspection_c__get_const_function__YoloGraspPoseArray__detections(
  const void * untyped_member, size_t index)
{
  const g1_interfaces__msg__YoloGraspPose__Sequence * member =
    (const g1_interfaces__msg__YoloGraspPose__Sequence *)(untyped_member);
  return &member->data[index];
}

void * g1_interfaces__msg__YoloGraspPoseArray__rosidl_typesupport_introspection_c__get_function__YoloGraspPoseArray__detections(
  void * untyped_member, size_t index)
{
  g1_interfaces__msg__YoloGraspPose__Sequence * member =
    (g1_interfaces__msg__YoloGraspPose__Sequence *)(untyped_member);
  return &member->data[index];
}

void g1_interfaces__msg__YoloGraspPoseArray__rosidl_typesupport_introspection_c__fetch_function__YoloGraspPoseArray__detections(
  const void * untyped_member, size_t index, void * untyped_value)
{
  const g1_interfaces__msg__YoloGraspPose * item =
    ((const g1_interfaces__msg__YoloGraspPose *)
    g1_interfaces__msg__YoloGraspPoseArray__rosidl_typesupport_introspection_c__get_const_function__YoloGraspPoseArray__detections(untyped_member, index));
  g1_interfaces__msg__YoloGraspPose * value =
    (g1_interfaces__msg__YoloGraspPose *)(untyped_value);
  *value = *item;
}

void g1_interfaces__msg__YoloGraspPoseArray__rosidl_typesupport_introspection_c__assign_function__YoloGraspPoseArray__detections(
  void * untyped_member, size_t index, const void * untyped_value)
{
  g1_interfaces__msg__YoloGraspPose * item =
    ((g1_interfaces__msg__YoloGraspPose *)
    g1_interfaces__msg__YoloGraspPoseArray__rosidl_typesupport_introspection_c__get_function__YoloGraspPoseArray__detections(untyped_member, index));
  const g1_interfaces__msg__YoloGraspPose * value =
    (const g1_interfaces__msg__YoloGraspPose *)(untyped_value);
  *item = *value;
}

bool g1_interfaces__msg__YoloGraspPoseArray__rosidl_typesupport_introspection_c__resize_function__YoloGraspPoseArray__detections(
  void * untyped_member, size_t size)
{
  g1_interfaces__msg__YoloGraspPose__Sequence * member =
    (g1_interfaces__msg__YoloGraspPose__Sequence *)(untyped_member);
  g1_interfaces__msg__YoloGraspPose__Sequence__fini(member);
  return g1_interfaces__msg__YoloGraspPose__Sequence__init(member, size);
}

static rosidl_typesupport_introspection_c__MessageMember g1_interfaces__msg__YoloGraspPoseArray__rosidl_typesupport_introspection_c__YoloGraspPoseArray_message_member_array[2] = {
  {
    "header",  // name
    rosidl_typesupport_introspection_c__ROS_TYPE_MESSAGE,  // type
    0,  // upper bound of string
    NULL,  // members of sub message (initialized later)
    false,  // is array
    0,  // array size
    false,  // is upper bound
    offsetof(g1_interfaces__msg__YoloGraspPoseArray, header),  // bytes offset in struct
    NULL,  // default value
    NULL,  // size() function pointer
    NULL,  // get_const(index) function pointer
    NULL,  // get(index) function pointer
    NULL,  // fetch(index, &value) function pointer
    NULL,  // assign(index, value) function pointer
    NULL  // resize(index) function pointer
  },
  {
    "detections",  // name
    rosidl_typesupport_introspection_c__ROS_TYPE_MESSAGE,  // type
    0,  // upper bound of string
    NULL,  // members of sub message (initialized later)
    true,  // is array
    0,  // array size
    false,  // is upper bound
    offsetof(g1_interfaces__msg__YoloGraspPoseArray, detections),  // bytes offset in struct
    NULL,  // default value
    g1_interfaces__msg__YoloGraspPoseArray__rosidl_typesupport_introspection_c__size_function__YoloGraspPoseArray__detections,  // size() function pointer
    g1_interfaces__msg__YoloGraspPoseArray__rosidl_typesupport_introspection_c__get_const_function__YoloGraspPoseArray__detections,  // get_const(index) function pointer
    g1_interfaces__msg__YoloGraspPoseArray__rosidl_typesupport_introspection_c__get_function__YoloGraspPoseArray__detections,  // get(index) function pointer
    g1_interfaces__msg__YoloGraspPoseArray__rosidl_typesupport_introspection_c__fetch_function__YoloGraspPoseArray__detections,  // fetch(index, &value) function pointer
    g1_interfaces__msg__YoloGraspPoseArray__rosidl_typesupport_introspection_c__assign_function__YoloGraspPoseArray__detections,  // assign(index, value) function pointer
    g1_interfaces__msg__YoloGraspPoseArray__rosidl_typesupport_introspection_c__resize_function__YoloGraspPoseArray__detections  // resize(index) function pointer
  }
};

static const rosidl_typesupport_introspection_c__MessageMembers g1_interfaces__msg__YoloGraspPoseArray__rosidl_typesupport_introspection_c__YoloGraspPoseArray_message_members = {
  "g1_interfaces__msg",  // message namespace
  "YoloGraspPoseArray",  // message name
  2,  // number of fields
  sizeof(g1_interfaces__msg__YoloGraspPoseArray),
  g1_interfaces__msg__YoloGraspPoseArray__rosidl_typesupport_introspection_c__YoloGraspPoseArray_message_member_array,  // message members
  g1_interfaces__msg__YoloGraspPoseArray__rosidl_typesupport_introspection_c__YoloGraspPoseArray_init_function,  // function to initialize message memory (memory has to be allocated)
  g1_interfaces__msg__YoloGraspPoseArray__rosidl_typesupport_introspection_c__YoloGraspPoseArray_fini_function  // function to terminate message instance (will not free memory)
};

// this is not const since it must be initialized on first access
// since C does not allow non-integral compile-time constants
static rosidl_message_type_support_t g1_interfaces__msg__YoloGraspPoseArray__rosidl_typesupport_introspection_c__YoloGraspPoseArray_message_type_support_handle = {
  0,
  &g1_interfaces__msg__YoloGraspPoseArray__rosidl_typesupport_introspection_c__YoloGraspPoseArray_message_members,
  get_message_typesupport_handle_function,
};

ROSIDL_TYPESUPPORT_INTROSPECTION_C_EXPORT_g1_interfaces
const rosidl_message_type_support_t *
ROSIDL_TYPESUPPORT_INTERFACE__MESSAGE_SYMBOL_NAME(rosidl_typesupport_introspection_c, g1_interfaces, msg, YoloGraspPoseArray)() {
  g1_interfaces__msg__YoloGraspPoseArray__rosidl_typesupport_introspection_c__YoloGraspPoseArray_message_member_array[0].members_ =
    ROSIDL_TYPESUPPORT_INTERFACE__MESSAGE_SYMBOL_NAME(rosidl_typesupport_introspection_c, std_msgs, msg, Header)();
  g1_interfaces__msg__YoloGraspPoseArray__rosidl_typesupport_introspection_c__YoloGraspPoseArray_message_member_array[1].members_ =
    ROSIDL_TYPESUPPORT_INTERFACE__MESSAGE_SYMBOL_NAME(rosidl_typesupport_introspection_c, g1_interfaces, msg, YoloGraspPose)();
  if (!g1_interfaces__msg__YoloGraspPoseArray__rosidl_typesupport_introspection_c__YoloGraspPoseArray_message_type_support_handle.typesupport_identifier) {
    g1_interfaces__msg__YoloGraspPoseArray__rosidl_typesupport_introspection_c__YoloGraspPoseArray_message_type_support_handle.typesupport_identifier =
      rosidl_typesupport_introspection_c__identifier;
  }
  return &g1_interfaces__msg__YoloGraspPoseArray__rosidl_typesupport_introspection_c__YoloGraspPoseArray_message_type_support_handle;
}
#ifdef __cplusplus
}
#endif
