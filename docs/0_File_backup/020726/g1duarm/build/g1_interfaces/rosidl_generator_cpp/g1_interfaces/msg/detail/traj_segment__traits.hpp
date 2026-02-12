// generated from rosidl_generator_cpp/resource/idl__traits.hpp.em
// with input from g1_interfaces:msg/TrajSegment.idl
// generated code does not contain a copyright notice

#ifndef G1_INTERFACES__MSG__DETAIL__TRAJ_SEGMENT__TRAITS_HPP_
#define G1_INTERFACES__MSG__DETAIL__TRAJ_SEGMENT__TRAITS_HPP_

#include <stdint.h>

#include <sstream>
#include <string>
#include <type_traits>

#include "g1_interfaces/msg/detail/traj_segment__struct.hpp"
#include "rosidl_runtime_cpp/traits.hpp"

namespace g1_interfaces
{

namespace msg
{

inline void to_flow_style_yaml(
  const TrajSegment & msg,
  std::ostream & out)
{
  out << "{";
  // member: segment_type
  {
    out << "segment_type: ";
    rosidl_generator_traits::value_to_yaml(msg.segment_type, out);
    out << ", ";
  }

  // member: boundary_index
  {
    out << "boundary_index: ";
    rosidl_generator_traits::value_to_yaml(msg.boundary_index, out);
  }
  out << "}";
}  // NOLINT(readability/fn_size)

inline void to_block_style_yaml(
  const TrajSegment & msg,
  std::ostream & out, size_t indentation = 0)
{
  // member: segment_type
  {
    if (indentation > 0) {
      out << std::string(indentation, ' ');
    }
    out << "segment_type: ";
    rosidl_generator_traits::value_to_yaml(msg.segment_type, out);
    out << "\n";
  }

  // member: boundary_index
  {
    if (indentation > 0) {
      out << std::string(indentation, ' ');
    }
    out << "boundary_index: ";
    rosidl_generator_traits::value_to_yaml(msg.boundary_index, out);
    out << "\n";
  }
}  // NOLINT(readability/fn_size)

inline std::string to_yaml(const TrajSegment & msg, bool use_flow_style = false)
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
  const g1_interfaces::msg::TrajSegment & msg,
  std::ostream & out, size_t indentation = 0)
{
  g1_interfaces::msg::to_block_style_yaml(msg, out, indentation);
}

[[deprecated("use g1_interfaces::msg::to_yaml() instead")]]
inline std::string to_yaml(const g1_interfaces::msg::TrajSegment & msg)
{
  return g1_interfaces::msg::to_yaml(msg);
}

template<>
inline const char * data_type<g1_interfaces::msg::TrajSegment>()
{
  return "g1_interfaces::msg::TrajSegment";
}

template<>
inline const char * name<g1_interfaces::msg::TrajSegment>()
{
  return "g1_interfaces/msg/TrajSegment";
}

template<>
struct has_fixed_size<g1_interfaces::msg::TrajSegment>
  : std::integral_constant<bool, true> {};

template<>
struct has_bounded_size<g1_interfaces::msg::TrajSegment>
  : std::integral_constant<bool, true> {};

template<>
struct is_message<g1_interfaces::msg::TrajSegment>
  : std::true_type {};

}  // namespace rosidl_generator_traits

#endif  // G1_INTERFACES__MSG__DETAIL__TRAJ_SEGMENT__TRAITS_HPP_
