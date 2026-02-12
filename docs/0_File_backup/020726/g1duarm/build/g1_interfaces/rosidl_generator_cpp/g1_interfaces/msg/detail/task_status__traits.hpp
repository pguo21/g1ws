// generated from rosidl_generator_cpp/resource/idl__traits.hpp.em
// with input from g1_interfaces:msg/TaskStatus.idl
// generated code does not contain a copyright notice

#ifndef G1_INTERFACES__MSG__DETAIL__TASK_STATUS__TRAITS_HPP_
#define G1_INTERFACES__MSG__DETAIL__TASK_STATUS__TRAITS_HPP_

#include <stdint.h>

#include <sstream>
#include <string>
#include <type_traits>

#include "g1_interfaces/msg/detail/task_status__struct.hpp"
#include "rosidl_runtime_cpp/traits.hpp"

namespace g1_interfaces
{

namespace msg
{

inline void to_flow_style_yaml(
  const TaskStatus & msg,
  std::ostream & out)
{
  out << "{";
  // member: process_time
  {
    out << "process_time: ";
    rosidl_generator_traits::value_to_yaml(msg.process_time, out);
    out << ", ";
  }

  // member: object_completed
  {
    out << "object_completed: ";
    rosidl_generator_traits::value_to_yaml(msg.object_completed, out);
    out << ", ";
  }

  // member: objects_total
  {
    out << "objects_total: ";
    rosidl_generator_traits::value_to_yaml(msg.objects_total, out);
    out << ", ";
  }

  // member: status_msg
  {
    out << "status_msg: ";
    rosidl_generator_traits::value_to_yaml(msg.status_msg, out);
  }
  out << "}";
}  // NOLINT(readability/fn_size)

inline void to_block_style_yaml(
  const TaskStatus & msg,
  std::ostream & out, size_t indentation = 0)
{
  // member: process_time
  {
    if (indentation > 0) {
      out << std::string(indentation, ' ');
    }
    out << "process_time: ";
    rosidl_generator_traits::value_to_yaml(msg.process_time, out);
    out << "\n";
  }

  // member: object_completed
  {
    if (indentation > 0) {
      out << std::string(indentation, ' ');
    }
    out << "object_completed: ";
    rosidl_generator_traits::value_to_yaml(msg.object_completed, out);
    out << "\n";
  }

  // member: objects_total
  {
    if (indentation > 0) {
      out << std::string(indentation, ' ');
    }
    out << "objects_total: ";
    rosidl_generator_traits::value_to_yaml(msg.objects_total, out);
    out << "\n";
  }

  // member: status_msg
  {
    if (indentation > 0) {
      out << std::string(indentation, ' ');
    }
    out << "status_msg: ";
    rosidl_generator_traits::value_to_yaml(msg.status_msg, out);
    out << "\n";
  }
}  // NOLINT(readability/fn_size)

inline std::string to_yaml(const TaskStatus & msg, bool use_flow_style = false)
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
  const g1_interfaces::msg::TaskStatus & msg,
  std::ostream & out, size_t indentation = 0)
{
  g1_interfaces::msg::to_block_style_yaml(msg, out, indentation);
}

[[deprecated("use g1_interfaces::msg::to_yaml() instead")]]
inline std::string to_yaml(const g1_interfaces::msg::TaskStatus & msg)
{
  return g1_interfaces::msg::to_yaml(msg);
}

template<>
inline const char * data_type<g1_interfaces::msg::TaskStatus>()
{
  return "g1_interfaces::msg::TaskStatus";
}

template<>
inline const char * name<g1_interfaces::msg::TaskStatus>()
{
  return "g1_interfaces/msg/TaskStatus";
}

template<>
struct has_fixed_size<g1_interfaces::msg::TaskStatus>
  : std::integral_constant<bool, false> {};

template<>
struct has_bounded_size<g1_interfaces::msg::TaskStatus>
  : std::integral_constant<bool, false> {};

template<>
struct is_message<g1_interfaces::msg::TaskStatus>
  : std::true_type {};

}  // namespace rosidl_generator_traits

#endif  // G1_INTERFACES__MSG__DETAIL__TASK_STATUS__TRAITS_HPP_
