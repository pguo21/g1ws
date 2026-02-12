// generated from rosidl_generator_cpp/resource/idl__traits.hpp.em
// with input from g1_interfaces:msg/ActionInfo.idl
// generated code does not contain a copyright notice

#ifndef G1_INTERFACES__MSG__DETAIL__ACTION_INFO__TRAITS_HPP_
#define G1_INTERFACES__MSG__DETAIL__ACTION_INFO__TRAITS_HPP_

#include <stdint.h>

#include <sstream>
#include <string>
#include <type_traits>

#include "g1_interfaces/msg/detail/action_info__struct.hpp"
#include "rosidl_runtime_cpp/traits.hpp"

namespace g1_interfaces
{

namespace msg
{

inline void to_flow_style_yaml(
  const ActionInfo & msg,
  std::ostream & out)
{
  out << "{";
  // member: scene_id
  {
    out << "scene_id: ";
    rosidl_generator_traits::value_to_yaml(msg.scene_id, out);
    out << ", ";
  }

  // member: stage_id
  {
    out << "stage_id: ";
    rosidl_generator_traits::value_to_yaml(msg.stage_id, out);
    out << ", ";
  }

  // member: op_id
  {
    out << "op_id: ";
    rosidl_generator_traits::value_to_yaml(msg.op_id, out);
  }
  out << "}";
}  // NOLINT(readability/fn_size)

inline void to_block_style_yaml(
  const ActionInfo & msg,
  std::ostream & out, size_t indentation = 0)
{
  // member: scene_id
  {
    if (indentation > 0) {
      out << std::string(indentation, ' ');
    }
    out << "scene_id: ";
    rosidl_generator_traits::value_to_yaml(msg.scene_id, out);
    out << "\n";
  }

  // member: stage_id
  {
    if (indentation > 0) {
      out << std::string(indentation, ' ');
    }
    out << "stage_id: ";
    rosidl_generator_traits::value_to_yaml(msg.stage_id, out);
    out << "\n";
  }

  // member: op_id
  {
    if (indentation > 0) {
      out << std::string(indentation, ' ');
    }
    out << "op_id: ";
    rosidl_generator_traits::value_to_yaml(msg.op_id, out);
    out << "\n";
  }
}  // NOLINT(readability/fn_size)

inline std::string to_yaml(const ActionInfo & msg, bool use_flow_style = false)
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
  const g1_interfaces::msg::ActionInfo & msg,
  std::ostream & out, size_t indentation = 0)
{
  g1_interfaces::msg::to_block_style_yaml(msg, out, indentation);
}

[[deprecated("use g1_interfaces::msg::to_yaml() instead")]]
inline std::string to_yaml(const g1_interfaces::msg::ActionInfo & msg)
{
  return g1_interfaces::msg::to_yaml(msg);
}

template<>
inline const char * data_type<g1_interfaces::msg::ActionInfo>()
{
  return "g1_interfaces::msg::ActionInfo";
}

template<>
inline const char * name<g1_interfaces::msg::ActionInfo>()
{
  return "g1_interfaces/msg/ActionInfo";
}

template<>
struct has_fixed_size<g1_interfaces::msg::ActionInfo>
  : std::integral_constant<bool, true> {};

template<>
struct has_bounded_size<g1_interfaces::msg::ActionInfo>
  : std::integral_constant<bool, true> {};

template<>
struct is_message<g1_interfaces::msg::ActionInfo>
  : std::true_type {};

}  // namespace rosidl_generator_traits

#endif  // G1_INTERFACES__MSG__DETAIL__ACTION_INFO__TRAITS_HPP_
