// generated from rosidl_generator_cpp/resource/idl__builder.hpp.em
// with input from g1_interfaces:msg/GraspCOMP.idl
// generated code does not contain a copyright notice

#ifndef G1_INTERFACES__MSG__DETAIL__GRASP_COMP__BUILDER_HPP_
#define G1_INTERFACES__MSG__DETAIL__GRASP_COMP__BUILDER_HPP_

#include <algorithm>
#include <utility>

#include "g1_interfaces/msg/detail/grasp_comp__struct.hpp"
#include "rosidl_runtime_cpp/message_initialization.hpp"


namespace g1_interfaces
{

namespace msg
{

namespace builder
{

class Init_GraspCOMP_confidence
{
public:
  Init_GraspCOMP_confidence()
  : msg_(::rosidl_runtime_cpp::MessageInitialization::SKIP)
  {}
  ::g1_interfaces::msg::GraspCOMP confidence(::g1_interfaces::msg::GraspCOMP::_confidence_type arg)
  {
    msg_.confidence = std::move(arg);
    return std::move(msg_);
  }

private:
  ::g1_interfaces::msg::GraspCOMP msg_;
};

}  // namespace builder

}  // namespace msg

template<typename MessageType>
auto build();

template<>
inline
auto build<::g1_interfaces::msg::GraspCOMP>()
{
  return g1_interfaces::msg::builder::Init_GraspCOMP_confidence();
}

}  // namespace g1_interfaces

#endif  // G1_INTERFACES__MSG__DETAIL__GRASP_COMP__BUILDER_HPP_
