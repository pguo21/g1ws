// generated from rosidl_generator_cpp/resource/idl__traits.hpp.em
// with input from g1_interfaces:msg/PlacePose.idl
// generated code does not contain a copyright notice

#ifndef G1_INTERFACES__MSG__DETAIL__PLACE_POSE__TRAITS_HPP_
#define G1_INTERFACES__MSG__DETAIL__PLACE_POSE__TRAITS_HPP_

#include <stdint.h>

#include <sstream>
#include <string>
#include <type_traits>

#include "g1_interfaces/msg/detail/place_pose__struct.hpp"
#include "rosidl_runtime_cpp/traits.hpp"

// Include directives for member types
// Member 'place_pose_stamped'
#include "geometry_msgs/msg/detail/pose_stamped__traits.hpp"
// Member 'place_comp'
#include "g1_interfaces/msg/detail/place_comp__traits.hpp"

namespace g1_interfaces
{

namespace msg
{

inline void to_flow_style_yaml(
  const PlacePose & msg,
  std::ostream & out)
{
  out << "{";
  // member: place_pose_stamped
  {
    out << "place_pose_stamped: ";
    to_flow_style_yaml(msg.place_pose_stamped, out);
    out << ", ";
  }

  // member: place_comp
  {
    out << "place_comp: ";
    to_flow_style_yaml(msg.place_comp, out);
  }
  out << "}";
}  // NOLINT(readability/fn_size)

inline void to_block_style_yaml(
  const PlacePose & msg,
  std::ostream & out, size_t indentation = 0)
{
  // member: place_pose_stamped
  {
    if (indentation > 0) {
      out << std::string(indentation, ' ');
    }
    out << "place_pose_stamped:\n";
    to_block_style_yaml(msg.place_pose_stamped, out, indentation + 2);
  }

  // member: place_comp
  {
    if (indentation > 0) {
      out << std::string(indentation, ' ');
    }
    out << "place_comp:\n";
    to_block_style_yaml(msg.place_comp, out, indentation + 2);
  }
}  // NOLINT(readability/fn_size)

inline std::string to_yaml(const PlacePose & msg, bool use_flow_style = false)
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
  const g1_interfaces::msg::PlacePose & msg,
  std::ostream & out, size_t indentation = 0)
{
  g1_interfaces::msg::to_block_style_yaml(msg, out, indentation);
}

[[deprecated("use g1_interfaces::msg::to_yaml() instead")]]
inline std::string to_yaml(const g1_interfaces::msg::PlacePose & msg)
{
  return g1_interfaces::msg::to_yaml(msg);
}

template<>
inline const char * data_type<g1_interfaces::msg::PlacePose>()
{
  return "g1_interfaces::msg::PlacePose";
}

template<>
inline const char * name<g1_interfaces::msg::PlacePose>()
{
  return "g1_interfaces/msg/PlacePose";
}

template<>
struct has_fixed_size<g1_interfaces::msg::PlacePose>
  : std::integral_constant<bool, has_fixed_size<g1_interfaces::msg::PlaceCOMP>::value && has_fixed_size<geometry_msgs::msg::PoseStamped>::value> {};

template<>
struct has_bounded_size<g1_interfaces::msg::PlacePose>
  : std::integral_constant<bool, has_bounded_size<g1_interfaces::msg::PlaceCOMP>::value && has_bounded_size<geometry_msgs::msg::PoseStamped>::value> {};

template<>
struct is_message<g1_interfaces::msg::PlacePose>
  : std::true_type {};

}  // namespace rosidl_generator_traits

#endif  // G1_INTERFACES__MSG__DETAIL__PLACE_POSE__TRAITS_HPP_
