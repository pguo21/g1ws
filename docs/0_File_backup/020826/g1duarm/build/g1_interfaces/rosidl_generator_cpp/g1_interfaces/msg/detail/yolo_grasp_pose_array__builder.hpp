// generated from rosidl_generator_cpp/resource/idl__builder.hpp.em
// with input from g1_interfaces:msg/YoloGraspPoseArray.idl
// generated code does not contain a copyright notice

#ifndef G1_INTERFACES__MSG__DETAIL__YOLO_GRASP_POSE_ARRAY__BUILDER_HPP_
#define G1_INTERFACES__MSG__DETAIL__YOLO_GRASP_POSE_ARRAY__BUILDER_HPP_

#include <algorithm>
#include <utility>

#include "g1_interfaces/msg/detail/yolo_grasp_pose_array__struct.hpp"
#include "rosidl_runtime_cpp/message_initialization.hpp"


namespace g1_interfaces
{

namespace msg
{

namespace builder
{

class Init_YoloGraspPoseArray_detections
{
public:
  explicit Init_YoloGraspPoseArray_detections(::g1_interfaces::msg::YoloGraspPoseArray & msg)
  : msg_(msg)
  {}
  ::g1_interfaces::msg::YoloGraspPoseArray detections(::g1_interfaces::msg::YoloGraspPoseArray::_detections_type arg)
  {
    msg_.detections = std::move(arg);
    return std::move(msg_);
  }

private:
  ::g1_interfaces::msg::YoloGraspPoseArray msg_;
};

class Init_YoloGraspPoseArray_header
{
public:
  Init_YoloGraspPoseArray_header()
  : msg_(::rosidl_runtime_cpp::MessageInitialization::SKIP)
  {}
  Init_YoloGraspPoseArray_detections header(::g1_interfaces::msg::YoloGraspPoseArray::_header_type arg)
  {
    msg_.header = std::move(arg);
    return Init_YoloGraspPoseArray_detections(msg_);
  }

private:
  ::g1_interfaces::msg::YoloGraspPoseArray msg_;
};

}  // namespace builder

}  // namespace msg

template<typename MessageType>
auto build();

template<>
inline
auto build<::g1_interfaces::msg::YoloGraspPoseArray>()
{
  return g1_interfaces::msg::builder::Init_YoloGraspPoseArray_header();
}

}  // namespace g1_interfaces

#endif  // G1_INTERFACES__MSG__DETAIL__YOLO_GRASP_POSE_ARRAY__BUILDER_HPP_
