// generated from rosidl_generator_cpp/resource/idl__builder.hpp.em
// with input from g1_interfaces:msg/ErrMsg.idl
// generated code does not contain a copyright notice

#ifndef G1_INTERFACES__MSG__DETAIL__ERR_MSG__BUILDER_HPP_
#define G1_INTERFACES__MSG__DETAIL__ERR_MSG__BUILDER_HPP_

#include <algorithm>
#include <utility>

#include "g1_interfaces/msg/detail/err_msg__struct.hpp"
#include "rosidl_runtime_cpp/message_initialization.hpp"


namespace g1_interfaces
{

namespace msg
{

namespace builder
{

class Init_ErrMsg_err_msg
{
public:
  explicit Init_ErrMsg_err_msg(::g1_interfaces::msg::ErrMsg & msg)
  : msg_(msg)
  {}
  ::g1_interfaces::msg::ErrMsg err_msg(::g1_interfaces::msg::ErrMsg::_err_msg_type arg)
  {
    msg_.err_msg = std::move(arg);
    return std::move(msg_);
  }

private:
  ::g1_interfaces::msg::ErrMsg msg_;
};

class Init_ErrMsg_err_code
{
public:
  Init_ErrMsg_err_code()
  : msg_(::rosidl_runtime_cpp::MessageInitialization::SKIP)
  {}
  Init_ErrMsg_err_msg err_code(::g1_interfaces::msg::ErrMsg::_err_code_type arg)
  {
    msg_.err_code = std::move(arg);
    return Init_ErrMsg_err_msg(msg_);
  }

private:
  ::g1_interfaces::msg::ErrMsg msg_;
};

}  // namespace builder

}  // namespace msg

template<typename MessageType>
auto build();

template<>
inline
auto build<::g1_interfaces::msg::ErrMsg>()
{
  return g1_interfaces::msg::builder::Init_ErrMsg_err_code();
}

}  // namespace g1_interfaces

#endif  // G1_INTERFACES__MSG__DETAIL__ERR_MSG__BUILDER_HPP_
