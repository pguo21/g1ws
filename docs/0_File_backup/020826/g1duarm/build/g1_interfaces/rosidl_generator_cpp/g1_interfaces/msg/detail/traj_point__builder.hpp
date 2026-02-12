// generated from rosidl_generator_cpp/resource/idl__builder.hpp.em
// with input from g1_interfaces:msg/TrajPoint.idl
// generated code does not contain a copyright notice

#ifndef G1_INTERFACES__MSG__DETAIL__TRAJ_POINT__BUILDER_HPP_
#define G1_INTERFACES__MSG__DETAIL__TRAJ_POINT__BUILDER_HPP_

#include <algorithm>
#include <utility>

#include "g1_interfaces/msg/detail/traj_point__struct.hpp"
#include "rosidl_runtime_cpp/message_initialization.hpp"


namespace g1_interfaces
{

namespace msg
{

namespace builder
{

class Init_TrajPoint_time_from_start
{
public:
  explicit Init_TrajPoint_time_from_start(::g1_interfaces::msg::TrajPoint & msg)
  : msg_(msg)
  {}
  ::g1_interfaces::msg::TrajPoint time_from_start(::g1_interfaces::msg::TrajPoint::_time_from_start_type arg)
  {
    msg_.time_from_start = std::move(arg);
    return std::move(msg_);
  }

private:
  ::g1_interfaces::msg::TrajPoint msg_;
};

class Init_TrajPoint_accelerations
{
public:
  explicit Init_TrajPoint_accelerations(::g1_interfaces::msg::TrajPoint & msg)
  : msg_(msg)
  {}
  Init_TrajPoint_time_from_start accelerations(::g1_interfaces::msg::TrajPoint::_accelerations_type arg)
  {
    msg_.accelerations = std::move(arg);
    return Init_TrajPoint_time_from_start(msg_);
  }

private:
  ::g1_interfaces::msg::TrajPoint msg_;
};

class Init_TrajPoint_velocities
{
public:
  explicit Init_TrajPoint_velocities(::g1_interfaces::msg::TrajPoint & msg)
  : msg_(msg)
  {}
  Init_TrajPoint_accelerations velocities(::g1_interfaces::msg::TrajPoint::_velocities_type arg)
  {
    msg_.velocities = std::move(arg);
    return Init_TrajPoint_accelerations(msg_);
  }

private:
  ::g1_interfaces::msg::TrajPoint msg_;
};

class Init_TrajPoint_positions
{
public:
  Init_TrajPoint_positions()
  : msg_(::rosidl_runtime_cpp::MessageInitialization::SKIP)
  {}
  Init_TrajPoint_velocities positions(::g1_interfaces::msg::TrajPoint::_positions_type arg)
  {
    msg_.positions = std::move(arg);
    return Init_TrajPoint_velocities(msg_);
  }

private:
  ::g1_interfaces::msg::TrajPoint msg_;
};

}  // namespace builder

}  // namespace msg

template<typename MessageType>
auto build();

template<>
inline
auto build<::g1_interfaces::msg::TrajPoint>()
{
  return g1_interfaces::msg::builder::Init_TrajPoint_positions();
}

}  // namespace g1_interfaces

#endif  // G1_INTERFACES__MSG__DETAIL__TRAJ_POINT__BUILDER_HPP_
