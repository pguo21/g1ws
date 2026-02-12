// generated from rosidl_generator_cpp/resource/idl__builder.hpp.em
// with input from g1_interfaces:msg/ExecuteStatus.idl
// generated code does not contain a copyright notice

#ifndef G1_INTERFACES__MSG__DETAIL__EXECUTE_STATUS__BUILDER_HPP_
#define G1_INTERFACES__MSG__DETAIL__EXECUTE_STATUS__BUILDER_HPP_

#include <algorithm>
#include <utility>

#include "g1_interfaces/msg/detail/execute_status__struct.hpp"
#include "rosidl_runtime_cpp/message_initialization.hpp"


namespace g1_interfaces
{

namespace msg
{

namespace builder
{

class Init_ExecuteStatus_retryable
{
public:
  explicit Init_ExecuteStatus_retryable(::g1_interfaces::msg::ExecuteStatus & msg)
  : msg_(msg)
  {}
  ::g1_interfaces::msg::ExecuteStatus retryable(::g1_interfaces::msg::ExecuteStatus::_retryable_type arg)
  {
    msg_.retryable = std::move(arg);
    return std::move(msg_);
  }

private:
  ::g1_interfaces::msg::ExecuteStatus msg_;
};

class Init_ExecuteStatus_arm_states
{
public:
  explicit Init_ExecuteStatus_arm_states(::g1_interfaces::msg::ExecuteStatus & msg)
  : msg_(msg)
  {}
  Init_ExecuteStatus_retryable arm_states(::g1_interfaces::msg::ExecuteStatus::_arm_states_type arg)
  {
    msg_.arm_states = std::move(arg);
    return Init_ExecuteStatus_retryable(msg_);
  }

private:
  ::g1_interfaces::msg::ExecuteStatus msg_;
};

class Init_ExecuteStatus_err
{
public:
  explicit Init_ExecuteStatus_err(::g1_interfaces::msg::ExecuteStatus & msg)
  : msg_(msg)
  {}
  Init_ExecuteStatus_arm_states err(::g1_interfaces::msg::ExecuteStatus::_err_type arg)
  {
    msg_.err = std::move(arg);
    return Init_ExecuteStatus_arm_states(msg_);
  }

private:
  ::g1_interfaces::msg::ExecuteStatus msg_;
};

class Init_ExecuteStatus_success
{
public:
  explicit Init_ExecuteStatus_success(::g1_interfaces::msg::ExecuteStatus & msg)
  : msg_(msg)
  {}
  Init_ExecuteStatus_err success(::g1_interfaces::msg::ExecuteStatus::_success_type arg)
  {
    msg_.success = std::move(arg);
    return Init_ExecuteStatus_err(msg_);
  }

private:
  ::g1_interfaces::msg::ExecuteStatus msg_;
};

class Init_ExecuteStatus_current_phase
{
public:
  explicit Init_ExecuteStatus_current_phase(::g1_interfaces::msg::ExecuteStatus & msg)
  : msg_(msg)
  {}
  Init_ExecuteStatus_success current_phase(::g1_interfaces::msg::ExecuteStatus::_current_phase_type arg)
  {
    msg_.current_phase = std::move(arg);
    return Init_ExecuteStatus_success(msg_);
  }

private:
  ::g1_interfaces::msg::ExecuteStatus msg_;
};

class Init_ExecuteStatus_info
{
public:
  explicit Init_ExecuteStatus_info(::g1_interfaces::msg::ExecuteStatus & msg)
  : msg_(msg)
  {}
  Init_ExecuteStatus_current_phase info(::g1_interfaces::msg::ExecuteStatus::_info_type arg)
  {
    msg_.info = std::move(arg);
    return Init_ExecuteStatus_current_phase(msg_);
  }

private:
  ::g1_interfaces::msg::ExecuteStatus msg_;
};

class Init_ExecuteStatus_time_use
{
public:
  explicit Init_ExecuteStatus_time_use(::g1_interfaces::msg::ExecuteStatus & msg)
  : msg_(msg)
  {}
  Init_ExecuteStatus_info time_use(::g1_interfaces::msg::ExecuteStatus::_time_use_type arg)
  {
    msg_.time_use = std::move(arg);
    return Init_ExecuteStatus_info(msg_);
  }

private:
  ::g1_interfaces::msg::ExecuteStatus msg_;
};

class Init_ExecuteStatus_object_info
{
public:
  Init_ExecuteStatus_object_info()
  : msg_(::rosidl_runtime_cpp::MessageInitialization::SKIP)
  {}
  Init_ExecuteStatus_time_use object_info(::g1_interfaces::msg::ExecuteStatus::_object_info_type arg)
  {
    msg_.object_info = std::move(arg);
    return Init_ExecuteStatus_time_use(msg_);
  }

private:
  ::g1_interfaces::msg::ExecuteStatus msg_;
};

}  // namespace builder

}  // namespace msg

template<typename MessageType>
auto build();

template<>
inline
auto build<::g1_interfaces::msg::ExecuteStatus>()
{
  return g1_interfaces::msg::builder::Init_ExecuteStatus_object_info();
}

}  // namespace g1_interfaces

#endif  // G1_INTERFACES__MSG__DETAIL__EXECUTE_STATUS__BUILDER_HPP_
