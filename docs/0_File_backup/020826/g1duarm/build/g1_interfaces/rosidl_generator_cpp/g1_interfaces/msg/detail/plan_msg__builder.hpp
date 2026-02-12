// generated from rosidl_generator_cpp/resource/idl__builder.hpp.em
// with input from g1_interfaces:msg/PlanMsg.idl
// generated code does not contain a copyright notice

#ifndef G1_INTERFACES__MSG__DETAIL__PLAN_MSG__BUILDER_HPP_
#define G1_INTERFACES__MSG__DETAIL__PLAN_MSG__BUILDER_HPP_

#include <algorithm>
#include <utility>

#include "g1_interfaces/msg/detail/plan_msg__struct.hpp"
#include "rosidl_runtime_cpp/message_initialization.hpp"


namespace g1_interfaces
{

namespace msg
{

namespace builder
{

class Init_PlanMsg_traj_comp
{
public:
  explicit Init_PlanMsg_traj_comp(::g1_interfaces::msg::PlanMsg & msg)
  : msg_(msg)
  {}
  ::g1_interfaces::msg::PlanMsg traj_comp(::g1_interfaces::msg::PlanMsg::_traj_comp_type arg)
  {
    msg_.traj_comp = std::move(arg);
    return std::move(msg_);
  }

private:
  ::g1_interfaces::msg::PlanMsg msg_;
};

class Init_PlanMsg_traj_id
{
public:
  explicit Init_PlanMsg_traj_id(::g1_interfaces::msg::PlanMsg & msg)
  : msg_(msg)
  {}
  Init_PlanMsg_traj_comp traj_id(::g1_interfaces::msg::PlanMsg::_traj_id_type arg)
  {
    msg_.traj_id = std::move(arg);
    return Init_PlanMsg_traj_comp(msg_);
  }

private:
  ::g1_interfaces::msg::PlanMsg msg_;
};

class Init_PlanMsg_action_comp
{
public:
  explicit Init_PlanMsg_action_comp(::g1_interfaces::msg::PlanMsg & msg)
  : msg_(msg)
  {}
  Init_PlanMsg_traj_id action_comp(::g1_interfaces::msg::PlanMsg::_action_comp_type arg)
  {
    msg_.action_comp = std::move(arg);
    return Init_PlanMsg_traj_id(msg_);
  }

private:
  ::g1_interfaces::msg::PlanMsg msg_;
};

class Init_PlanMsg_action_info
{
public:
  explicit Init_PlanMsg_action_info(::g1_interfaces::msg::PlanMsg & msg)
  : msg_(msg)
  {}
  Init_PlanMsg_action_comp action_info(::g1_interfaces::msg::PlanMsg::_action_info_type arg)
  {
    msg_.action_info = std::move(arg);
    return Init_PlanMsg_action_comp(msg_);
  }

private:
  ::g1_interfaces::msg::PlanMsg msg_;
};

class Init_PlanMsg_object_info
{
public:
  explicit Init_PlanMsg_object_info(::g1_interfaces::msg::PlanMsg & msg)
  : msg_(msg)
  {}
  Init_PlanMsg_action_info object_info(::g1_interfaces::msg::PlanMsg::_object_info_type arg)
  {
    msg_.object_info = std::move(arg);
    return Init_PlanMsg_action_info(msg_);
  }

private:
  ::g1_interfaces::msg::PlanMsg msg_;
};

class Init_PlanMsg_error_msg
{
public:
  explicit Init_PlanMsg_error_msg(::g1_interfaces::msg::PlanMsg & msg)
  : msg_(msg)
  {}
  Init_PlanMsg_object_info error_msg(::g1_interfaces::msg::PlanMsg::_error_msg_type arg)
  {
    msg_.error_msg = std::move(arg);
    return Init_PlanMsg_object_info(msg_);
  }

private:
  ::g1_interfaces::msg::PlanMsg msg_;
};

class Init_PlanMsg_err_code
{
public:
  explicit Init_PlanMsg_err_code(::g1_interfaces::msg::PlanMsg & msg)
  : msg_(msg)
  {}
  Init_PlanMsg_error_msg err_code(::g1_interfaces::msg::PlanMsg::_err_code_type arg)
  {
    msg_.err_code = std::move(arg);
    return Init_PlanMsg_error_msg(msg_);
  }

private:
  ::g1_interfaces::msg::PlanMsg msg_;
};

class Init_PlanMsg_success
{
public:
  Init_PlanMsg_success()
  : msg_(::rosidl_runtime_cpp::MessageInitialization::SKIP)
  {}
  Init_PlanMsg_err_code success(::g1_interfaces::msg::PlanMsg::_success_type arg)
  {
    msg_.success = std::move(arg);
    return Init_PlanMsg_err_code(msg_);
  }

private:
  ::g1_interfaces::msg::PlanMsg msg_;
};

}  // namespace builder

}  // namespace msg

template<typename MessageType>
auto build();

template<>
inline
auto build<::g1_interfaces::msg::PlanMsg>()
{
  return g1_interfaces::msg::builder::Init_PlanMsg_success();
}

}  // namespace g1_interfaces

#endif  // G1_INTERFACES__MSG__DETAIL__PLAN_MSG__BUILDER_HPP_
