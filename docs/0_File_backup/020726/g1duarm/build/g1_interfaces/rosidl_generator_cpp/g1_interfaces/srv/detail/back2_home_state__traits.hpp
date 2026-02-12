// generated from rosidl_generator_cpp/resource/idl__traits.hpp.em
// with input from g1_interfaces:srv/Back2HomeState.idl
// generated code does not contain a copyright notice

#ifndef G1_INTERFACES__SRV__DETAIL__BACK2_HOME_STATE__TRAITS_HPP_
#define G1_INTERFACES__SRV__DETAIL__BACK2_HOME_STATE__TRAITS_HPP_

#include <stdint.h>

#include <sstream>
#include <string>
#include <type_traits>

#include "g1_interfaces/srv/detail/back2_home_state__struct.hpp"
#include "rosidl_runtime_cpp/traits.hpp"

namespace g1_interfaces
{

namespace srv
{

inline void to_flow_style_yaml(
  const Back2HomeState_Request & msg,
  std::ostream & out)
{
  (void)msg;
  out << "null";
}  // NOLINT(readability/fn_size)

inline void to_block_style_yaml(
  const Back2HomeState_Request & msg,
  std::ostream & out, size_t indentation = 0)
{
  (void)msg;
  (void)indentation;
  out << "null\n";
}  // NOLINT(readability/fn_size)

inline std::string to_yaml(const Back2HomeState_Request & msg, bool use_flow_style = false)
{
  std::ostringstream out;
  if (use_flow_style) {
    to_flow_style_yaml(msg, out);
  } else {
    to_block_style_yaml(msg, out);
  }
  return out.str();
}

}  // namespace srv

}  // namespace g1_interfaces

namespace rosidl_generator_traits
{

[[deprecated("use g1_interfaces::srv::to_block_style_yaml() instead")]]
inline void to_yaml(
  const g1_interfaces::srv::Back2HomeState_Request & msg,
  std::ostream & out, size_t indentation = 0)
{
  g1_interfaces::srv::to_block_style_yaml(msg, out, indentation);
}

[[deprecated("use g1_interfaces::srv::to_yaml() instead")]]
inline std::string to_yaml(const g1_interfaces::srv::Back2HomeState_Request & msg)
{
  return g1_interfaces::srv::to_yaml(msg);
}

template<>
inline const char * data_type<g1_interfaces::srv::Back2HomeState_Request>()
{
  return "g1_interfaces::srv::Back2HomeState_Request";
}

template<>
inline const char * name<g1_interfaces::srv::Back2HomeState_Request>()
{
  return "g1_interfaces/srv/Back2HomeState_Request";
}

template<>
struct has_fixed_size<g1_interfaces::srv::Back2HomeState_Request>
  : std::integral_constant<bool, true> {};

template<>
struct has_bounded_size<g1_interfaces::srv::Back2HomeState_Request>
  : std::integral_constant<bool, true> {};

template<>
struct is_message<g1_interfaces::srv::Back2HomeState_Request>
  : std::true_type {};

}  // namespace rosidl_generator_traits

namespace g1_interfaces
{

namespace srv
{

inline void to_flow_style_yaml(
  const Back2HomeState_Response & msg,
  std::ostream & out)
{
  out << "{";
  // member: success
  {
    out << "success: ";
    rosidl_generator_traits::value_to_yaml(msg.success, out);
    out << ", ";
  }

  // member: message
  {
    out << "message: ";
    rosidl_generator_traits::value_to_yaml(msg.message, out);
  }
  out << "}";
}  // NOLINT(readability/fn_size)

inline void to_block_style_yaml(
  const Back2HomeState_Response & msg,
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

  // member: message
  {
    if (indentation > 0) {
      out << std::string(indentation, ' ');
    }
    out << "message: ";
    rosidl_generator_traits::value_to_yaml(msg.message, out);
    out << "\n";
  }
}  // NOLINT(readability/fn_size)

inline std::string to_yaml(const Back2HomeState_Response & msg, bool use_flow_style = false)
{
  std::ostringstream out;
  if (use_flow_style) {
    to_flow_style_yaml(msg, out);
  } else {
    to_block_style_yaml(msg, out);
  }
  return out.str();
}

}  // namespace srv

}  // namespace g1_interfaces

namespace rosidl_generator_traits
{

[[deprecated("use g1_interfaces::srv::to_block_style_yaml() instead")]]
inline void to_yaml(
  const g1_interfaces::srv::Back2HomeState_Response & msg,
  std::ostream & out, size_t indentation = 0)
{
  g1_interfaces::srv::to_block_style_yaml(msg, out, indentation);
}

[[deprecated("use g1_interfaces::srv::to_yaml() instead")]]
inline std::string to_yaml(const g1_interfaces::srv::Back2HomeState_Response & msg)
{
  return g1_interfaces::srv::to_yaml(msg);
}

template<>
inline const char * data_type<g1_interfaces::srv::Back2HomeState_Response>()
{
  return "g1_interfaces::srv::Back2HomeState_Response";
}

template<>
inline const char * name<g1_interfaces::srv::Back2HomeState_Response>()
{
  return "g1_interfaces/srv/Back2HomeState_Response";
}

template<>
struct has_fixed_size<g1_interfaces::srv::Back2HomeState_Response>
  : std::integral_constant<bool, false> {};

template<>
struct has_bounded_size<g1_interfaces::srv::Back2HomeState_Response>
  : std::integral_constant<bool, false> {};

template<>
struct is_message<g1_interfaces::srv::Back2HomeState_Response>
  : std::true_type {};

}  // namespace rosidl_generator_traits

namespace rosidl_generator_traits
{

template<>
inline const char * data_type<g1_interfaces::srv::Back2HomeState>()
{
  return "g1_interfaces::srv::Back2HomeState";
}

template<>
inline const char * name<g1_interfaces::srv::Back2HomeState>()
{
  return "g1_interfaces/srv/Back2HomeState";
}

template<>
struct has_fixed_size<g1_interfaces::srv::Back2HomeState>
  : std::integral_constant<
    bool,
    has_fixed_size<g1_interfaces::srv::Back2HomeState_Request>::value &&
    has_fixed_size<g1_interfaces::srv::Back2HomeState_Response>::value
  >
{
};

template<>
struct has_bounded_size<g1_interfaces::srv::Back2HomeState>
  : std::integral_constant<
    bool,
    has_bounded_size<g1_interfaces::srv::Back2HomeState_Request>::value &&
    has_bounded_size<g1_interfaces::srv::Back2HomeState_Response>::value
  >
{
};

template<>
struct is_service<g1_interfaces::srv::Back2HomeState>
  : std::true_type
{
};

template<>
struct is_service_request<g1_interfaces::srv::Back2HomeState_Request>
  : std::true_type
{
};

template<>
struct is_service_response<g1_interfaces::srv::Back2HomeState_Response>
  : std::true_type
{
};

}  // namespace rosidl_generator_traits

#endif  // G1_INTERFACES__SRV__DETAIL__BACK2_HOME_STATE__TRAITS_HPP_
