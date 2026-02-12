// generated from rosidl_generator_cpp/resource/idl__builder.hpp.em
// with input from g1_interfaces:msg/ObjectIKSorted.idl
// generated code does not contain a copyright notice

#ifndef G1_INTERFACES__MSG__DETAIL__OBJECT_IK_SORTED__BUILDER_HPP_
#define G1_INTERFACES__MSG__DETAIL__OBJECT_IK_SORTED__BUILDER_HPP_

#include <algorithm>
#include <utility>

#include "g1_interfaces/msg/detail/object_ik_sorted__struct.hpp"
#include "rosidl_runtime_cpp/message_initialization.hpp"


namespace g1_interfaces
{

namespace msg
{

namespace builder
{

class Init_ObjectIKSorted_sort_cost
{
public:
  explicit Init_ObjectIKSorted_sort_cost(::g1_interfaces::msg::ObjectIKSorted & msg)
  : msg_(msg)
  {}
  ::g1_interfaces::msg::ObjectIKSorted sort_cost(::g1_interfaces::msg::ObjectIKSorted::_sort_cost_type arg)
  {
    msg_.sort_cost = std::move(arg);
    return std::move(msg_);
  }

private:
  ::g1_interfaces::msg::ObjectIKSorted msg_;
};

class Init_ObjectIKSorted_ik_target_comp
{
public:
  explicit Init_ObjectIKSorted_ik_target_comp(::g1_interfaces::msg::ObjectIKSorted & msg)
  : msg_(msg)
  {}
  Init_ObjectIKSorted_sort_cost ik_target_comp(::g1_interfaces::msg::ObjectIKSorted::_ik_target_comp_type arg)
  {
    msg_.ik_target_comp = std::move(arg);
    return Init_ObjectIKSorted_sort_cost(msg_);
  }

private:
  ::g1_interfaces::msg::ObjectIKSorted msg_;
};

class Init_ObjectIKSorted_ik_offset_comp
{
public:
  explicit Init_ObjectIKSorted_ik_offset_comp(::g1_interfaces::msg::ObjectIKSorted & msg)
  : msg_(msg)
  {}
  Init_ObjectIKSorted_ik_target_comp ik_offset_comp(::g1_interfaces::msg::ObjectIKSorted::_ik_offset_comp_type arg)
  {
    msg_.ik_offset_comp = std::move(arg);
    return Init_ObjectIKSorted_ik_target_comp(msg_);
  }

private:
  ::g1_interfaces::msg::ObjectIKSorted msg_;
};

class Init_ObjectIKSorted_q_target
{
public:
  explicit Init_ObjectIKSorted_q_target(::g1_interfaces::msg::ObjectIKSorted & msg)
  : msg_(msg)
  {}
  Init_ObjectIKSorted_ik_offset_comp q_target(::g1_interfaces::msg::ObjectIKSorted::_q_target_type arg)
  {
    msg_.q_target = std::move(arg);
    return Init_ObjectIKSorted_ik_offset_comp(msg_);
  }

private:
  ::g1_interfaces::msg::ObjectIKSorted msg_;
};

class Init_ObjectIKSorted_q_offset
{
public:
  explicit Init_ObjectIKSorted_q_offset(::g1_interfaces::msg::ObjectIKSorted & msg)
  : msg_(msg)
  {}
  Init_ObjectIKSorted_q_target q_offset(::g1_interfaces::msg::ObjectIKSorted::_q_offset_type arg)
  {
    msg_.q_offset = std::move(arg);
    return Init_ObjectIKSorted_q_target(msg_);
  }

private:
  ::g1_interfaces::msg::ObjectIKSorted msg_;
};

class Init_ObjectIKSorted_place_total_cost
{
public:
  explicit Init_ObjectIKSorted_place_total_cost(::g1_interfaces::msg::ObjectIKSorted & msg)
  : msg_(msg)
  {}
  Init_ObjectIKSorted_q_offset place_total_cost(::g1_interfaces::msg::ObjectIKSorted::_place_total_cost_type arg)
  {
    msg_.place_total_cost = std::move(arg);
    return Init_ObjectIKSorted_q_offset(msg_);
  }

private:
  ::g1_interfaces::msg::ObjectIKSorted msg_;
};

class Init_ObjectIKSorted_ik_place_offset_comp
{
public:
  explicit Init_ObjectIKSorted_ik_place_offset_comp(::g1_interfaces::msg::ObjectIKSorted & msg)
  : msg_(msg)
  {}
  Init_ObjectIKSorted_place_total_cost ik_place_offset_comp(::g1_interfaces::msg::ObjectIKSorted::_ik_place_offset_comp_type arg)
  {
    msg_.ik_place_offset_comp = std::move(arg);
    return Init_ObjectIKSorted_place_total_cost(msg_);
  }

private:
  ::g1_interfaces::msg::ObjectIKSorted msg_;
};

class Init_ObjectIKSorted_ik_place_target_comp
{
public:
  explicit Init_ObjectIKSorted_ik_place_target_comp(::g1_interfaces::msg::ObjectIKSorted & msg)
  : msg_(msg)
  {}
  Init_ObjectIKSorted_ik_place_offset_comp ik_place_target_comp(::g1_interfaces::msg::ObjectIKSorted::_ik_place_target_comp_type arg)
  {
    msg_.ik_place_target_comp = std::move(arg);
    return Init_ObjectIKSorted_ik_place_offset_comp(msg_);
  }

private:
  ::g1_interfaces::msg::ObjectIKSorted msg_;
};

class Init_ObjectIKSorted_q_place_offset
{
public:
  explicit Init_ObjectIKSorted_q_place_offset(::g1_interfaces::msg::ObjectIKSorted & msg)
  : msg_(msg)
  {}
  Init_ObjectIKSorted_ik_place_target_comp q_place_offset(::g1_interfaces::msg::ObjectIKSorted::_q_place_offset_type arg)
  {
    msg_.q_place_offset = std::move(arg);
    return Init_ObjectIKSorted_ik_place_target_comp(msg_);
  }

private:
  ::g1_interfaces::msg::ObjectIKSorted msg_;
};

class Init_ObjectIKSorted_q_place_target
{
public:
  explicit Init_ObjectIKSorted_q_place_target(::g1_interfaces::msg::ObjectIKSorted & msg)
  : msg_(msg)
  {}
  Init_ObjectIKSorted_q_place_offset q_place_target(::g1_interfaces::msg::ObjectIKSorted::_q_place_target_type arg)
  {
    msg_.q_place_target = std::move(arg);
    return Init_ObjectIKSorted_q_place_offset(msg_);
  }

private:
  ::g1_interfaces::msg::ObjectIKSorted msg_;
};

class Init_ObjectIKSorted_place_offset_variant
{
public:
  explicit Init_ObjectIKSorted_place_offset_variant(::g1_interfaces::msg::ObjectIKSorted & msg)
  : msg_(msg)
  {}
  Init_ObjectIKSorted_q_place_target place_offset_variant(::g1_interfaces::msg::ObjectIKSorted::_place_offset_variant_type arg)
  {
    msg_.place_offset_variant = std::move(arg);
    return Init_ObjectIKSorted_q_place_target(msg_);
  }

private:
  ::g1_interfaces::msg::ObjectIKSorted msg_;
};

class Init_ObjectIKSorted_place_target_variant
{
public:
  explicit Init_ObjectIKSorted_place_target_variant(::g1_interfaces::msg::ObjectIKSorted & msg)
  : msg_(msg)
  {}
  Init_ObjectIKSorted_place_offset_variant place_target_variant(::g1_interfaces::msg::ObjectIKSorted::_place_target_variant_type arg)
  {
    msg_.place_target_variant = std::move(arg);
    return Init_ObjectIKSorted_place_offset_variant(msg_);
  }

private:
  ::g1_interfaces::msg::ObjectIKSorted msg_;
};

class Init_ObjectIKSorted_grasp_total_cost
{
public:
  explicit Init_ObjectIKSorted_grasp_total_cost(::g1_interfaces::msg::ObjectIKSorted & msg)
  : msg_(msg)
  {}
  Init_ObjectIKSorted_place_target_variant grasp_total_cost(::g1_interfaces::msg::ObjectIKSorted::_grasp_total_cost_type arg)
  {
    msg_.grasp_total_cost = std::move(arg);
    return Init_ObjectIKSorted_place_target_variant(msg_);
  }

private:
  ::g1_interfaces::msg::ObjectIKSorted msg_;
};

class Init_ObjectIKSorted_ik_grasp_offset_comp
{
public:
  explicit Init_ObjectIKSorted_ik_grasp_offset_comp(::g1_interfaces::msg::ObjectIKSorted & msg)
  : msg_(msg)
  {}
  Init_ObjectIKSorted_grasp_total_cost ik_grasp_offset_comp(::g1_interfaces::msg::ObjectIKSorted::_ik_grasp_offset_comp_type arg)
  {
    msg_.ik_grasp_offset_comp = std::move(arg);
    return Init_ObjectIKSorted_grasp_total_cost(msg_);
  }

private:
  ::g1_interfaces::msg::ObjectIKSorted msg_;
};

class Init_ObjectIKSorted_ik_grasp_target_comp
{
public:
  explicit Init_ObjectIKSorted_ik_grasp_target_comp(::g1_interfaces::msg::ObjectIKSorted & msg)
  : msg_(msg)
  {}
  Init_ObjectIKSorted_ik_grasp_offset_comp ik_grasp_target_comp(::g1_interfaces::msg::ObjectIKSorted::_ik_grasp_target_comp_type arg)
  {
    msg_.ik_grasp_target_comp = std::move(arg);
    return Init_ObjectIKSorted_ik_grasp_offset_comp(msg_);
  }

private:
  ::g1_interfaces::msg::ObjectIKSorted msg_;
};

class Init_ObjectIKSorted_q_grasp_offset
{
public:
  explicit Init_ObjectIKSorted_q_grasp_offset(::g1_interfaces::msg::ObjectIKSorted & msg)
  : msg_(msg)
  {}
  Init_ObjectIKSorted_ik_grasp_target_comp q_grasp_offset(::g1_interfaces::msg::ObjectIKSorted::_q_grasp_offset_type arg)
  {
    msg_.q_grasp_offset = std::move(arg);
    return Init_ObjectIKSorted_ik_grasp_target_comp(msg_);
  }

private:
  ::g1_interfaces::msg::ObjectIKSorted msg_;
};

class Init_ObjectIKSorted_q_grasp_target
{
public:
  explicit Init_ObjectIKSorted_q_grasp_target(::g1_interfaces::msg::ObjectIKSorted & msg)
  : msg_(msg)
  {}
  Init_ObjectIKSorted_q_grasp_offset q_grasp_target(::g1_interfaces::msg::ObjectIKSorted::_q_grasp_target_type arg)
  {
    msg_.q_grasp_target = std::move(arg);
    return Init_ObjectIKSorted_q_grasp_offset(msg_);
  }

private:
  ::g1_interfaces::msg::ObjectIKSorted msg_;
};

class Init_ObjectIKSorted_grasp_offset_variant
{
public:
  explicit Init_ObjectIKSorted_grasp_offset_variant(::g1_interfaces::msg::ObjectIKSorted & msg)
  : msg_(msg)
  {}
  Init_ObjectIKSorted_q_grasp_target grasp_offset_variant(::g1_interfaces::msg::ObjectIKSorted::_grasp_offset_variant_type arg)
  {
    msg_.grasp_offset_variant = std::move(arg);
    return Init_ObjectIKSorted_q_grasp_target(msg_);
  }

private:
  ::g1_interfaces::msg::ObjectIKSorted msg_;
};

class Init_ObjectIKSorted_grasp_target_variant
{
public:
  explicit Init_ObjectIKSorted_grasp_target_variant(::g1_interfaces::msg::ObjectIKSorted & msg)
  : msg_(msg)
  {}
  Init_ObjectIKSorted_grasp_offset_variant grasp_target_variant(::g1_interfaces::msg::ObjectIKSorted::_grasp_target_variant_type arg)
  {
    msg_.grasp_target_variant = std::move(arg);
    return Init_ObjectIKSorted_grasp_offset_variant(msg_);
  }

private:
  ::g1_interfaces::msg::ObjectIKSorted msg_;
};

class Init_ObjectIKSorted_q_sol_id
{
public:
  explicit Init_ObjectIKSorted_q_sol_id(::g1_interfaces::msg::ObjectIKSorted & msg)
  : msg_(msg)
  {}
  Init_ObjectIKSorted_grasp_target_variant q_sol_id(::g1_interfaces::msg::ObjectIKSorted::_q_sol_id_type arg)
  {
    msg_.q_sol_id = std::move(arg);
    return Init_ObjectIKSorted_grasp_target_variant(msg_);
  }

private:
  ::g1_interfaces::msg::ObjectIKSorted msg_;
};

class Init_ObjectIKSorted_action_comp
{
public:
  explicit Init_ObjectIKSorted_action_comp(::g1_interfaces::msg::ObjectIKSorted & msg)
  : msg_(msg)
  {}
  Init_ObjectIKSorted_q_sol_id action_comp(::g1_interfaces::msg::ObjectIKSorted::_action_comp_type arg)
  {
    msg_.action_comp = std::move(arg);
    return Init_ObjectIKSorted_q_sol_id(msg_);
  }

private:
  ::g1_interfaces::msg::ObjectIKSorted msg_;
};

class Init_ObjectIKSorted_action_info
{
public:
  explicit Init_ObjectIKSorted_action_info(::g1_interfaces::msg::ObjectIKSorted & msg)
  : msg_(msg)
  {}
  Init_ObjectIKSorted_action_comp action_info(::g1_interfaces::msg::ObjectIKSorted::_action_info_type arg)
  {
    msg_.action_info = std::move(arg);
    return Init_ObjectIKSorted_action_comp(msg_);
  }

private:
  ::g1_interfaces::msg::ObjectIKSorted msg_;
};

class Init_ObjectIKSorted_object_info
{
public:
  explicit Init_ObjectIKSorted_object_info(::g1_interfaces::msg::ObjectIKSorted & msg)
  : msg_(msg)
  {}
  Init_ObjectIKSorted_action_info object_info(::g1_interfaces::msg::ObjectIKSorted::_object_info_type arg)
  {
    msg_.object_info = std::move(arg);
    return Init_ObjectIKSorted_action_info(msg_);
  }

private:
  ::g1_interfaces::msg::ObjectIKSorted msg_;
};

class Init_ObjectIKSorted_ik_success
{
public:
  Init_ObjectIKSorted_ik_success()
  : msg_(::rosidl_runtime_cpp::MessageInitialization::SKIP)
  {}
  Init_ObjectIKSorted_object_info ik_success(::g1_interfaces::msg::ObjectIKSorted::_ik_success_type arg)
  {
    msg_.ik_success = std::move(arg);
    return Init_ObjectIKSorted_object_info(msg_);
  }

private:
  ::g1_interfaces::msg::ObjectIKSorted msg_;
};

}  // namespace builder

}  // namespace msg

template<typename MessageType>
auto build();

template<>
inline
auto build<::g1_interfaces::msg::ObjectIKSorted>()
{
  return g1_interfaces::msg::builder::Init_ObjectIKSorted_ik_success();
}

}  // namespace g1_interfaces

#endif  // G1_INTERFACES__MSG__DETAIL__OBJECT_IK_SORTED__BUILDER_HPP_
