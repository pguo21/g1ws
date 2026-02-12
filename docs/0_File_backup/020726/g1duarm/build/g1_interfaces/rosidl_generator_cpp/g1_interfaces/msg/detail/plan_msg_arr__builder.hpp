// generated from rosidl_generator_cpp/resource/idl__builder.hpp.em
// with input from g1_interfaces:msg/PlanMsgArr.idl
// generated code does not contain a copyright notice

#ifndef G1_INTERFACES__MSG__DETAIL__PLAN_MSG_ARR__BUILDER_HPP_
#define G1_INTERFACES__MSG__DETAIL__PLAN_MSG_ARR__BUILDER_HPP_

#include <algorithm>
#include <utility>

#include "g1_interfaces/msg/detail/plan_msg_arr__struct.hpp"
#include "rosidl_runtime_cpp/message_initialization.hpp"


namespace g1_interfaces
{

namespace msg
{

namespace builder
{

class Init_PlanMsgArr_plans
{
public:
  Init_PlanMsgArr_plans()
  : msg_(::rosidl_runtime_cpp::MessageInitialization::SKIP)
  {}
  ::g1_interfaces::msg::PlanMsgArr plans(::g1_interfaces::msg::PlanMsgArr::_plans_type arg)
  {
    msg_.plans = std::move(arg);
    return std::move(msg_);
  }

private:
  ::g1_interfaces::msg::PlanMsgArr msg_;
};

}  // namespace builder

}  // namespace msg

template<typename MessageType>
auto build();

template<>
inline
auto build<::g1_interfaces::msg::PlanMsgArr>()
{
  return g1_interfaces::msg::builder::Init_PlanMsgArr_plans();
}

}  // namespace g1_interfaces

#endif  // G1_INTERFACES__MSG__DETAIL__PLAN_MSG_ARR__BUILDER_HPP_
