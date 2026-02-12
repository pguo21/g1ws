// generated from rosidl_generator_cpp/resource/idl__builder.hpp.em
// with input from g1_interfaces:msg/InterfaceOutput.idl
// generated code does not contain a copyright notice

#ifndef G1_INTERFACES__MSG__DETAIL__INTERFACE_OUTPUT__BUILDER_HPP_
#define G1_INTERFACES__MSG__DETAIL__INTERFACE_OUTPUT__BUILDER_HPP_

#include <algorithm>
#include <utility>

#include "g1_interfaces/msg/detail/interface_output__struct.hpp"
#include "rosidl_runtime_cpp/message_initialization.hpp"


namespace g1_interfaces
{

namespace msg
{

namespace builder
{

class Init_InterfaceOutput_place_targets
{
public:
  explicit Init_InterfaceOutput_place_targets(::g1_interfaces::msg::InterfaceOutput & msg)
  : msg_(msg)
  {}
  ::g1_interfaces::msg::InterfaceOutput place_targets(::g1_interfaces::msg::InterfaceOutput::_place_targets_type arg)
  {
    msg_.place_targets = std::move(arg);
    return std::move(msg_);
  }

private:
  ::g1_interfaces::msg::InterfaceOutput msg_;
};

class Init_InterfaceOutput_grasp_targets
{
public:
  explicit Init_InterfaceOutput_grasp_targets(::g1_interfaces::msg::InterfaceOutput & msg)
  : msg_(msg)
  {}
  Init_InterfaceOutput_place_targets grasp_targets(::g1_interfaces::msg::InterfaceOutput::_grasp_targets_type arg)
  {
    msg_.grasp_targets = std::move(arg);
    return Init_InterfaceOutput_place_targets(msg_);
  }

private:
  ::g1_interfaces::msg::InterfaceOutput msg_;
};

class Init_InterfaceOutput_arm_num
{
public:
  explicit Init_InterfaceOutput_arm_num(::g1_interfaces::msg::InterfaceOutput & msg)
  : msg_(msg)
  {}
  Init_InterfaceOutput_grasp_targets arm_num(::g1_interfaces::msg::InterfaceOutput::_arm_num_type arg)
  {
    msg_.arm_num = std::move(arg);
    return Init_InterfaceOutput_grasp_targets(msg_);
  }

private:
  ::g1_interfaces::msg::InterfaceOutput msg_;
};

class Init_InterfaceOutput_task_type
{
public:
  explicit Init_InterfaceOutput_task_type(::g1_interfaces::msg::InterfaceOutput & msg)
  : msg_(msg)
  {}
  Init_InterfaceOutput_arm_num task_type(::g1_interfaces::msg::InterfaceOutput::_task_type_type arg)
  {
    msg_.task_type = std::move(arg);
    return Init_InterfaceOutput_arm_num(msg_);
  }

private:
  ::g1_interfaces::msg::InterfaceOutput msg_;
};

class Init_InterfaceOutput_scene_id
{
public:
  explicit Init_InterfaceOutput_scene_id(::g1_interfaces::msg::InterfaceOutput & msg)
  : msg_(msg)
  {}
  Init_InterfaceOutput_task_type scene_id(::g1_interfaces::msg::InterfaceOutput::_scene_id_type arg)
  {
    msg_.scene_id = std::move(arg);
    return Init_InterfaceOutput_task_type(msg_);
  }

private:
  ::g1_interfaces::msg::InterfaceOutput msg_;
};

class Init_InterfaceOutput_header
{
public:
  Init_InterfaceOutput_header()
  : msg_(::rosidl_runtime_cpp::MessageInitialization::SKIP)
  {}
  Init_InterfaceOutput_scene_id header(::g1_interfaces::msg::InterfaceOutput::_header_type arg)
  {
    msg_.header = std::move(arg);
    return Init_InterfaceOutput_scene_id(msg_);
  }

private:
  ::g1_interfaces::msg::InterfaceOutput msg_;
};

}  // namespace builder

}  // namespace msg

template<typename MessageType>
auto build();

template<>
inline
auto build<::g1_interfaces::msg::InterfaceOutput>()
{
  return g1_interfaces::msg::builder::Init_InterfaceOutput_header();
}

}  // namespace g1_interfaces

#endif  // G1_INTERFACES__MSG__DETAIL__INTERFACE_OUTPUT__BUILDER_HPP_
