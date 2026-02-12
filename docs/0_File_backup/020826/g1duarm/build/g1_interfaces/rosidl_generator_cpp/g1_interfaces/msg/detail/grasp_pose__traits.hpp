// generated from rosidl_generator_cpp/resource/idl__traits.hpp.em
// with input from g1_interfaces:msg/GraspPose.idl
// generated code does not contain a copyright notice

#ifndef G1_INTERFACES__MSG__DETAIL__GRASP_POSE__TRAITS_HPP_
#define G1_INTERFACES__MSG__DETAIL__GRASP_POSE__TRAITS_HPP_

#include <stdint.h>

#include <sstream>
#include <string>
#include <type_traits>

#include "g1_interfaces/msg/detail/grasp_pose__struct.hpp"
#include "rosidl_runtime_cpp/traits.hpp"

// Include directives for member types
// Member 'grasp_pose_stamped'
#include "geometry_msgs/msg/detail/pose_stamped__traits.hpp"
// Member 'grasp_comp'
#include "g1_interfaces/msg/detail/grasp_comp__traits.hpp"

namespace g1_interfaces
{

namespace msg
{

inline void to_flow_style_yaml(
  const GraspPose & msg,
  std::ostream & out)
{
  out << "{";
  // member: grasp_pose_stamped
  {
    out << "grasp_pose_stamped: ";
    to_flow_style_yaml(msg.grasp_pose_stamped, out);
    out << ", ";
  }

  // member: grasp_comp
  {
    out << "grasp_comp: ";
    to_flow_style_yaml(msg.grasp_comp, out);
  }
  out << "}";
}  // NOLINT(readability/fn_size)

inline void to_block_style_yaml(
  const GraspPose & msg,
  std::ostream & out, size_t indentation = 0)
{
  // member: grasp_pose_stamped
  {
    if (indentation > 0) {
      out << std::string(indentation, ' ');
    }
    out << "grasp_pose_stamped:\n";
    to_block_style_yaml(msg.grasp_pose_stamped, out, indentation + 2);
  }

  // member: grasp_comp
  {
    if (indentation > 0) {
      out << std::string(indentation, ' ');
    }
    out << "grasp_comp:\n";
    to_block_style_yaml(msg.grasp_comp, out, indentation + 2);
  }
}  // NOLINT(readability/fn_size)

inline std::string to_yaml(const GraspPose & msg, bool use_flow_style = false)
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
  const g1_interfaces::msg::GraspPose & msg,
  std::ostream & out, size_t indentation = 0)
{
  g1_interfaces::msg::to_block_style_yaml(msg, out, indentation);
}

[[deprecated("use g1_interfaces::msg::to_yaml() instead")]]
inline std::string to_yaml(const g1_interfaces::msg::GraspPose & msg)
{
  return g1_interfaces::msg::to_yaml(msg);
}

template<>
inline const char * data_type<g1_interfaces::msg::GraspPose>()
{
  return "g1_interfaces::msg::GraspPose";
}

template<>
inline const char * name<g1_interfaces::msg::GraspPose>()
{
  return "g1_interfaces/msg/GraspPose";
}

template<>
struct has_fixed_size<g1_interfaces::msg::GraspPose>
  : std::integral_constant<bool, has_fixed_size<g1_interfaces::msg::GraspCOMP>::value && has_fixed_size<geometry_msgs::msg::PoseStamped>::value> {};

template<>
struct has_bounded_size<g1_interfaces::msg::GraspPose>
  : std::integral_constant<bool, has_bounded_size<g1_interfaces::msg::GraspCOMP>::value && has_bounded_size<geometry_msgs::msg::PoseStamped>::value> {};

template<>
struct is_message<g1_interfaces::msg::GraspPose>
  : std::true_type {};

}  // namespace rosidl_generator_traits

#endif  // G1_INTERFACES__MSG__DETAIL__GRASP_POSE__TRAITS_HPP_
