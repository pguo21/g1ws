// generated from rosidl_generator_cpp/resource/idl__builder.hpp.em
// with input from g1_interfaces:msg/GraspPose.idl
// generated code does not contain a copyright notice

#ifndef G1_INTERFACES__MSG__DETAIL__GRASP_POSE__BUILDER_HPP_
#define G1_INTERFACES__MSG__DETAIL__GRASP_POSE__BUILDER_HPP_

#include <algorithm>
#include <utility>

#include "g1_interfaces/msg/detail/grasp_pose__struct.hpp"
#include "rosidl_runtime_cpp/message_initialization.hpp"


namespace g1_interfaces
{

namespace msg
{

namespace builder
{

class Init_GraspPose_grasp_comp
{
public:
  explicit Init_GraspPose_grasp_comp(::g1_interfaces::msg::GraspPose & msg)
  : msg_(msg)
  {}
  ::g1_interfaces::msg::GraspPose grasp_comp(::g1_interfaces::msg::GraspPose::_grasp_comp_type arg)
  {
    msg_.grasp_comp = std::move(arg);
    return std::move(msg_);
  }

private:
  ::g1_interfaces::msg::GraspPose msg_;
};

class Init_GraspPose_grasp_pose_stamped
{
public:
  Init_GraspPose_grasp_pose_stamped()
  : msg_(::rosidl_runtime_cpp::MessageInitialization::SKIP)
  {}
  Init_GraspPose_grasp_comp grasp_pose_stamped(::g1_interfaces::msg::GraspPose::_grasp_pose_stamped_type arg)
  {
    msg_.grasp_pose_stamped = std::move(arg);
    return Init_GraspPose_grasp_comp(msg_);
  }

private:
  ::g1_interfaces::msg::GraspPose msg_;
};

}  // namespace builder

}  // namespace msg

template<typename MessageType>
auto build();

template<>
inline
auto build<::g1_interfaces::msg::GraspPose>()
{
  return g1_interfaces::msg::builder::Init_GraspPose_grasp_pose_stamped();
}

}  // namespace g1_interfaces

#endif  // G1_INTERFACES__MSG__DETAIL__GRASP_POSE__BUILDER_HPP_
