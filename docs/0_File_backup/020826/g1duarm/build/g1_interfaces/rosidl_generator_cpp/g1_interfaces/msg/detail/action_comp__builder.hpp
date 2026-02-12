// generated from rosidl_generator_cpp/resource/idl__builder.hpp.em
// with input from g1_interfaces:msg/ActionComp.idl
// generated code does not contain a copyright notice

#ifndef G1_INTERFACES__MSG__DETAIL__ACTION_COMP__BUILDER_HPP_
#define G1_INTERFACES__MSG__DETAIL__ACTION_COMP__BUILDER_HPP_

#include <algorithm>
#include <utility>

#include "g1_interfaces/msg/detail/action_comp__struct.hpp"
#include "rosidl_runtime_cpp/message_initialization.hpp"


namespace g1_interfaces
{

namespace msg
{

namespace builder
{

class Init_ActionComp_arm
{
public:
  explicit Init_ActionComp_arm(::g1_interfaces::msg::ActionComp & msg)
  : msg_(msg)
  {}
  ::g1_interfaces::msg::ActionComp arm(::g1_interfaces::msg::ActionComp::_arm_type arg)
  {
    msg_.arm = std::move(arg);
    return std::move(msg_);
  }

private:
  ::g1_interfaces::msg::ActionComp msg_;
};

class Init_ActionComp_stage
{
public:
  explicit Init_ActionComp_stage(::g1_interfaces::msg::ActionComp & msg)
  : msg_(msg)
  {}
  Init_ActionComp_arm stage(::g1_interfaces::msg::ActionComp::_stage_type arg)
  {
    msg_.stage = std::move(arg);
    return Init_ActionComp_arm(msg_);
  }

private:
  ::g1_interfaces::msg::ActionComp msg_;
};

class Init_ActionComp_type
{
public:
  Init_ActionComp_type()
  : msg_(::rosidl_runtime_cpp::MessageInitialization::SKIP)
  {}
  Init_ActionComp_stage type(::g1_interfaces::msg::ActionComp::_type_type arg)
  {
    msg_.type = std::move(arg);
    return Init_ActionComp_stage(msg_);
  }

private:
  ::g1_interfaces::msg::ActionComp msg_;
};

}  // namespace builder

}  // namespace msg

template<typename MessageType>
auto build();

template<>
inline
auto build<::g1_interfaces::msg::ActionComp>()
{
  return g1_interfaces::msg::builder::Init_ActionComp_type();
}

}  // namespace g1_interfaces

#endif  // G1_INTERFACES__MSG__DETAIL__ACTION_COMP__BUILDER_HPP_
