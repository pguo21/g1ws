// generated from rosidl_generator_cpp/resource/idl__builder.hpp.em
// with input from g1_interfaces:msg/PlacePose.idl
// generated code does not contain a copyright notice

#ifndef G1_INTERFACES__MSG__DETAIL__PLACE_POSE__BUILDER_HPP_
#define G1_INTERFACES__MSG__DETAIL__PLACE_POSE__BUILDER_HPP_

#include <algorithm>
#include <utility>

#include "g1_interfaces/msg/detail/place_pose__struct.hpp"
#include "rosidl_runtime_cpp/message_initialization.hpp"


namespace g1_interfaces
{

namespace msg
{

namespace builder
{

class Init_PlacePose_place_comp
{
public:
  explicit Init_PlacePose_place_comp(::g1_interfaces::msg::PlacePose & msg)
  : msg_(msg)
  {}
  ::g1_interfaces::msg::PlacePose place_comp(::g1_interfaces::msg::PlacePose::_place_comp_type arg)
  {
    msg_.place_comp = std::move(arg);
    return std::move(msg_);
  }

private:
  ::g1_interfaces::msg::PlacePose msg_;
};

class Init_PlacePose_place_pose_stamped
{
public:
  Init_PlacePose_place_pose_stamped()
  : msg_(::rosidl_runtime_cpp::MessageInitialization::SKIP)
  {}
  Init_PlacePose_place_comp place_pose_stamped(::g1_interfaces::msg::PlacePose::_place_pose_stamped_type arg)
  {
    msg_.place_pose_stamped = std::move(arg);
    return Init_PlacePose_place_comp(msg_);
  }

private:
  ::g1_interfaces::msg::PlacePose msg_;
};

}  // namespace builder

}  // namespace msg

template<typename MessageType>
auto build();

template<>
inline
auto build<::g1_interfaces::msg::PlacePose>()
{
  return g1_interfaces::msg::builder::Init_PlacePose_place_pose_stamped();
}

}  // namespace g1_interfaces

#endif  // G1_INTERFACES__MSG__DETAIL__PLACE_POSE__BUILDER_HPP_
