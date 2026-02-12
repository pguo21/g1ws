// generated from rosidl_generator_cpp/resource/idl__builder.hpp.em
// with input from g1_interfaces:msg/IKJointsComp.idl
// generated code does not contain a copyright notice

#ifndef G1_INTERFACES__MSG__DETAIL__IK_JOINTS_COMP__BUILDER_HPP_
#define G1_INTERFACES__MSG__DETAIL__IK_JOINTS_COMP__BUILDER_HPP_

#include <algorithm>
#include <utility>

#include "g1_interfaces/msg/detail/ik_joints_comp__struct.hpp"
#include "rosidl_runtime_cpp/message_initialization.hpp"


namespace g1_interfaces
{

namespace msg
{

namespace builder
{

class Init_IKJointsComp_action_comp
{
public:
  explicit Init_IKJointsComp_action_comp(::g1_interfaces::msg::IKJointsComp & msg)
  : msg_(msg)
  {}
  ::g1_interfaces::msg::IKJointsComp action_comp(::g1_interfaces::msg::IKJointsComp::_action_comp_type arg)
  {
    msg_.action_comp = std::move(arg);
    return std::move(msg_);
  }

private:
  ::g1_interfaces::msg::IKJointsComp msg_;
};

class Init_IKJointsComp_cost_total
{
public:
  explicit Init_IKJointsComp_cost_total(::g1_interfaces::msg::IKJointsComp & msg)
  : msg_(msg)
  {}
  Init_IKJointsComp_action_comp cost_total(::g1_interfaces::msg::IKJointsComp::_cost_total_type arg)
  {
    msg_.cost_total = std::move(arg);
    return Init_IKJointsComp_action_comp(msg_);
  }

private:
  ::g1_interfaces::msg::IKJointsComp msg_;
};

class Init_IKJointsComp_cost_flip
{
public:
  explicit Init_IKJointsComp_cost_flip(::g1_interfaces::msg::IKJointsComp & msg)
  : msg_(msg)
  {}
  Init_IKJointsComp_cost_total cost_flip(::g1_interfaces::msg::IKJointsComp::_cost_flip_type arg)
  {
    msg_.cost_flip = std::move(arg);
    return Init_IKJointsComp_cost_total(msg_);
  }

private:
  ::g1_interfaces::msg::IKJointsComp msg_;
};

class Init_IKJointsComp_cost_manip
{
public:
  explicit Init_IKJointsComp_cost_manip(::g1_interfaces::msg::IKJointsComp & msg)
  : msg_(msg)
  {}
  Init_IKJointsComp_cost_flip cost_manip(::g1_interfaces::msg::IKJointsComp::_cost_manip_type arg)
  {
    msg_.cost_manip = std::move(arg);
    return Init_IKJointsComp_cost_flip(msg_);
  }

private:
  ::g1_interfaces::msg::IKJointsComp msg_;
};

class Init_IKJointsComp_cost_limit
{
public:
  explicit Init_IKJointsComp_cost_limit(::g1_interfaces::msg::IKJointsComp & msg)
  : msg_(msg)
  {}
  Init_IKJointsComp_cost_manip cost_limit(::g1_interfaces::msg::IKJointsComp::_cost_limit_type arg)
  {
    msg_.cost_limit = std::move(arg);
    return Init_IKJointsComp_cost_manip(msg_);
  }

private:
  ::g1_interfaces::msg::IKJointsComp msg_;
};

class Init_IKJointsComp_cost_displ
{
public:
  Init_IKJointsComp_cost_displ()
  : msg_(::rosidl_runtime_cpp::MessageInitialization::SKIP)
  {}
  Init_IKJointsComp_cost_limit cost_displ(::g1_interfaces::msg::IKJointsComp::_cost_displ_type arg)
  {
    msg_.cost_displ = std::move(arg);
    return Init_IKJointsComp_cost_limit(msg_);
  }

private:
  ::g1_interfaces::msg::IKJointsComp msg_;
};

}  // namespace builder

}  // namespace msg

template<typename MessageType>
auto build();

template<>
inline
auto build<::g1_interfaces::msg::IKJointsComp>()
{
  return g1_interfaces::msg::builder::Init_IKJointsComp_cost_displ();
}

}  // namespace g1_interfaces

#endif  // G1_INTERFACES__MSG__DETAIL__IK_JOINTS_COMP__BUILDER_HPP_
