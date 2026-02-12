// generated from rosidl_generator_cpp/resource/idl__builder.hpp.em
// with input from g1_interfaces:msg/ObjectIKInfo.idl
// generated code does not contain a copyright notice

#ifndef G1_INTERFACES__MSG__DETAIL__OBJECT_IK_INFO__BUILDER_HPP_
#define G1_INTERFACES__MSG__DETAIL__OBJECT_IK_INFO__BUILDER_HPP_

#include <algorithm>
#include <utility>

#include "g1_interfaces/msg/detail/object_ik_info__struct.hpp"
#include "rosidl_runtime_cpp/message_initialization.hpp"


namespace g1_interfaces
{

namespace msg
{

namespace builder
{

class Init_ObjectIKInfo_cost_total
{
public:
  explicit Init_ObjectIKInfo_cost_total(::g1_interfaces::msg::ObjectIKInfo & msg)
  : msg_(msg)
  {}
  ::g1_interfaces::msg::ObjectIKInfo cost_total(::g1_interfaces::msg::ObjectIKInfo::_cost_total_type arg)
  {
    msg_.cost_total = std::move(arg);
    return std::move(msg_);
  }

private:
  ::g1_interfaces::msg::ObjectIKInfo msg_;
};

class Init_ObjectIKInfo_q_sol_id
{
public:
  explicit Init_ObjectIKInfo_q_sol_id(::g1_interfaces::msg::ObjectIKInfo & msg)
  : msg_(msg)
  {}
  Init_ObjectIKInfo_cost_total q_sol_id(::g1_interfaces::msg::ObjectIKInfo::_q_sol_id_type arg)
  {
    msg_.q_sol_id = std::move(arg);
    return Init_ObjectIKInfo_cost_total(msg_);
  }

private:
  ::g1_interfaces::msg::ObjectIKInfo msg_;
};

class Init_ObjectIKInfo_action_comp
{
public:
  explicit Init_ObjectIKInfo_action_comp(::g1_interfaces::msg::ObjectIKInfo & msg)
  : msg_(msg)
  {}
  Init_ObjectIKInfo_q_sol_id action_comp(::g1_interfaces::msg::ObjectIKInfo::_action_comp_type arg)
  {
    msg_.action_comp = std::move(arg);
    return Init_ObjectIKInfo_q_sol_id(msg_);
  }

private:
  ::g1_interfaces::msg::ObjectIKInfo msg_;
};

class Init_ObjectIKInfo_action_info
{
public:
  explicit Init_ObjectIKInfo_action_info(::g1_interfaces::msg::ObjectIKInfo & msg)
  : msg_(msg)
  {}
  Init_ObjectIKInfo_action_comp action_info(::g1_interfaces::msg::ObjectIKInfo::_action_info_type arg)
  {
    msg_.action_info = std::move(arg);
    return Init_ObjectIKInfo_action_comp(msg_);
  }

private:
  ::g1_interfaces::msg::ObjectIKInfo msg_;
};

class Init_ObjectIKInfo_object_info
{
public:
  Init_ObjectIKInfo_object_info()
  : msg_(::rosidl_runtime_cpp::MessageInitialization::SKIP)
  {}
  Init_ObjectIKInfo_action_info object_info(::g1_interfaces::msg::ObjectIKInfo::_object_info_type arg)
  {
    msg_.object_info = std::move(arg);
    return Init_ObjectIKInfo_action_info(msg_);
  }

private:
  ::g1_interfaces::msg::ObjectIKInfo msg_;
};

}  // namespace builder

}  // namespace msg

template<typename MessageType>
auto build();

template<>
inline
auto build<::g1_interfaces::msg::ObjectIKInfo>()
{
  return g1_interfaces::msg::builder::Init_ObjectIKInfo_object_info();
}

}  // namespace g1_interfaces

#endif  // G1_INTERFACES__MSG__DETAIL__OBJECT_IK_INFO__BUILDER_HPP_
