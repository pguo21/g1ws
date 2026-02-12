// generated from rosidl_generator_cpp/resource/idl__builder.hpp.em
// with input from g1_interfaces:srv/Back2HomeState.idl
// generated code does not contain a copyright notice

#ifndef G1_INTERFACES__SRV__DETAIL__BACK2_HOME_STATE__BUILDER_HPP_
#define G1_INTERFACES__SRV__DETAIL__BACK2_HOME_STATE__BUILDER_HPP_

#include <algorithm>
#include <utility>

#include "g1_interfaces/srv/detail/back2_home_state__struct.hpp"
#include "rosidl_runtime_cpp/message_initialization.hpp"


namespace g1_interfaces
{

namespace srv
{


}  // namespace srv

template<typename MessageType>
auto build();

template<>
inline
auto build<::g1_interfaces::srv::Back2HomeState_Request>()
{
  return ::g1_interfaces::srv::Back2HomeState_Request(rosidl_runtime_cpp::MessageInitialization::ZERO);
}

}  // namespace g1_interfaces


namespace g1_interfaces
{

namespace srv
{

namespace builder
{

class Init_Back2HomeState_Response_message
{
public:
  explicit Init_Back2HomeState_Response_message(::g1_interfaces::srv::Back2HomeState_Response & msg)
  : msg_(msg)
  {}
  ::g1_interfaces::srv::Back2HomeState_Response message(::g1_interfaces::srv::Back2HomeState_Response::_message_type arg)
  {
    msg_.message = std::move(arg);
    return std::move(msg_);
  }

private:
  ::g1_interfaces::srv::Back2HomeState_Response msg_;
};

class Init_Back2HomeState_Response_success
{
public:
  Init_Back2HomeState_Response_success()
  : msg_(::rosidl_runtime_cpp::MessageInitialization::SKIP)
  {}
  Init_Back2HomeState_Response_message success(::g1_interfaces::srv::Back2HomeState_Response::_success_type arg)
  {
    msg_.success = std::move(arg);
    return Init_Back2HomeState_Response_message(msg_);
  }

private:
  ::g1_interfaces::srv::Back2HomeState_Response msg_;
};

}  // namespace builder

}  // namespace srv

template<typename MessageType>
auto build();

template<>
inline
auto build<::g1_interfaces::srv::Back2HomeState_Response>()
{
  return g1_interfaces::srv::builder::Init_Back2HomeState_Response_success();
}

}  // namespace g1_interfaces

#endif  // G1_INTERFACES__SRV__DETAIL__BACK2_HOME_STATE__BUILDER_HPP_
