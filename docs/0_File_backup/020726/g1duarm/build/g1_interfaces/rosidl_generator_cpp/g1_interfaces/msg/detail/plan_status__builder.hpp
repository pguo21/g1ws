// generated from rosidl_generator_cpp/resource/idl__builder.hpp.em
// with input from g1_interfaces:msg/PlanStatus.idl
// generated code does not contain a copyright notice

#ifndef G1_INTERFACES__MSG__DETAIL__PLAN_STATUS__BUILDER_HPP_
#define G1_INTERFACES__MSG__DETAIL__PLAN_STATUS__BUILDER_HPP_

#include <algorithm>
#include <utility>

#include "g1_interfaces/msg/detail/plan_status__struct.hpp"
#include "rosidl_runtime_cpp/message_initialization.hpp"


namespace g1_interfaces
{

namespace msg
{

namespace builder
{

class Init_PlanStatus_info
{
public:
  explicit Init_PlanStatus_info(::g1_interfaces::msg::PlanStatus & msg)
  : msg_(msg)
  {}
  ::g1_interfaces::msg::PlanStatus info(::g1_interfaces::msg::PlanStatus::_info_type arg)
  {
    msg_.info = std::move(arg);
    return std::move(msg_);
  }

private:
  ::g1_interfaces::msg::PlanStatus msg_;
};

class Init_PlanStatus_object_info
{
public:
  Init_PlanStatus_object_info()
  : msg_(::rosidl_runtime_cpp::MessageInitialization::SKIP)
  {}
  Init_PlanStatus_info object_info(::g1_interfaces::msg::PlanStatus::_object_info_type arg)
  {
    msg_.object_info = std::move(arg);
    return Init_PlanStatus_info(msg_);
  }

private:
  ::g1_interfaces::msg::PlanStatus msg_;
};

}  // namespace builder

}  // namespace msg

template<typename MessageType>
auto build();

template<>
inline
auto build<::g1_interfaces::msg::PlanStatus>()
{
  return g1_interfaces::msg::builder::Init_PlanStatus_object_info();
}

}  // namespace g1_interfaces

#endif  // G1_INTERFACES__MSG__DETAIL__PLAN_STATUS__BUILDER_HPP_
