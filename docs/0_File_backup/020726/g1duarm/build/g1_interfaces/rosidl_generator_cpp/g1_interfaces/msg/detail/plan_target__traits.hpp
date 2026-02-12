// generated from rosidl_generator_cpp/resource/idl__traits.hpp.em
// with input from g1_interfaces:msg/PlanTarget.idl
// generated code does not contain a copyright notice

#ifndef G1_INTERFACES__MSG__DETAIL__PLAN_TARGET__TRAITS_HPP_
#define G1_INTERFACES__MSG__DETAIL__PLAN_TARGET__TRAITS_HPP_

#include <stdint.h>

#include <sstream>
#include <string>
#include <type_traits>

#include "g1_interfaces/msg/detail/plan_target__struct.hpp"
#include "rosidl_runtime_cpp/traits.hpp"

// Include directives for member types
// Member 'object_info'
#include "g1_interfaces/msg/detail/object_info__traits.hpp"
// Member 'object_pose'
#include "geometry_msgs/msg/detail/pose_stamped__traits.hpp"

namespace g1_interfaces
{

namespace msg
{

inline void to_flow_style_yaml(
  const PlanTarget & msg,
  std::ostream & out)
{
  out << "{";
  // member: object_info
  {
    out << "object_info: ";
    to_flow_style_yaml(msg.object_info, out);
    out << ", ";
  }

  // member: object_pose
  {
    out << "object_pose: ";
    to_flow_style_yaml(msg.object_pose, out);
    out << ", ";
  }

  // member: pose_type
  {
    out << "pose_type: ";
    rosidl_generator_traits::value_to_yaml(msg.pose_type, out);
    out << ", ";
  }

  // member: action_type
  {
    out << "action_type: ";
    rosidl_generator_traits::value_to_yaml(msg.action_type, out);
    out << ", ";
  }

  // member: pose_variant
  {
    out << "pose_variant: ";
    rosidl_generator_traits::value_to_yaml(msg.pose_variant, out);
    out << ", ";
  }

  // member: arm
  {
    out << "arm: ";
    rosidl_generator_traits::value_to_yaml(msg.arm, out);
    out << ", ";
  }

  // member: h_offset_enable
  {
    out << "h_offset_enable: ";
    rosidl_generator_traits::value_to_yaml(msg.h_offset_enable, out);
    out << ", ";
  }

  // member: h_offset_distance
  {
    out << "h_offset_distance: ";
    rosidl_generator_traits::value_to_yaml(msg.h_offset_distance, out);
  }
  out << "}";
}  // NOLINT(readability/fn_size)

inline void to_block_style_yaml(
  const PlanTarget & msg,
  std::ostream & out, size_t indentation = 0)
{
  // member: object_info
  {
    if (indentation > 0) {
      out << std::string(indentation, ' ');
    }
    out << "object_info:\n";
    to_block_style_yaml(msg.object_info, out, indentation + 2);
  }

  // member: object_pose
  {
    if (indentation > 0) {
      out << std::string(indentation, ' ');
    }
    out << "object_pose:\n";
    to_block_style_yaml(msg.object_pose, out, indentation + 2);
  }

  // member: pose_type
  {
    if (indentation > 0) {
      out << std::string(indentation, ' ');
    }
    out << "pose_type: ";
    rosidl_generator_traits::value_to_yaml(msg.pose_type, out);
    out << "\n";
  }

  // member: action_type
  {
    if (indentation > 0) {
      out << std::string(indentation, ' ');
    }
    out << "action_type: ";
    rosidl_generator_traits::value_to_yaml(msg.action_type, out);
    out << "\n";
  }

  // member: pose_variant
  {
    if (indentation > 0) {
      out << std::string(indentation, ' ');
    }
    out << "pose_variant: ";
    rosidl_generator_traits::value_to_yaml(msg.pose_variant, out);
    out << "\n";
  }

  // member: arm
  {
    if (indentation > 0) {
      out << std::string(indentation, ' ');
    }
    out << "arm: ";
    rosidl_generator_traits::value_to_yaml(msg.arm, out);
    out << "\n";
  }

  // member: h_offset_enable
  {
    if (indentation > 0) {
      out << std::string(indentation, ' ');
    }
    out << "h_offset_enable: ";
    rosidl_generator_traits::value_to_yaml(msg.h_offset_enable, out);
    out << "\n";
  }

  // member: h_offset_distance
  {
    if (indentation > 0) {
      out << std::string(indentation, ' ');
    }
    out << "h_offset_distance: ";
    rosidl_generator_traits::value_to_yaml(msg.h_offset_distance, out);
    out << "\n";
  }
}  // NOLINT(readability/fn_size)

inline std::string to_yaml(const PlanTarget & msg, bool use_flow_style = false)
{
  std::ostringstream out;
  if (use_flow_style) {
    to_flow_style_yaml(msg, out);
  } else {
    to_block_style_yaml(msg, out);
  }
  return out.str();
}

}  // namespace msg

}  // namespace g1_interfaces

namespace rosidl_generator_traits
{

[[deprecated("use g1_interfaces::msg::to_block_style_yaml() instead")]]
inline void to_yaml(
  const g1_interfaces::msg::PlanTarget & msg,
  std::ostream & out, size_t indentation = 0)
{
  g1_interfaces::msg::to_block_style_yaml(msg, out, indentation);
}

[[deprecated("use g1_interfaces::msg::to_yaml() instead")]]
inline std::string to_yaml(const g1_interfaces::msg::PlanTarget & msg)
{
  return g1_interfaces::msg::to_yaml(msg);
}

template<>
inline const char * data_type<g1_interfaces::msg::PlanTarget>()
{
  return "g1_interfaces::msg::PlanTarget";
}

template<>
inline const char * name<g1_interfaces::msg::PlanTarget>()
{
  return "g1_interfaces/msg/PlanTarget";
}

template<>
struct has_fixed_size<g1_interfaces::msg::PlanTarget>
  : std::integral_constant<bool, false> {};

template<>
struct has_bounded_size<g1_interfaces::msg::PlanTarget>
  : std::integral_constant<bool, false> {};

template<>
struct is_message<g1_interfaces::msg::PlanTarget>
  : std::true_type {};

}  // namespace rosidl_generator_traits

#endif  // G1_INTERFACES__MSG__DETAIL__PLAN_TARGET__TRAITS_HPP_
