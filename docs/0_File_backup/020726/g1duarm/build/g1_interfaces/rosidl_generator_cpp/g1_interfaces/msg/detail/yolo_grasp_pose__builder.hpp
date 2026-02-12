// generated from rosidl_generator_cpp/resource/idl__builder.hpp.em
// with input from g1_interfaces:msg/YoloGraspPose.idl
// generated code does not contain a copyright notice

#ifndef G1_INTERFACES__MSG__DETAIL__YOLO_GRASP_POSE__BUILDER_HPP_
#define G1_INTERFACES__MSG__DETAIL__YOLO_GRASP_POSE__BUILDER_HPP_

#include <algorithm>
#include <utility>

#include "g1_interfaces/msg/detail/yolo_grasp_pose__struct.hpp"
#include "rosidl_runtime_cpp/message_initialization.hpp"


namespace g1_interfaces
{

namespace msg
{

namespace builder
{

class Init_YoloGraspPose_confidence
{
public:
  explicit Init_YoloGraspPose_confidence(::g1_interfaces::msg::YoloGraspPose & msg)
  : msg_(msg)
  {}
  ::g1_interfaces::msg::YoloGraspPose confidence(::g1_interfaces::msg::YoloGraspPose::_confidence_type arg)
  {
    msg_.confidence = std::move(arg);
    return std::move(msg_);
  }

private:
  ::g1_interfaces::msg::YoloGraspPose msg_;
};

class Init_YoloGraspPose_pose
{
public:
  explicit Init_YoloGraspPose_pose(::g1_interfaces::msg::YoloGraspPose & msg)
  : msg_(msg)
  {}
  Init_YoloGraspPose_confidence pose(::g1_interfaces::msg::YoloGraspPose::_pose_type arg)
  {
    msg_.pose = std::move(arg);
    return Init_YoloGraspPose_confidence(msg_);
  }

private:
  ::g1_interfaces::msg::YoloGraspPose msg_;
};

class Init_YoloGraspPose_header
{
public:
  explicit Init_YoloGraspPose_header(::g1_interfaces::msg::YoloGraspPose & msg)
  : msg_(msg)
  {}
  Init_YoloGraspPose_pose header(::g1_interfaces::msg::YoloGraspPose::_header_type arg)
  {
    msg_.header = std::move(arg);
    return Init_YoloGraspPose_pose(msg_);
  }

private:
  ::g1_interfaces::msg::YoloGraspPose msg_;
};

class Init_YoloGraspPose_object_type
{
public:
  explicit Init_YoloGraspPose_object_type(::g1_interfaces::msg::YoloGraspPose & msg)
  : msg_(msg)
  {}
  Init_YoloGraspPose_header object_type(::g1_interfaces::msg::YoloGraspPose::_object_type_type arg)
  {
    msg_.object_type = std::move(arg);
    return Init_YoloGraspPose_header(msg_);
  }

private:
  ::g1_interfaces::msg::YoloGraspPose msg_;
};

class Init_YoloGraspPose_object_name
{
public:
  explicit Init_YoloGraspPose_object_name(::g1_interfaces::msg::YoloGraspPose & msg)
  : msg_(msg)
  {}
  Init_YoloGraspPose_object_type object_name(::g1_interfaces::msg::YoloGraspPose::_object_name_type arg)
  {
    msg_.object_name = std::move(arg);
    return Init_YoloGraspPose_object_type(msg_);
  }

private:
  ::g1_interfaces::msg::YoloGraspPose msg_;
};

class Init_YoloGraspPose_object_id
{
public:
  Init_YoloGraspPose_object_id()
  : msg_(::rosidl_runtime_cpp::MessageInitialization::SKIP)
  {}
  Init_YoloGraspPose_object_name object_id(::g1_interfaces::msg::YoloGraspPose::_object_id_type arg)
  {
    msg_.object_id = std::move(arg);
    return Init_YoloGraspPose_object_name(msg_);
  }

private:
  ::g1_interfaces::msg::YoloGraspPose msg_;
};

}  // namespace builder

}  // namespace msg

template<typename MessageType>
auto build();

template<>
inline
auto build<::g1_interfaces::msg::YoloGraspPose>()
{
  return g1_interfaces::msg::builder::Init_YoloGraspPose_object_id();
}

}  // namespace g1_interfaces

#endif  // G1_INTERFACES__MSG__DETAIL__YOLO_GRASP_POSE__BUILDER_HPP_
