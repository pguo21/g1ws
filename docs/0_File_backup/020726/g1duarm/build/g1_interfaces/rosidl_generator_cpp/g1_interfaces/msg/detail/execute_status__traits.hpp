// generated from rosidl_generator_cpp/resource/idl__traits.hpp.em
// with input from g1_interfaces:msg/ExecuteStatus.idl
// generated code does not contain a copyright notice

#ifndef G1_INTERFACES__MSG__DETAIL__EXECUTE_STATUS__TRAITS_HPP_
#define G1_INTERFACES__MSG__DETAIL__EXECUTE_STATUS__TRAITS_HPP_

#include <stdint.h>

#include <sstream>
#include <string>
#include <type_traits>

#include "g1_interfaces/msg/detail/execute_status__struct.hpp"
#include "rosidl_runtime_cpp/traits.hpp"

// Include directives for member types
// Member 'object_info'
#include "g1_interfaces/msg/detail/object_info__traits.hpp"
// Member 'err'
#include "g1_interfaces/msg/detail/err_msg__traits.hpp"
// Member 'arm_states'
#include "g1_interfaces/msg/detail/arm_states__traits.hpp"

namespace g1_interfaces
{

namespace msg
{

inline void to_flow_style_yaml(
  const ExecuteStatus & msg,
  std::ostream & out)
{
  out << "{";
  // member: object_info
  {
    out << "object_info: ";
    to_flow_style_yaml(msg.object_info, out);
    out << ", ";
  }

  // member: time_use
  {
    out << "time_use: ";
    rosidl_generator_traits::value_to_yaml(msg.time_use, out);
    out << ", ";
  }

  // member: info
  {
    out << "info: ";
    rosidl_generator_traits::value_to_yaml(msg.info, out);
    out << ", ";
  }

  // member: current_phase
  {
    out << "current_phase: ";
    rosidl_generator_traits::value_to_yaml(msg.current_phase, out);
    out << ", ";
  }

  // member: success
  {
    out << "success: ";
    rosidl_generator_traits::value_to_yaml(msg.success, out);
    out << ", ";
  }

  // member: err
  {
    out << "err: ";
    to_flow_style_yaml(msg.err, out);
    out << ", ";
  }

  // member: arm_states
  {
    out << "arm_states: ";
    to_flow_style_yaml(msg.arm_states, out);
    out << ", ";
  }

  // member: retryable
  {
    out << "retryable: ";
    rosidl_generator_traits::value_to_yaml(msg.retryable, out);
  }
  out << "}";
}  // NOLINT(readability/fn_size)

inline void to_block_style_yaml(
  const ExecuteStatus & msg,
  std::ostream & out, size_t indentation = 0)
{
  // member: object_info
  {
    if (indentation > 0) {
      out << std::string(indentation, ' ');
    }
    out << "object_info:\n";
    to_block_style_yaml(msg.object_info, out, indentation + 2);
  }

  // member: time_use
  {
    if (indentation > 0) {
      out << std::string(indentation, ' ');
    }
    out << "time_use: ";
    rosidl_generator_traits::value_to_yaml(msg.time_use, out);
    out << "\n";
  }

  // member: info
  {
    if (indentation > 0) {
      out << std::string(indentation, ' ');
    }
    out << "info: ";
    rosidl_generator_traits::value_to_yaml(msg.info, out);
    out << "\n";
  }

  // member: current_phase
  {
    if (indentation > 0) {
      out << std::string(indentation, ' ');
    }
    out << "current_phase: ";
    rosidl_generator_traits::value_to_yaml(msg.current_phase, out);
    out << "\n";
  }

  // member: success
  {
    if (indentation > 0) {
      out << std::string(indentation, ' ');
    }
    out << "success: ";
    rosidl_generator_traits::value_to_yaml(msg.success, out);
    out << "\n";
  }

  // member: err
  {
    if (indentation > 0) {
      out << std::string(indentation, ' ');
    }
    out << "err:\n";
    to_block_style_yaml(msg.err, out, indentation + 2);
  }

  // member: arm_states
  {
    if (indentation > 0) {
      out << std::string(indentation, ' ');
    }
    out << "arm_states:\n";
    to_block_style_yaml(msg.arm_states, out, indentation + 2);
  }

  // member: retryable
  {
    if (indentation > 0) {
      out << std::string(indentation, ' ');
    }
    out << "retryable: ";
    rosidl_generator_traits::value_to_yaml(msg.retryable, out);
    out << "\n";
  }
}  // NOLINT(readability/fn_size)

inline std::string to_yaml(const ExecuteStatus & msg, bool use_flow_style = false)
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
  const g1_interfaces::msg::ExecuteStatus & msg,
  std::ostream & out, size_t indentation = 0)
{
  g1_interfaces::msg::to_block_style_yaml(msg, out, indentation);
}

[[deprecated("use g1_interfaces::msg::to_yaml() instead")]]
inline std::string to_yaml(const g1_interfaces::msg::ExecuteStatus & msg)
{
  return g1_interfaces::msg::to_yaml(msg);
}

template<>
inline const char * data_type<g1_interfaces::msg::ExecuteStatus>()
{
  return "g1_interfaces::msg::ExecuteStatus";
}

template<>
inline const char * name<g1_interfaces::msg::ExecuteStatus>()
{
  return "g1_interfaces/msg/ExecuteStatus";
}

template<>
struct has_fixed_size<g1_interfaces::msg::ExecuteStatus>
  : std::integral_constant<bool, false> {};

template<>
struct has_bounded_size<g1_interfaces::msg::ExecuteStatus>
  : std::integral_constant<bool, false> {};

template<>
struct is_message<g1_interfaces::msg::ExecuteStatus>
  : std::true_type {};

}  // namespace rosidl_generator_traits

#endif  // G1_INTERFACES__MSG__DETAIL__EXECUTE_STATUS__TRAITS_HPP_
