// generated from rosidl_generator_cpp/resource/idl__traits.hpp.em
// with input from g1_interfaces:msg/ExecuteMsg.idl
// generated code does not contain a copyright notice

#ifndef G1_INTERFACES__MSG__DETAIL__EXECUTE_MSG__TRAITS_HPP_
#define G1_INTERFACES__MSG__DETAIL__EXECUTE_MSG__TRAITS_HPP_

#include <stdint.h>

#include <sstream>
#include <string>
#include <type_traits>

#include "g1_interfaces/msg/detail/execute_msg__struct.hpp"
#include "rosidl_runtime_cpp/traits.hpp"

// Include directives for member types
// Member 'plan_info'
#include "g1_interfaces/msg/detail/plan_one_info__traits.hpp"

namespace g1_interfaces
{

namespace msg
{

inline void to_flow_style_yaml(
  const ExecuteMsg & msg,
  std::ostream & out)
{
  out << "{";
  // member: success
  {
    out << "success: ";
    rosidl_generator_traits::value_to_yaml(msg.success, out);
    out << ", ";
  }

  // member: plan_info
  {
    out << "plan_info: ";
    to_flow_style_yaml(msg.plan_info, out);
  }
  out << "}";
}  // NOLINT(readability/fn_size)

inline void to_block_style_yaml(
  const ExecuteMsg & msg,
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

  // member: plan_info
  {
    if (indentation > 0) {
      out << std::string(indentation, ' ');
    }
    out << "plan_info:\n";
    to_block_style_yaml(msg.plan_info, out, indentation + 2);
  }
}  // NOLINT(readability/fn_size)

inline std::string to_yaml(const ExecuteMsg & msg, bool use_flow_style = false)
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
  const g1_interfaces::msg::ExecuteMsg & msg,
  std::ostream & out, size_t indentation = 0)
{
  g1_interfaces::msg::to_block_style_yaml(msg, out, indentation);
}

[[deprecated("use g1_interfaces::msg::to_yaml() instead")]]
inline std::string to_yaml(const g1_interfaces::msg::ExecuteMsg & msg)
{
  return g1_interfaces::msg::to_yaml(msg);
}

template<>
inline const char * data_type<g1_interfaces::msg::ExecuteMsg>()
{
  return "g1_interfaces::msg::ExecuteMsg";
}

template<>
inline const char * name<g1_interfaces::msg::ExecuteMsg>()
{
  return "g1_interfaces/msg/ExecuteMsg";
}

template<>
struct has_fixed_size<g1_interfaces::msg::ExecuteMsg>
  : std::integral_constant<bool, has_fixed_size<g1_interfaces::msg::PlanOneInfo>::value> {};

template<>
struct has_bounded_size<g1_interfaces::msg::ExecuteMsg>
  : std::integral_constant<bool, has_bounded_size<g1_interfaces::msg::PlanOneInfo>::value> {};

template<>
struct is_message<g1_interfaces::msg::ExecuteMsg>
  : std::true_type {};

}  // namespace rosidl_generator_traits

#endif  // G1_INTERFACES__MSG__DETAIL__EXECUTE_MSG__TRAITS_HPP_
