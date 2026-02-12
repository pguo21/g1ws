// generated from rosidl_generator_cpp/resource/idl__builder.hpp.em
// with input from g1_interfaces:msg/TrajStatus.idl
// generated code does not contain a copyright notice

#ifndef G1_INTERFACES__MSG__DETAIL__TRAJ_STATUS__BUILDER_HPP_
#define G1_INTERFACES__MSG__DETAIL__TRAJ_STATUS__BUILDER_HPP_

#include <algorithm>
#include <utility>

#include "g1_interfaces/msg/detail/traj_status__struct.hpp"
#include "rosidl_runtime_cpp/message_initialization.hpp"


namespace g1_interfaces
{

namespace msg
{

namespace builder
{

class Init_TrajStatus_joint_error
{
public:
  explicit Init_TrajStatus_joint_error(::g1_interfaces::msg::TrajStatus & msg)
  : msg_(msg)
  {}
  ::g1_interfaces::msg::TrajStatus joint_error(::g1_interfaces::msg::TrajStatus::_joint_error_type arg)
  {
    msg_.joint_error = std::move(arg);
    return std::move(msg_);
  }

private:
  ::g1_interfaces::msg::TrajStatus msg_;
};

class Init_TrajStatus_joint_desired
{
public:
  explicit Init_TrajStatus_joint_desired(::g1_interfaces::msg::TrajStatus & msg)
  : msg_(msg)
  {}
  Init_TrajStatus_joint_error joint_desired(::g1_interfaces::msg::TrajStatus::_joint_desired_type arg)
  {
    msg_.joint_desired = std::move(arg);
    return Init_TrajStatus_joint_error(msg_);
  }

private:
  ::g1_interfaces::msg::TrajStatus msg_;
};

class Init_TrajStatus_joint_actual
{
public:
  explicit Init_TrajStatus_joint_actual(::g1_interfaces::msg::TrajStatus & msg)
  : msg_(msg)
  {}
  Init_TrajStatus_joint_desired joint_actual(::g1_interfaces::msg::TrajStatus::_joint_actual_type arg)
  {
    msg_.joint_actual = std::move(arg);
    return Init_TrajStatus_joint_desired(msg_);
  }

private:
  ::g1_interfaces::msg::TrajStatus msg_;
};

class Init_TrajStatus_joint_names
{
public:
  explicit Init_TrajStatus_joint_names(::g1_interfaces::msg::TrajStatus & msg)
  : msg_(msg)
  {}
  Init_TrajStatus_joint_actual joint_names(::g1_interfaces::msg::TrajStatus::_joint_names_type arg)
  {
    msg_.joint_names = std::move(arg);
    return Init_TrajStatus_joint_actual(msg_);
  }

private:
  ::g1_interfaces::msg::TrajStatus msg_;
};

class Init_TrajStatus_time_use
{
public:
  Init_TrajStatus_time_use()
  : msg_(::rosidl_runtime_cpp::MessageInitialization::SKIP)
  {}
  Init_TrajStatus_joint_names time_use(::g1_interfaces::msg::TrajStatus::_time_use_type arg)
  {
    msg_.time_use = std::move(arg);
    return Init_TrajStatus_joint_names(msg_);
  }

private:
  ::g1_interfaces::msg::TrajStatus msg_;
};

}  // namespace builder

}  // namespace msg

template<typename MessageType>
auto build();

template<>
inline
auto build<::g1_interfaces::msg::TrajStatus>()
{
  return g1_interfaces::msg::builder::Init_TrajStatus_time_use();
}

}  // namespace g1_interfaces

#endif  // G1_INTERFACES__MSG__DETAIL__TRAJ_STATUS__BUILDER_HPP_
