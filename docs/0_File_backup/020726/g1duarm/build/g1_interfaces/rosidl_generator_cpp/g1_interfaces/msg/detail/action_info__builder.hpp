// generated from rosidl_generator_cpp/resource/idl__builder.hpp.em
// with input from g1_interfaces:msg/ActionInfo.idl
// generated code does not contain a copyright notice

#ifndef G1_INTERFACES__MSG__DETAIL__ACTION_INFO__BUILDER_HPP_
#define G1_INTERFACES__MSG__DETAIL__ACTION_INFO__BUILDER_HPP_

#include <algorithm>
#include <utility>

#include "g1_interfaces/msg/detail/action_info__struct.hpp"
#include "rosidl_runtime_cpp/message_initialization.hpp"


namespace g1_interfaces
{

namespace msg
{

namespace builder
{

class Init_ActionInfo_op_id
{
public:
  explicit Init_ActionInfo_op_id(::g1_interfaces::msg::ActionInfo & msg)
  : msg_(msg)
  {}
  ::g1_interfaces::msg::ActionInfo op_id(::g1_interfaces::msg::ActionInfo::_op_id_type arg)
  {
    msg_.op_id = std::move(arg);
    return std::move(msg_);
  }

private:
  ::g1_interfaces::msg::ActionInfo msg_;
};

class Init_ActionInfo_stage_id
{
public:
  explicit Init_ActionInfo_stage_id(::g1_interfaces::msg::ActionInfo & msg)
  : msg_(msg)
  {}
  Init_ActionInfo_op_id stage_id(::g1_interfaces::msg::ActionInfo::_stage_id_type arg)
  {
    msg_.stage_id = std::move(arg);
    return Init_ActionInfo_op_id(msg_);
  }

private:
  ::g1_interfaces::msg::ActionInfo msg_;
};

class Init_ActionInfo_scene_id
{
public:
  Init_ActionInfo_scene_id()
  : msg_(::rosidl_runtime_cpp::MessageInitialization::SKIP)
  {}
  Init_ActionInfo_stage_id scene_id(::g1_interfaces::msg::ActionInfo::_scene_id_type arg)
  {
    msg_.scene_id = std::move(arg);
    return Init_ActionInfo_stage_id(msg_);
  }

private:
  ::g1_interfaces::msg::ActionInfo msg_;
};

}  // namespace builder

}  // namespace msg

template<typename MessageType>
auto build();

template<>
inline
auto build<::g1_interfaces::msg::ActionInfo>()
{
  return g1_interfaces::msg::builder::Init_ActionInfo_scene_id();
}

}  // namespace g1_interfaces

#endif  // G1_INTERFACES__MSG__DETAIL__ACTION_INFO__BUILDER_HPP_
