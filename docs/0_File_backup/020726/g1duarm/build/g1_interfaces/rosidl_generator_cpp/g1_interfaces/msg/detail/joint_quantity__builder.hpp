// generated from rosidl_generator_cpp/resource/idl__builder.hpp.em
// with input from g1_interfaces:msg/JointQuantity.idl
// generated code does not contain a copyright notice

#ifndef G1_INTERFACES__MSG__DETAIL__JOINT_QUANTITY__BUILDER_HPP_
#define G1_INTERFACES__MSG__DETAIL__JOINT_QUANTITY__BUILDER_HPP_

#include <algorithm>
#include <utility>

#include "g1_interfaces/msg/detail/joint_quantity__struct.hpp"
#include "rosidl_runtime_cpp/message_initialization.hpp"


namespace g1_interfaces
{

namespace msg
{

namespace builder
{

class Init_JointQuantity_velocity
{
public:
  explicit Init_JointQuantity_velocity(::g1_interfaces::msg::JointQuantity & msg)
  : msg_(msg)
  {}
  ::g1_interfaces::msg::JointQuantity velocity(::g1_interfaces::msg::JointQuantity::_velocity_type arg)
  {
    msg_.velocity = std::move(arg);
    return std::move(msg_);
  }

private:
  ::g1_interfaces::msg::JointQuantity msg_;
};

class Init_JointQuantity_position
{
public:
  explicit Init_JointQuantity_position(::g1_interfaces::msg::JointQuantity & msg)
  : msg_(msg)
  {}
  Init_JointQuantity_velocity position(::g1_interfaces::msg::JointQuantity::_position_type arg)
  {
    msg_.position = std::move(arg);
    return Init_JointQuantity_velocity(msg_);
  }

private:
  ::g1_interfaces::msg::JointQuantity msg_;
};

class Init_JointQuantity_value
{
public:
  explicit Init_JointQuantity_value(::g1_interfaces::msg::JointQuantity & msg)
  : msg_(msg)
  {}
  Init_JointQuantity_position value(::g1_interfaces::msg::JointQuantity::_value_type arg)
  {
    msg_.value = std::move(arg);
    return Init_JointQuantity_position(msg_);
  }

private:
  ::g1_interfaces::msg::JointQuantity msg_;
};

class Init_JointQuantity_name
{
public:
  Init_JointQuantity_name()
  : msg_(::rosidl_runtime_cpp::MessageInitialization::SKIP)
  {}
  Init_JointQuantity_value name(::g1_interfaces::msg::JointQuantity::_name_type arg)
  {
    msg_.name = std::move(arg);
    return Init_JointQuantity_value(msg_);
  }

private:
  ::g1_interfaces::msg::JointQuantity msg_;
};

}  // namespace builder

}  // namespace msg

template<typename MessageType>
auto build();

template<>
inline
auto build<::g1_interfaces::msg::JointQuantity>()
{
  return g1_interfaces::msg::builder::Init_JointQuantity_name();
}

}  // namespace g1_interfaces

#endif  // G1_INTERFACES__MSG__DETAIL__JOINT_QUANTITY__BUILDER_HPP_
