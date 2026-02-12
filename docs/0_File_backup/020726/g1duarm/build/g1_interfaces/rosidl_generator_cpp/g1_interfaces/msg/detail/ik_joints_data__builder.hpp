// generated from rosidl_generator_cpp/resource/idl__builder.hpp.em
// with input from g1_interfaces:msg/IKJointsData.idl
// generated code does not contain a copyright notice

#ifndef G1_INTERFACES__MSG__DETAIL__IK_JOINTS_DATA__BUILDER_HPP_
#define G1_INTERFACES__MSG__DETAIL__IK_JOINTS_DATA__BUILDER_HPP_

#include <algorithm>
#include <utility>

#include "g1_interfaces/msg/detail/ik_joints_data__struct.hpp"
#include "rosidl_runtime_cpp/message_initialization.hpp"


namespace g1_interfaces
{

namespace msg
{

namespace builder
{

class Init_IKJointsData_positions
{
public:
  explicit Init_IKJointsData_positions(::g1_interfaces::msg::IKJointsData & msg)
  : msg_(msg)
  {}
  ::g1_interfaces::msg::IKJointsData positions(::g1_interfaces::msg::IKJointsData::_positions_type arg)
  {
    msg_.positions = std::move(arg);
    return std::move(msg_);
  }

private:
  ::g1_interfaces::msg::IKJointsData msg_;
};

class Init_IKJointsData_joint_names
{
public:
  Init_IKJointsData_joint_names()
  : msg_(::rosidl_runtime_cpp::MessageInitialization::SKIP)
  {}
  Init_IKJointsData_positions joint_names(::g1_interfaces::msg::IKJointsData::_joint_names_type arg)
  {
    msg_.joint_names = std::move(arg);
    return Init_IKJointsData_positions(msg_);
  }

private:
  ::g1_interfaces::msg::IKJointsData msg_;
};

}  // namespace builder

}  // namespace msg

template<typename MessageType>
auto build();

template<>
inline
auto build<::g1_interfaces::msg::IKJointsData>()
{
  return g1_interfaces::msg::builder::Init_IKJointsData_joint_names();
}

}  // namespace g1_interfaces

#endif  // G1_INTERFACES__MSG__DETAIL__IK_JOINTS_DATA__BUILDER_HPP_
