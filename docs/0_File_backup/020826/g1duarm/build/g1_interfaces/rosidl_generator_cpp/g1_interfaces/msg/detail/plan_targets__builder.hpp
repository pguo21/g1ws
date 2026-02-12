// generated from rosidl_generator_cpp/resource/idl__builder.hpp.em
// with input from g1_interfaces:msg/PlanTargets.idl
// generated code does not contain a copyright notice

#ifndef G1_INTERFACES__MSG__DETAIL__PLAN_TARGETS__BUILDER_HPP_
#define G1_INTERFACES__MSG__DETAIL__PLAN_TARGETS__BUILDER_HPP_

#include <algorithm>
#include <utility>

#include "g1_interfaces/msg/detail/plan_targets__struct.hpp"
#include "rosidl_runtime_cpp/message_initialization.hpp"


namespace g1_interfaces
{

namespace msg
{

namespace builder
{

class Init_PlanTargets_targets
{
public:
  explicit Init_PlanTargets_targets(::g1_interfaces::msg::PlanTargets & msg)
  : msg_(msg)
  {}
  ::g1_interfaces::msg::PlanTargets targets(::g1_interfaces::msg::PlanTargets::_targets_type arg)
  {
    msg_.targets = std::move(arg);
    return std::move(msg_);
  }

private:
  ::g1_interfaces::msg::PlanTargets msg_;
};

class Init_PlanTargets_action_comp
{
public:
  explicit Init_PlanTargets_action_comp(::g1_interfaces::msg::PlanTargets & msg)
  : msg_(msg)
  {}
  Init_PlanTargets_targets action_comp(::g1_interfaces::msg::PlanTargets::_action_comp_type arg)
  {
    msg_.action_comp = std::move(arg);
    return Init_PlanTargets_targets(msg_);
  }

private:
  ::g1_interfaces::msg::PlanTargets msg_;
};

class Init_PlanTargets_arm
{
public:
  explicit Init_PlanTargets_arm(::g1_interfaces::msg::PlanTargets & msg)
  : msg_(msg)
  {}
  Init_PlanTargets_action_comp arm(::g1_interfaces::msg::PlanTargets::_arm_type arg)
  {
    msg_.arm = std::move(arg);
    return Init_PlanTargets_action_comp(msg_);
  }

private:
  ::g1_interfaces::msg::PlanTargets msg_;
};

class Init_PlanTargets_action_type
{
public:
  Init_PlanTargets_action_type()
  : msg_(::rosidl_runtime_cpp::MessageInitialization::SKIP)
  {}
  Init_PlanTargets_arm action_type(::g1_interfaces::msg::PlanTargets::_action_type_type arg)
  {
    msg_.action_type = std::move(arg);
    return Init_PlanTargets_arm(msg_);
  }

private:
  ::g1_interfaces::msg::PlanTargets msg_;
};

}  // namespace builder

}  // namespace msg

template<typename MessageType>
auto build();

template<>
inline
auto build<::g1_interfaces::msg::PlanTargets>()
{
  return g1_interfaces::msg::builder::Init_PlanTargets_action_type();
}

}  // namespace g1_interfaces

#endif  // G1_INTERFACES__MSG__DETAIL__PLAN_TARGETS__BUILDER_HPP_
