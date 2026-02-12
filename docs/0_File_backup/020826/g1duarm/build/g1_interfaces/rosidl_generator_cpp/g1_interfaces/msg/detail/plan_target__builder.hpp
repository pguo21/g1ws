// generated from rosidl_generator_cpp/resource/idl__builder.hpp.em
// with input from g1_interfaces:msg/PlanTarget.idl
// generated code does not contain a copyright notice

#ifndef G1_INTERFACES__MSG__DETAIL__PLAN_TARGET__BUILDER_HPP_
#define G1_INTERFACES__MSG__DETAIL__PLAN_TARGET__BUILDER_HPP_

#include <algorithm>
#include <utility>

#include "g1_interfaces/msg/detail/plan_target__struct.hpp"
#include "rosidl_runtime_cpp/message_initialization.hpp"


namespace g1_interfaces
{

namespace msg
{

namespace builder
{

class Init_PlanTarget_h_offset_distance
{
public:
  explicit Init_PlanTarget_h_offset_distance(::g1_interfaces::msg::PlanTarget & msg)
  : msg_(msg)
  {}
  ::g1_interfaces::msg::PlanTarget h_offset_distance(::g1_interfaces::msg::PlanTarget::_h_offset_distance_type arg)
  {
    msg_.h_offset_distance = std::move(arg);
    return std::move(msg_);
  }

private:
  ::g1_interfaces::msg::PlanTarget msg_;
};

class Init_PlanTarget_h_offset_enable
{
public:
  explicit Init_PlanTarget_h_offset_enable(::g1_interfaces::msg::PlanTarget & msg)
  : msg_(msg)
  {}
  Init_PlanTarget_h_offset_distance h_offset_enable(::g1_interfaces::msg::PlanTarget::_h_offset_enable_type arg)
  {
    msg_.h_offset_enable = std::move(arg);
    return Init_PlanTarget_h_offset_distance(msg_);
  }

private:
  ::g1_interfaces::msg::PlanTarget msg_;
};

class Init_PlanTarget_arm
{
public:
  explicit Init_PlanTarget_arm(::g1_interfaces::msg::PlanTarget & msg)
  : msg_(msg)
  {}
  Init_PlanTarget_h_offset_enable arm(::g1_interfaces::msg::PlanTarget::_arm_type arg)
  {
    msg_.arm = std::move(arg);
    return Init_PlanTarget_h_offset_enable(msg_);
  }

private:
  ::g1_interfaces::msg::PlanTarget msg_;
};

class Init_PlanTarget_pose_variant
{
public:
  explicit Init_PlanTarget_pose_variant(::g1_interfaces::msg::PlanTarget & msg)
  : msg_(msg)
  {}
  Init_PlanTarget_arm pose_variant(::g1_interfaces::msg::PlanTarget::_pose_variant_type arg)
  {
    msg_.pose_variant = std::move(arg);
    return Init_PlanTarget_arm(msg_);
  }

private:
  ::g1_interfaces::msg::PlanTarget msg_;
};

class Init_PlanTarget_action_type
{
public:
  explicit Init_PlanTarget_action_type(::g1_interfaces::msg::PlanTarget & msg)
  : msg_(msg)
  {}
  Init_PlanTarget_pose_variant action_type(::g1_interfaces::msg::PlanTarget::_action_type_type arg)
  {
    msg_.action_type = std::move(arg);
    return Init_PlanTarget_pose_variant(msg_);
  }

private:
  ::g1_interfaces::msg::PlanTarget msg_;
};

class Init_PlanTarget_pose_type
{
public:
  explicit Init_PlanTarget_pose_type(::g1_interfaces::msg::PlanTarget & msg)
  : msg_(msg)
  {}
  Init_PlanTarget_action_type pose_type(::g1_interfaces::msg::PlanTarget::_pose_type_type arg)
  {
    msg_.pose_type = std::move(arg);
    return Init_PlanTarget_action_type(msg_);
  }

private:
  ::g1_interfaces::msg::PlanTarget msg_;
};

class Init_PlanTarget_object_pose
{
public:
  explicit Init_PlanTarget_object_pose(::g1_interfaces::msg::PlanTarget & msg)
  : msg_(msg)
  {}
  Init_PlanTarget_pose_type object_pose(::g1_interfaces::msg::PlanTarget::_object_pose_type arg)
  {
    msg_.object_pose = std::move(arg);
    return Init_PlanTarget_pose_type(msg_);
  }

private:
  ::g1_interfaces::msg::PlanTarget msg_;
};

class Init_PlanTarget_object_info
{
public:
  Init_PlanTarget_object_info()
  : msg_(::rosidl_runtime_cpp::MessageInitialization::SKIP)
  {}
  Init_PlanTarget_object_pose object_info(::g1_interfaces::msg::PlanTarget::_object_info_type arg)
  {
    msg_.object_info = std::move(arg);
    return Init_PlanTarget_object_pose(msg_);
  }

private:
  ::g1_interfaces::msg::PlanTarget msg_;
};

}  // namespace builder

}  // namespace msg

template<typename MessageType>
auto build();

template<>
inline
auto build<::g1_interfaces::msg::PlanTarget>()
{
  return g1_interfaces::msg::builder::Init_PlanTarget_object_info();
}

}  // namespace g1_interfaces

#endif  // G1_INTERFACES__MSG__DETAIL__PLAN_TARGET__BUILDER_HPP_
