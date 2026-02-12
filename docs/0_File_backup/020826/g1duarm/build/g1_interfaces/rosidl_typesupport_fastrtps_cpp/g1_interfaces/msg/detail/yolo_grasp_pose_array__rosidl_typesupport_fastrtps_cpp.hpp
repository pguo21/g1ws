// generated from rosidl_typesupport_fastrtps_cpp/resource/idl__rosidl_typesupport_fastrtps_cpp.hpp.em
// with input from g1_interfaces:msg/YoloGraspPoseArray.idl
// generated code does not contain a copyright notice

#ifndef G1_INTERFACES__MSG__DETAIL__YOLO_GRASP_POSE_ARRAY__ROSIDL_TYPESUPPORT_FASTRTPS_CPP_HPP_
#define G1_INTERFACES__MSG__DETAIL__YOLO_GRASP_POSE_ARRAY__ROSIDL_TYPESUPPORT_FASTRTPS_CPP_HPP_

#include "rosidl_runtime_c/message_type_support_struct.h"
#include "rosidl_typesupport_interface/macros.h"
#include "g1_interfaces/msg/rosidl_typesupport_fastrtps_cpp__visibility_control.h"
#include "g1_interfaces/msg/detail/yolo_grasp_pose_array__struct.hpp"

#ifndef _WIN32
# pragma GCC diagnostic push
# pragma GCC diagnostic ignored "-Wunused-parameter"
# ifdef __clang__
#  pragma clang diagnostic ignored "-Wdeprecated-register"
#  pragma clang diagnostic ignored "-Wreturn-type-c-linkage"
# endif
#endif
#ifndef _WIN32
# pragma GCC diagnostic pop
#endif

#include "fastcdr/Cdr.h"

namespace g1_interfaces
{

namespace msg
{

namespace typesupport_fastrtps_cpp
{

bool
ROSIDL_TYPESUPPORT_FASTRTPS_CPP_PUBLIC_g1_interfaces
cdr_serialize(
  const g1_interfaces::msg::YoloGraspPoseArray & ros_message,
  eprosima::fastcdr::Cdr & cdr);

bool
ROSIDL_TYPESUPPORT_FASTRTPS_CPP_PUBLIC_g1_interfaces
cdr_deserialize(
  eprosima::fastcdr::Cdr & cdr,
  g1_interfaces::msg::YoloGraspPoseArray & ros_message);

size_t
ROSIDL_TYPESUPPORT_FASTRTPS_CPP_PUBLIC_g1_interfaces
get_serialized_size(
  const g1_interfaces::msg::YoloGraspPoseArray & ros_message,
  size_t current_alignment);

size_t
ROSIDL_TYPESUPPORT_FASTRTPS_CPP_PUBLIC_g1_interfaces
max_serialized_size_YoloGraspPoseArray(
  bool & full_bounded,
  bool & is_plain,
  size_t current_alignment);

}  // namespace typesupport_fastrtps_cpp

}  // namespace msg

}  // namespace g1_interfaces

#ifdef __cplusplus
extern "C"
{
#endif

ROSIDL_TYPESUPPORT_FASTRTPS_CPP_PUBLIC_g1_interfaces
const rosidl_message_type_support_t *
  ROSIDL_TYPESUPPORT_INTERFACE__MESSAGE_SYMBOL_NAME(rosidl_typesupport_fastrtps_cpp, g1_interfaces, msg, YoloGraspPoseArray)();

#ifdef __cplusplus
}
#endif

#endif  // G1_INTERFACES__MSG__DETAIL__YOLO_GRASP_POSE_ARRAY__ROSIDL_TYPESUPPORT_FASTRTPS_CPP_HPP_
