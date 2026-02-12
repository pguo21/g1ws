// generated from rosidl_generator_cpp/resource/idl__builder.hpp.em
// with input from g1_interfaces:msg/PlaceTarget.idl
// generated code does not contain a copyright notice

#ifndef G1_INTERFACES__MSG__DETAIL__PLACE_TARGET__BUILDER_HPP_
#define G1_INTERFACES__MSG__DETAIL__PLACE_TARGET__BUILDER_HPP_

#include <algorithm>
#include <utility>

#include "g1_interfaces/msg/detail/place_target__struct.hpp"
#include "rosidl_runtime_cpp/message_initialization.hpp"


namespace g1_interfaces
{

namespace msg
{

namespace builder
{

class Init_PlaceTarget_place_pose
{
public:
  explicit Init_PlaceTarget_place_pose(::g1_interfaces::msg::PlaceTarget & msg)
  : msg_(msg)
  {}
  ::g1_interfaces::msg::PlaceTarget place_pose(::g1_interfaces::msg::PlaceTarget::_place_pose_type arg)
  {
    msg_.place_pose = std::move(arg);
    return std::move(msg_);
  }

private:
  ::g1_interfaces::msg::PlaceTarget msg_;
};

class Init_PlaceTarget_object_info
{
public:
  explicit Init_PlaceTarget_object_info(::g1_interfaces::msg::PlaceTarget & msg)
  : msg_(msg)
  {}
  Init_PlaceTarget_place_pose object_info(::g1_interfaces::msg::PlaceTarget::_object_info_type arg)
  {
    msg_.object_info = std::move(arg);
    return Init_PlaceTarget_place_pose(msg_);
  }

private:
  ::g1_interfaces::msg::PlaceTarget msg_;
};

class Init_PlaceTarget_header
{
public:
  Init_PlaceTarget_header()
  : msg_(::rosidl_runtime_cpp::MessageInitialization::SKIP)
  {}
  Init_PlaceTarget_object_info header(::g1_interfaces::msg::PlaceTarget::_header_type arg)
  {
    msg_.header = std::move(arg);
    return Init_PlaceTarget_object_info(msg_);
  }

private:
  ::g1_interfaces::msg::PlaceTarget msg_;
};

}  // namespace builder

}  // namespace msg

template<typename MessageType>
auto build();

template<>
inline
auto build<::g1_interfaces::msg::PlaceTarget>()
{
  return g1_interfaces::msg::builder::Init_PlaceTarget_header();
}

}  // namespace g1_interfaces

#endif  // G1_INTERFACES__MSG__DETAIL__PLACE_TARGET__BUILDER_HPP_
