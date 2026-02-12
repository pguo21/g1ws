// generated from rosidl_generator_cpp/resource/idl__traits.hpp.em
// with input from g1_interfaces:msg/PlanMsg.idl
// generated code does not contain a copyright notice

#ifndef G1_INTERFACES__MSG__DETAIL__PLAN_MSG__TRAITS_HPP_
#define G1_INTERFACES__MSG__DETAIL__PLAN_MSG__TRAITS_HPP_

#include <stdint.h>

#include <sstream>
#include <string>
#include <type_traits>

#include "g1_interfaces/msg/detail/plan_msg__struct.hpp"
#include "rosidl_runtime_cpp/traits.hpp"

// Include directives for member types
// Member 'object_info'
#include "g1_interfaces/msg/detail/object_info__traits.hpp"
// Member 'action_info'
#include "g1_interfaces/msg/detail/action_info__traits.hpp"
// Member 'action_comp'
#include "g1_interfaces/msg/detail/action_comp__traits.hpp"
// Member 'traj_comp'
#include "g1_interfaces/msg/detail/traj_comp__traits.hpp"

namespace g1_interfaces
{

namespace msg
{

inline void to_flow_style_yaml(
  const PlanMsg & msg,
  std::ostream & out)
{
  out << "{";
  // member: success
  {
    out << "success: ";
    rosidl_generator_traits::value_to_yaml(msg.success, out);
    out << ", ";
  }

  // member: err_code
  {
    out << "err_code: ";
    rosidl_generator_traits::value_to_yaml(msg.err_code, out);
    out << ", ";
  }

  // member: error_msg
  {
    out << "error_msg: ";
    rosidl_generator_traits::value_to_yaml(msg.error_msg, out);
    out << ", ";
  }

  // member: object_info
  {
    out << "object_info: ";
    to_flow_style_yaml(msg.object_info, out);
    out << ", ";
  }

  // member: action_info
  {
    out << "action_info: ";
    to_flow_style_yaml(msg.action_info, out);
    out << ", ";
  }

  // member: action_comp
  {
    out << "action_comp: ";
    to_flow_style_yaml(msg.action_comp, out);
    out << ", ";
  }

  // member: traj_id
  {
    out << "traj_id: ";
    rosidl_generator_traits::value_to_yaml(msg.traj_id, out);
    out << ", ";
  }

  // member: traj_comp
  {
    out << "traj_comp: ";
    to_flow_style_yaml(msg.traj_comp, out);
  }
  out << "}";
}  // NOLINT(readability/fn_size)

inline void to_block_style_yaml(
  const PlanMsg & msg,
  std::ostream & out, size_t indentation = 0)
{
  // member: success
  {
    if (indentation > 0) {
      out << std::string(indentation, ' ');
    }
    out << "success: ";
    rosidl_generator_traits::value_to_yaml(msg.success, out);
    out << "\n";
  }

  // member: err_code
  {
    if (indentation > 0) {
      out << std::string(indentation, ' ');
    }
    out << "err_code: ";
    rosidl_generator_traits::value_to_yaml(msg.err_code, out);
    out << "\n";
  }

  // member: error_msg
  {
    if (indentation > 0) {
      out << std::string(indentation, ' ');
    }
    out << "error_msg: ";
    rosidl_generator_traits::value_to_yaml(msg.error_msg, out);
    out << "\n";
  }

  // member: object_info
  {
    if (indentation > 0) {
      out << std::string(indentation, ' ');
    }
    out << "object_info:\n";
    to_block_style_yaml(msg.object_info, out, indentation + 2);
  }

  // member: action_info
  {
    if (indentation > 0) {
      out << std::string(indentation, ' ');
    }
    out << "action_info:\n";
    to_block_style_yaml(msg.action_info, out, indentation + 2);
  }

  // member: action_comp
  {
    if (indentation > 0) {
      out << std::string(indentation, ' ');
    }
    out << "action_comp:\n";
    to_block_style_yaml(msg.action_comp, out, indentation + 2);
  }

  // member: traj_id
  {
    if (indentation > 0) {
      out << std::string(indentation, ' ');
    }
    out << "traj_id: ";
    rosidl_generator_traits::value_to_yaml(msg.traj_id, out);
    out << "\n";
  }

  // member: traj_comp
  {
    if (indentation > 0) {
      out << std::string(indentation, ' ');
    }
    out << "traj_comp:\n";
    to_block_style_yaml(msg.traj_comp, out, indentation + 2);
  }
}  // NOLINT(readability/fn_size)

inline std::string to_yaml(const PlanMsg & msg, bool use_flow_style = false)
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
  const g1_interfaces::msg::PlanMsg & msg,
  std::ostream & out, size_t indentation = 0)
{
  g1_interfaces::msg::to_block_style_yaml(msg, out, indentation);
}

[[deprecated("use g1_interfaces::msg::to_yaml() instead")]]
inline std::string to_yaml(const g1_interfaces::msg::PlanMsg & msg)
{
  return g1_interfaces::msg::to_yaml(msg);
}

template<>
inline const char * data_type<g1_interfaces::msg::PlanMsg>()
{
  return "g1_interfaces::msg::PlanMsg";
}

template<>
inline const char * name<g1_interfaces::msg::PlanMsg>()
{
  return "g1_interfaces/msg/PlanMsg";
}

template<>
struct has_fixed_size<g1_interfaces::msg::PlanMsg>
  : std::integral_constant<bool, false> {};

template<>
struct has_bounded_size<g1_interfaces::msg::PlanMsg>
  : std::integral_constant<bool, false> {};

template<>
struct is_message<g1_interfaces::msg::PlanMsg>
  : std::true_type {};

}  // namespace rosidl_generator_traits

#endif  // G1_INTERFACES__MSG__DETAIL__PLAN_MSG__TRAITS_HPP_
