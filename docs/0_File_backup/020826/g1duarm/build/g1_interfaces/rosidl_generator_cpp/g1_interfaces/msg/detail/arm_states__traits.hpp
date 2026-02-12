// generated from rosidl_generator_cpp/resource/idl__traits.hpp.em
// with input from g1_interfaces:msg/ArmStates.idl
// generated code does not contain a copyright notice

#ifndef G1_INTERFACES__MSG__DETAIL__ARM_STATES__TRAITS_HPP_
#define G1_INTERFACES__MSG__DETAIL__ARM_STATES__TRAITS_HPP_

#include <stdint.h>

#include <sstream>
#include <string>
#include <type_traits>

#include "g1_interfaces/msg/detail/arm_states__struct.hpp"
#include "rosidl_runtime_cpp/traits.hpp"

// Include directives for member types
// Member 'header'
#include "std_msgs/msg/detail/header__traits.hpp"
// Member 'arm_status'
#include "g1_interfaces/msg/detail/arm_status__traits.hpp"

namespace g1_interfaces
{

namespace msg
{

inline void to_flow_style_yaml(
  const ArmStates & msg,
  std::ostream & out)
{
  out << "{";
  // member: header
  {
    out << "header: ";
    to_flow_style_yaml(msg.header, out);
    out << ", ";
  }

  // member: arm_model
  {
    out << "arm_model: ";
    rosidl_generator_traits::value_to_yaml(msg.arm_model, out);
    out << ", ";
  }

  // member: arm_status
  {
    out << "arm_status: ";
    to_flow_style_yaml(msg.arm_status, out);
  }
  out << "}";
}  // NOLINT(readability/fn_size)

inline void to_block_style_yaml(
  const ArmStates & msg,
  std::ostream & out, size_t indentation = 0)
{
  // member: header
  {
    if (indentation > 0) {
      out << std::string(indentation, ' ');
    }
    out << "header:\n";
    to_block_style_yaml(msg.header, out, indentation + 2);
  }

  // member: arm_model
  {
    if (indentation > 0) {
      out << std::string(indentation, ' ');
    }
    out << "arm_model: ";
    rosidl_generator_traits::value_to_yaml(msg.arm_model, out);
    out << "\n";
  }

  // member: arm_status
  {
    if (indentation > 0) {
      out << std::string(indentation, ' ');
    }
    out << "arm_status:\n";
    to_block_style_yaml(msg.arm_status, out, indentation + 2);
  }
}  // NOLINT(readability/fn_size)

inline std::string to_yaml(const ArmStates & msg, bool use_flow_style = false)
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
  const g1_interfaces::msg::ArmStates & msg,
  std::ostream & out, size_t indentation = 0)
{
  g1_interfaces::msg::to_block_style_yaml(msg, out, indentation);
}

[[deprecated("use g1_interfaces::msg::to_yaml() instead")]]
inline std::string to_yaml(const g1_interfaces::msg::ArmStates & msg)
{
  return g1_interfaces::msg::to_yaml(msg);
}

template<>
inline const char * data_type<g1_interfaces::msg::ArmStates>()
{
  return "g1_interfaces::msg::ArmStates";
}

template<>
inline const char * name<g1_interfaces::msg::ArmStates>()
{
  return "g1_interfaces/msg/ArmStates";
}

template<>
struct has_fixed_size<g1_interfaces::msg::ArmStates>
  : std::integral_constant<bool, false> {};

template<>
struct has_bounded_size<g1_interfaces::msg::ArmStates>
  : std::integral_constant<bool, false> {};

template<>
struct is_message<g1_interfaces::msg::ArmStates>
  : std::true_type {};

}  // namespace rosidl_generator_traits

#endif  // G1_INTERFACES__MSG__DETAIL__ARM_STATES__TRAITS_HPP_
