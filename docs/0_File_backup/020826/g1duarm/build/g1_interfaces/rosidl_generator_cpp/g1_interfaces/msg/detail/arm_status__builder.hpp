// generated from rosidl_generator_cpp/resource/idl__builder.hpp.em
// with input from g1_interfaces:msg/ArmStatus.idl
// generated code does not contain a copyright notice

#ifndef G1_INTERFACES__MSG__DETAIL__ARM_STATUS__BUILDER_HPP_
#define G1_INTERFACES__MSG__DETAIL__ARM_STATUS__BUILDER_HPP_

#include <algorithm>
#include <utility>

#include "g1_interfaces/msg/detail/arm_status__struct.hpp"
#include "rosidl_runtime_cpp/message_initialization.hpp"


namespace g1_interfaces
{

namespace msg
{

namespace builder
{

class Init_ArmStatus_right
{
public:
  explicit Init_ArmStatus_right(::g1_interfaces::msg::ArmStatus & msg)
  : msg_(msg)
  {}
  ::g1_interfaces::msg::ArmStatus right(::g1_interfaces::msg::ArmStatus::_right_type arg)
  {
    msg_.right = std::move(arg);
    return std::move(msg_);
  }

private:
  ::g1_interfaces::msg::ArmStatus msg_;
};

class Init_ArmStatus_left
{
public:
  Init_ArmStatus_left()
  : msg_(::rosidl_runtime_cpp::MessageInitialization::SKIP)
  {}
  Init_ArmStatus_right left(::g1_interfaces::msg::ArmStatus::_left_type arg)
  {
    msg_.left = std::move(arg);
    return Init_ArmStatus_right(msg_);
  }

private:
  ::g1_interfaces::msg::ArmStatus msg_;
};

}  // namespace builder

}  // namespace msg

template<typename MessageType>
auto build();

template<>
inline
auto build<::g1_interfaces::msg::ArmStatus>()
{
  return g1_interfaces::msg::builder::Init_ArmStatus_left();
}

}  // namespace g1_interfaces

#endif  // G1_INTERFACES__MSG__DETAIL__ARM_STATUS__BUILDER_HPP_
