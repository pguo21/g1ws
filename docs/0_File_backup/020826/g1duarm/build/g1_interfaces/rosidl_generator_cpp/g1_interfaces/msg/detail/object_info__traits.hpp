// generated from rosidl_generator_cpp/resource/idl__traits.hpp.em
// with input from g1_interfaces:msg/ObjectInfo.idl
// generated code does not contain a copyright notice

#ifndef G1_INTERFACES__MSG__DETAIL__OBJECT_INFO__TRAITS_HPP_
#define G1_INTERFACES__MSG__DETAIL__OBJECT_INFO__TRAITS_HPP_

#include <stdint.h>

#include <sstream>
#include <string>
#include <type_traits>

#include "g1_interfaces/msg/detail/object_info__struct.hpp"
#include "rosidl_runtime_cpp/traits.hpp"

// Include directives for member types
// Member 'object_class'
#include "g1_interfaces/msg/detail/object_class__traits.hpp"

namespace g1_interfaces
{

namespace msg
{

inline void to_flow_style_yaml(
  const ObjectInfo & msg,
  std::ostream & out)
{
  out << "{";
  // member: object_id
  {
    out << "object_id: ";
    rosidl_generator_traits::value_to_yaml(msg.object_id, out);
    out << ", ";
  }

  // member: object_class
  {
    out << "object_class: ";
    to_flow_style_yaml(msg.object_class, out);
  }
  out << "}";
}  // NOLINT(readability/fn_size)

inline void to_block_style_yaml(
  const ObjectInfo & msg,
  std::ostream & out, size_t indentation = 0)
{
  // member: object_id
  {
    if (indentation > 0) {
      out << std::string(indentation, ' ');
    }
    out << "object_id: ";
    rosidl_generator_traits::value_to_yaml(msg.object_id, out);
    out << "\n";
  }

  // member: object_class
  {
    if (indentation > 0) {
      out << std::string(indentation, ' ');
    }
    out << "object_class:\n";
    to_block_style_yaml(msg.object_class, out, indentation + 2);
  }
}  // NOLINT(readability/fn_size)

inline std::string to_yaml(const ObjectInfo & msg, bool use_flow_style = false)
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
  const g1_interfaces::msg::ObjectInfo & msg,
  std::ostream & out, size_t indentation = 0)
{
  g1_interfaces::msg::to_block_style_yaml(msg, out, indentation);
}

[[deprecated("use g1_interfaces::msg::to_yaml() instead")]]
inline std::string to_yaml(const g1_interfaces::msg::ObjectInfo & msg)
{
  return g1_interfaces::msg::to_yaml(msg);
}

template<>
inline const char * data_type<g1_interfaces::msg::ObjectInfo>()
{
  return "g1_interfaces::msg::ObjectInfo";
}

template<>
inline const char * name<g1_interfaces::msg::ObjectInfo>()
{
  return "g1_interfaces/msg/ObjectInfo";
}

template<>
struct has_fixed_size<g1_interfaces::msg::ObjectInfo>
  : std::integral_constant<bool, has_fixed_size<g1_interfaces::msg::ObjectClass>::value> {};

template<>
struct has_bounded_size<g1_interfaces::msg::ObjectInfo>
  : std::integral_constant<bool, has_bounded_size<g1_interfaces::msg::ObjectClass>::value> {};

template<>
struct is_message<g1_interfaces::msg::ObjectInfo>
  : std::true_type {};

}  // namespace rosidl_generator_traits

#endif  // G1_INTERFACES__MSG__DETAIL__OBJECT_INFO__TRAITS_HPP_
