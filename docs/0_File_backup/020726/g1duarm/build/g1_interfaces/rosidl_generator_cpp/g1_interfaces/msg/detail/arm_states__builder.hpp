// generated from rosidl_generator_cpp/resource/idl__builder.hpp.em
// with input from g1_interfaces:msg/ArmStates.idl
// generated code does not contain a copyright notice

#ifndef G1_INTERFACES__MSG__DETAIL__ARM_STATES__BUILDER_HPP_
#define G1_INTERFACES__MSG__DETAIL__ARM_STATES__BUILDER_HPP_

#include <algorithm>
#include <utility>

#include "g1_interfaces/msg/detail/arm_states__struct.hpp"
#include "rosidl_runtime_cpp/message_initialization.hpp"


namespace g1_interfaces
{

namespace msg
{

namespace builder
{

class Init_ArmStates_arm_status
{
public:
  explicit Init_ArmStates_arm_status(::g1_interfaces::msg::ArmStates & msg)
  : msg_(msg)
  {}
  ::g1_interfaces::msg::ArmStates arm_status(::g1_interfaces::msg::ArmStates::_arm_status_type arg)
  {
    msg_.arm_status = std::move(arg);
    return std::move(msg_);
  }

private:
  ::g1_interfaces::msg::ArmStates msg_;
};

class Init_ArmStates_arm_model
{
public:
  explicit Init_ArmStates_arm_model(::g1_interfaces::msg::ArmStates & msg)
  : msg_(msg)
  {}
  Init_ArmStates_arm_status arm_model(::g1_interfaces::msg::ArmStates::_arm_model_type arg)
  {
    msg_.arm_model = std::move(arg);
    return Init_ArmStates_arm_status(msg_);
  }

private:
  ::g1_interfaces::msg::ArmStates msg_;
};

class Init_ArmStates_header
{
public:
  Init_ArmStates_header()
  : msg_(::rosidl_runtime_cpp::MessageInitialization::SKIP)
  {}
  Init_ArmStates_arm_model header(::g1_interfaces::msg::ArmStates::_header_type arg)
  {
    msg_.header = std::move(arg);
    return Init_ArmStates_arm_model(msg_);
  }

private:
  ::g1_interfaces::msg::ArmStates msg_;
};

}  // namespace builder

}  // namespace msg

template<typename MessageType>
auto build();

template<>
inline
auto build<::g1_interfaces::msg::ArmStates>()
{
  return g1_interfaces::msg::builder::Init_ArmStates_header();
}

}  // namespace g1_interfaces

#endif  // G1_INTERFACES__MSG__DETAIL__ARM_STATES__BUILDER_HPP_
