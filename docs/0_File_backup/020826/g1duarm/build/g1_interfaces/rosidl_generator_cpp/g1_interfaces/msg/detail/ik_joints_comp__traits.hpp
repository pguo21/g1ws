// generated from rosidl_generator_cpp/resource/idl__traits.hpp.em
// with input from g1_interfaces:msg/IKJointsComp.idl
// generated code does not contain a copyright notice

#ifndef G1_INTERFACES__MSG__DETAIL__IK_JOINTS_COMP__TRAITS_HPP_
#define G1_INTERFACES__MSG__DETAIL__IK_JOINTS_COMP__TRAITS_HPP_

#include <stdint.h>

#include <sstream>
#include <string>
#include <type_traits>

#include "g1_interfaces/msg/detail/ik_joints_comp__struct.hpp"
#include "rosidl_runtime_cpp/traits.hpp"

// Include directives for member types
// Member 'action_comp'
#include "g1_interfaces/msg/detail/action_comp__traits.hpp"

namespace g1_interfaces
{

namespace msg
{

inline void to_flow_style_yaml(
  const IKJointsComp & msg,
  std::ostream & out)
{
  out << "{";
  // member: cost_displ
  {
    out << "cost_displ: ";
    rosidl_generator_traits::value_to_yaml(msg.cost_displ, out);
    out << ", ";
  }

  // member: cost_limit
  {
    out << "cost_limit: ";
    rosidl_generator_traits::value_to_yaml(msg.cost_limit, out);
    out << ", ";
  }

  // member: cost_manip
  {
    out << "cost_manip: ";
    rosidl_generator_traits::value_to_yaml(msg.cost_manip, out);
    out << ", ";
  }

  // member: cost_flip
  {
    out << "cost_flip: ";
    rosidl_generator_traits::value_to_yaml(msg.cost_flip, out);
    out << ", ";
  }

  // member: cost_total
  {
    out << "cost_total: ";
    rosidl_generator_traits::value_to_yaml(msg.cost_total, out);
    out << ", ";
  }

  // member: action_comp
  {
    out << "action_comp: ";
    to_flow_style_yaml(msg.action_comp, out);
  }
  out << "}";
}  // NOLINT(readability/fn_size)

inline void to_block_style_yaml(
  const IKJointsComp & msg,
  std::ostream & out, size_t indentation = 0)
{
  // member: cost_displ
  {
    if (indentation > 0) {
      out << std::string(indentation, ' ');
    }
    out << "cost_displ: ";
    rosidl_generator_traits::value_to_yaml(msg.cost_displ, out);
    out << "\n";
  }

  // member: cost_limit
  {
    if (indentation > 0) {
      out << std::string(indentation, ' ');
    }
    out << "cost_limit: ";
    rosidl_generator_traits::value_to_yaml(msg.cost_limit, out);
    out << "\n";
  }

  // member: cost_manip
  {
    if (indentation > 0) {
      out << std::string(indentation, ' ');
    }
    out << "cost_manip: ";
    rosidl_generator_traits::value_to_yaml(msg.cost_manip, out);
    out << "\n";
  }

  // member: cost_flip
  {
    if (indentation > 0) {
      out << std::string(indentation, ' ');
    }
    out << "cost_flip: ";
    rosidl_generator_traits::value_to_yaml(msg.cost_flip, out);
    out << "\n";
  }

  // member: cost_total
  {
    if (indentation > 0) {
      out << std::string(indentation, ' ');
    }
    out << "cost_total: ";
    rosidl_generator_traits::value_to_yaml(msg.cost_total, out);
    out << "\n";
  }

  // member: action_comp
  {
    if (indentation > 0) {
      out << std::string(indentation, ' ');
    }
    out << "action_comp:\n";
    to_block_style_yaml(msg.action_comp, out, indentation + 2);
  }
}  // NOLINT(readability/fn_size)

inline std::string to_yaml(const IKJointsComp & msg, bool use_flow_style = false)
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
  const g1_interfaces::msg::IKJointsComp & msg,
  std::ostream & out, size_t indentation = 0)
{
  g1_interfaces::msg::to_block_style_yaml(msg, out, indentation);
}

[[deprecated("use g1_interfaces::msg::to_yaml() instead")]]
inline std::string to_yaml(const g1_interfaces::msg::IKJointsComp & msg)
{
  return g1_interfaces::msg::to_yaml(msg);
}

template<>
inline const char * data_type<g1_interfaces::msg::IKJointsComp>()
{
  return "g1_interfaces::msg::IKJointsComp";
}

template<>
inline const char * name<g1_interfaces::msg::IKJointsComp>()
{
  return "g1_interfaces/msg/IKJointsComp";
}

template<>
struct has_fixed_size<g1_interfaces::msg::IKJointsComp>
  : std::integral_constant<bool, has_fixed_size<g1_interfaces::msg::ActionComp>::value> {};

template<>
struct has_bounded_size<g1_interfaces::msg::IKJointsComp>
  : std::integral_constant<bool, has_bounded_size<g1_interfaces::msg::ActionComp>::value> {};

template<>
struct is_message<g1_interfaces::msg::IKJointsComp>
  : std::true_type {};

}  // namespace rosidl_generator_traits

#endif  // G1_INTERFACES__MSG__DETAIL__IK_JOINTS_COMP__TRAITS_HPP_
