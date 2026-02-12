// generated from rosidl_generator_cpp/resource/idl__traits.hpp.em
// with input from g1_interfaces:msg/PlanTargets.idl
// generated code does not contain a copyright notice

#ifndef G1_INTERFACES__MSG__DETAIL__PLAN_TARGETS__TRAITS_HPP_
#define G1_INTERFACES__MSG__DETAIL__PLAN_TARGETS__TRAITS_HPP_

#include <stdint.h>

#include <sstream>
#include <string>
#include <type_traits>

#include "g1_interfaces/msg/detail/plan_targets__struct.hpp"
#include "rosidl_runtime_cpp/traits.hpp"

// Include directives for member types
// Member 'action_comp'
#include "g1_interfaces/msg/detail/action_comp__traits.hpp"
// Member 'targets'
#include "g1_interfaces/msg/detail/plan_target__traits.hpp"

namespace g1_interfaces
{

namespace msg
{

inline void to_flow_style_yaml(
  const PlanTargets & msg,
  std::ostream & out)
{
  out << "{";
  // member: action_type
  {
    out << "action_type: ";
    rosidl_generator_traits::value_to_yaml(msg.action_type, out);
    out << ", ";
  }

  // member: arm
  {
    out << "arm: ";
    rosidl_generator_traits::value_to_yaml(msg.arm, out);
    out << ", ";
  }

  // member: action_comp
  {
    out << "action_comp: ";
    to_flow_style_yaml(msg.action_comp, out);
    out << ", ";
  }

  // member: targets
  {
    if (msg.targets.size() == 0) {
      out << "targets: []";
    } else {
      out << "targets: [";
      size_t pending_items = msg.targets.size();
      for (auto item : msg.targets) {
        to_flow_style_yaml(item, out);
        if (--pending_items > 0) {
          out << ", ";
        }
      }
      out << "]";
    }
  }
  out << "}";
}  // NOLINT(readability/fn_size)

inline void to_block_style_yaml(
  const PlanTargets & msg,
  std::ostream & out, size_t indentation = 0)
{
  // member: action_type
  {
    if (indentation > 0) {
      out << std::string(indentation, ' ');
    }
    out << "action_type: ";
    rosidl_generator_traits::value_to_yaml(msg.action_type, out);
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

  // member: action_comp
  {
    if (indentation > 0) {
      out << std::string(indentation, ' ');
    }
    out << "action_comp:\n";
    to_block_style_yaml(msg.action_comp, out, indentation + 2);
  }

  // member: targets
  {
    if (indentation > 0) {
      out << std::string(indentation, ' ');
    }
    if (msg.targets.size() == 0) {
      out << "targets: []\n";
    } else {
      out << "targets:\n";
      for (auto item : msg.targets) {
        if (indentation > 0) {
          out << std::string(indentation, ' ');
        }
        out << "-\n";
        to_block_style_yaml(item, out, indentation + 2);
      }
    }
  }
}  // NOLINT(readability/fn_size)

inline std::string to_yaml(const PlanTargets & msg, bool use_flow_style = false)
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
  const g1_interfaces::msg::PlanTargets & msg,
  std::ostream & out, size_t indentation = 0)
{
  g1_interfaces::msg::to_block_style_yaml(msg, out, indentation);
}

[[deprecated("use g1_interfaces::msg::to_yaml() instead")]]
inline std::string to_yaml(const g1_interfaces::msg::PlanTargets & msg)
{
  return g1_interfaces::msg::to_yaml(msg);
}

template<>
inline const char * data_type<g1_interfaces::msg::PlanTargets>()
{
  return "g1_interfaces::msg::PlanTargets";
}

template<>
inline const char * name<g1_interfaces::msg::PlanTargets>()
{
  return "g1_interfaces/msg/PlanTargets";
}

template<>
struct has_fixed_size<g1_interfaces::msg::PlanTargets>
  : std::integral_constant<bool, false> {};

template<>
struct has_bounded_size<g1_interfaces::msg::PlanTargets>
  : std::integral_constant<bool, false> {};

template<>
struct is_message<g1_interfaces::msg::PlanTargets>
  : std::true_type {};

}  // namespace rosidl_generator_traits

#endif  // G1_INTERFACES__MSG__DETAIL__PLAN_TARGETS__TRAITS_HPP_
