// generated from rosidl_generator_cpp/resource/idl__builder.hpp.em
// with input from g1_interfaces:msg/TrajSegment.idl
// generated code does not contain a copyright notice

#ifndef G1_INTERFACES__MSG__DETAIL__TRAJ_SEGMENT__BUILDER_HPP_
#define G1_INTERFACES__MSG__DETAIL__TRAJ_SEGMENT__BUILDER_HPP_

#include <algorithm>
#include <utility>

#include "g1_interfaces/msg/detail/traj_segment__struct.hpp"
#include "rosidl_runtime_cpp/message_initialization.hpp"


namespace g1_interfaces
{

namespace msg
{

namespace builder
{

class Init_TrajSegment_boundary_index
{
public:
  explicit Init_TrajSegment_boundary_index(::g1_interfaces::msg::TrajSegment & msg)
  : msg_(msg)
  {}
  ::g1_interfaces::msg::TrajSegment boundary_index(::g1_interfaces::msg::TrajSegment::_boundary_index_type arg)
  {
    msg_.boundary_index = std::move(arg);
    return std::move(msg_);
  }

private:
  ::g1_interfaces::msg::TrajSegment msg_;
};

class Init_TrajSegment_segment_type
{
public:
  Init_TrajSegment_segment_type()
  : msg_(::rosidl_runtime_cpp::MessageInitialization::SKIP)
  {}
  Init_TrajSegment_boundary_index segment_type(::g1_interfaces::msg::TrajSegment::_segment_type_type arg)
  {
    msg_.segment_type = std::move(arg);
    return Init_TrajSegment_boundary_index(msg_);
  }

private:
  ::g1_interfaces::msg::TrajSegment msg_;
};

}  // namespace builder

}  // namespace msg

template<typename MessageType>
auto build();

template<>
inline
auto build<::g1_interfaces::msg::TrajSegment>()
{
  return g1_interfaces::msg::builder::Init_TrajSegment_segment_type();
}

}  // namespace g1_interfaces

#endif  // G1_INTERFACES__MSG__DETAIL__TRAJ_SEGMENT__BUILDER_HPP_
