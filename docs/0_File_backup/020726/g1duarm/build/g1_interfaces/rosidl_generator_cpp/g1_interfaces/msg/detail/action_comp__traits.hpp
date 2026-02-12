// generated from rosidl_generator_cpp/resource/idl__traits.hpp.em
// with input from g1_interfaces:msg/ActionComp.idl
// generated code does not contain a copyright notice

#ifndef G1_INTERFACES__MSG__DETAIL__ACTION_COMP__TRAITS_HPP_
#define G1_INTERFACES__MSG__DETAIL__ACTION_COMP__TRAITS_HPP_

#include <stdint.h>

#include <sstream>
#include <string>
#include <type_traits>

#include "g1_interfaces/msg/detail/action_comp__struct.hpp"
#include "rosidl_runtime_cpp/traits.hpp"

namespace g1_interfaces
{

namespace msg
{

inline void to_flow_style_yaml(
  const ActionComp & msg,
  std::ostream & out)
{
  out << "{";
  // member: type
  {
    out << "type: ";
    rosidl_generator_traits::value_to_yaml(msg.type, out);
    out << ", ";
  }

  // member: stage
  {
    out << "stage: ";
    rosidl_generator_traits::value_to_yaml(msg.stage, out);
    out << ", ";
  }

  // member: arm
  {
    out << "arm: ";
    rosidl_generator_traits::value_to_yaml(msg.arm, out);
  }
  out << "}";
}  // NOLINT(readability/fn_size)

inline void to_block_style_yaml(
  const ActionComp & msg,
  std::ostream & out, size_t indentation = 0)
{
  // member: type
  {
    if (indentation > 0) {
      out << std::string(indentation, ' ');
    }
    out << "type: ";
    rosidl_generator_traits::value_to_yaml(msg.type, out);
    out << "\n";
  }

  // member: stage
  {
    if (indentation > 0) {
      out << std::string(indentation, ' ');
    }
    out << "stage: ";
    rosidl_generator_traits::value_to_yaml(msg.stage, out);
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
}  // NOLINT(readability/fn_size)

inline std::string to_yaml(const ActionComp & msg, bool use_flow_style = false)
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
  const g1_interfaces::msg::ActionComp & msg,
  std::ostream & out, size_t indentation = 0)
{
  g1_interfaces::msg::to_block_style_yaml(msg, out, indentation);
}

[[deprecated("use g1_interfaces::msg::to_yaml() instead")]]
inline std::string to_yaml(const g1_interfaces::msg::ActionComp & msg)
{
  return g1_interfaces::msg::to_yaml(msg);
}

template<>
inline const char * data_type<g1_interfaces::msg::ActionComp>()
{
  return "g1_interfaces::msg::ActionComp";
}

template<>
inline const char * name<g1_interfaces::msg::ActionComp>()
{
  return "g1_interfaces/msg/ActionComp";
}

template<>
struct has_fixed_size<g1_interfaces::msg::ActionComp>
  : std::integral_constant<bool, false> {};

template<>
struct has_bounded_size<g1_interfaces::msg::ActionComp>
  : std::integral_constant<bool, false> {};

template<>
struct is_message<g1_interfaces::msg::ActionComp>
  : std::true_type {};

}  // namespace rosidl_generator_traits

#endif  // G1_INTERFACES__MSG__DETAIL__ACTION_COMP__TRAITS_HPP_
