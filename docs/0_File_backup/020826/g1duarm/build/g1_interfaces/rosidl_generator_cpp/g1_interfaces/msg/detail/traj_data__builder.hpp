// generated from rosidl_generator_cpp/resource/idl__builder.hpp.em
// with input from g1_interfaces:msg/TrajData.idl
// generated code does not contain a copyright notice

#ifndef G1_INTERFACES__MSG__DETAIL__TRAJ_DATA__BUILDER_HPP_
#define G1_INTERFACES__MSG__DETAIL__TRAJ_DATA__BUILDER_HPP_

#include <algorithm>
#include <utility>

#include "g1_interfaces/msg/detail/traj_data__struct.hpp"
#include "rosidl_runtime_cpp/message_initialization.hpp"


namespace g1_interfaces
{

namespace msg
{

namespace builder
{

class Init_TrajData_points
{
public:
  explicit Init_TrajData_points(::g1_interfaces::msg::TrajData & msg)
  : msg_(msg)
  {}
  ::g1_interfaces::msg::TrajData points(::g1_interfaces::msg::TrajData::_points_type arg)
  {
    msg_.points = std::move(arg);
    return std::move(msg_);
  }

private:
  ::g1_interfaces::msg::TrajData msg_;
};

class Init_TrajData_q_traj_end
{
public:
  explicit Init_TrajData_q_traj_end(::g1_interfaces::msg::TrajData & msg)
  : msg_(msg)
  {}
  Init_TrajData_points q_traj_end(::g1_interfaces::msg::TrajData::_q_traj_end_type arg)
  {
    msg_.q_traj_end = std::move(arg);
    return Init_TrajData_points(msg_);
  }

private:
  ::g1_interfaces::msg::TrajData msg_;
};

class Init_TrajData_q_traj_start
{
public:
  explicit Init_TrajData_q_traj_start(::g1_interfaces::msg::TrajData & msg)
  : msg_(msg)
  {}
  Init_TrajData_q_traj_end q_traj_start(::g1_interfaces::msg::TrajData::_q_traj_start_type arg)
  {
    msg_.q_traj_start = std::move(arg);
    return Init_TrajData_q_traj_end(msg_);
  }

private:
  ::g1_interfaces::msg::TrajData msg_;
};

class Init_TrajData_joint_names
{
public:
  Init_TrajData_joint_names()
  : msg_(::rosidl_runtime_cpp::MessageInitialization::SKIP)
  {}
  Init_TrajData_q_traj_start joint_names(::g1_interfaces::msg::TrajData::_joint_names_type arg)
  {
    msg_.joint_names = std::move(arg);
    return Init_TrajData_q_traj_start(msg_);
  }

private:
  ::g1_interfaces::msg::TrajData msg_;
};

}  // namespace builder

}  // namespace msg

template<typename MessageType>
auto build();

template<>
inline
auto build<::g1_interfaces::msg::TrajData>()
{
  return g1_interfaces::msg::builder::Init_TrajData_joint_names();
}

}  // namespace g1_interfaces

#endif  // G1_INTERFACES__MSG__DETAIL__TRAJ_DATA__BUILDER_HPP_
