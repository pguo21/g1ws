// generated from rosidl_generator_cpp/resource/idl__builder.hpp.em
// with input from g1_interfaces:msg/ExecuteMsg.idl
// generated code does not contain a copyright notice

#ifndef G1_INTERFACES__MSG__DETAIL__EXECUTE_MSG__BUILDER_HPP_
#define G1_INTERFACES__MSG__DETAIL__EXECUTE_MSG__BUILDER_HPP_

#include <algorithm>
#include <utility>

#include "g1_interfaces/msg/detail/execute_msg__struct.hpp"
#include "rosidl_runtime_cpp/message_initialization.hpp"


namespace g1_interfaces
{

namespace msg
{

namespace builder
{

class Init_ExecuteMsg_plan_info
{
public:
  explicit Init_ExecuteMsg_plan_info(::g1_interfaces::msg::ExecuteMsg & msg)
  : msg_(msg)
  {}
  ::g1_interfaces::msg::ExecuteMsg plan_info(::g1_interfaces::msg::ExecuteMsg::_plan_info_type arg)
  {
    msg_.plan_info = std::move(arg);
    return std::move(msg_);
  }

private:
  ::g1_interfaces::msg::ExecuteMsg msg_;
};

class Init_ExecuteMsg_success
{
public:
  Init_ExecuteMsg_success()
  : msg_(::rosidl_runtime_cpp::MessageInitialization::SKIP)
  {}
  Init_ExecuteMsg_plan_info success(::g1_interfaces::msg::ExecuteMsg::_success_type arg)
  {
    msg_.success = std::move(arg);
    return Init_ExecuteMsg_plan_info(msg_);
  }

private:
  ::g1_interfaces::msg::ExecuteMsg msg_;
};

}  // namespace builder

}  // namespace msg

template<typename MessageType>
auto build();

template<>
inline
auto build<::g1_interfaces::msg::ExecuteMsg>()
{
  return g1_interfaces::msg::builder::Init_ExecuteMsg_success();
}

}  // namespace g1_interfaces

#endif  // G1_INTERFACES__MSG__DETAIL__EXECUTE_MSG__BUILDER_HPP_
