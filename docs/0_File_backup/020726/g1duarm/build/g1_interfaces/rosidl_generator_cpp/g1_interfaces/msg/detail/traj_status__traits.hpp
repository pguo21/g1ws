// generated from rosidl_generator_cpp/resource/idl__traits.hpp.em
// with input from g1_interfaces:msg/TrajStatus.idl
// generated code does not contain a copyright notice

#ifndef G1_INTERFACES__MSG__DETAIL__TRAJ_STATUS__TRAITS_HPP_
#define G1_INTERFACES__MSG__DETAIL__TRAJ_STATUS__TRAITS_HPP_

#include <stdint.h>

#include <sstream>
#include <string>
#include <type_traits>

#include "g1_interfaces/msg/detail/traj_status__struct.hpp"
#include "rosidl_runtime_cpp/traits.hpp"

// Include directives for member types
// Member 'time_use'
#include "builtin_interfaces/msg/detail/duration__traits.hpp"
// Member 'joint_actual'
// Member 'joint_desired'
// Member 'joint_error'
#include "g1_interfaces/msg/detail/joint_quantity__traits.hpp"

namespace g1_interfaces
{

namespace msg
{

inline void to_flow_style_yaml(
  const TrajStatus & msg,
  std::ostream & out)
{
  out << "{";
  // member: time_use
  {
    out << "time_use: ";
    to_flow_style_yaml(msg.time_use, out);
    out << ", ";
  }

  // member: joint_names
  {
    if (msg.joint_names.size() == 0) {
      out << "joint_names: []";
    } else {
      out << "joint_names: [";
      size_t pending_items = msg.joint_names.size();
      for (auto item : msg.joint_names) {
        rosidl_generator_traits::value_to_yaml(item, out);
        if (--pending_items > 0) {
          out << ", ";
        }
      }
      out << "]";
    }
    out << ", ";
  }

  // member: joint_actual
  {
    if (msg.joint_actual.size() == 0) {
      out << "joint_actual: []";
    } else {
      out << "joint_actual: [";
      size_t pending_items = msg.joint_actual.size();
      for (auto item : msg.joint_actual) {
        to_flow_style_yaml(item, out);
        if (--pending_items > 0) {
          out << ", ";
        }
      }
      out << "]";
    }
    out << ", ";
  }

  // member: joint_desired
  {
    if (msg.joint_desired.size() == 0) {
      out << "joint_desired: []";
    } else {
      out << "joint_desired: [";
      size_t pending_items = msg.joint_desired.size();
      for (auto item : msg.joint_desired) {
        to_flow_style_yaml(item, out);
        if (--pending_items > 0) {
          out << ", ";
        }
      }
      out << "]";
    }
    out << ", ";
  }

  // member: joint_error
  {
    if (msg.joint_error.size() == 0) {
      out << "joint_error: []";
    } else {
      out << "joint_error: [";
      size_t pending_items = msg.joint_error.size();
      for (auto item : msg.joint_error) {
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
  const TrajStatus & msg,
  std::ostream & out, size_t indentation = 0)
{
  // member: time_use
  {
    if (indentation > 0) {
      out << std::string(indentation, ' ');
    }
    out << "time_use:\n";
    to_block_style_yaml(msg.time_use, out, indentation + 2);
  }

  // member: joint_names
  {
    if (indentation > 0) {
      out << std::string(indentation, ' ');
    }
    if (msg.joint_names.size() == 0) {
      out << "joint_names: []\n";
    } else {
      out << "joint_names:\n";
      for (auto item : msg.joint_names) {
        if (indentation > 0) {
          out << std::string(indentation, ' ');
        }
        out << "- ";
        rosidl_generator_traits::value_to_yaml(item, out);
        out << "\n";
      }
    }
  }

  // member: joint_actual
  {
    if (indentation > 0) {
      out << std::string(indentation, ' ');
    }
    if (msg.joint_actual.size() == 0) {
      out << "joint_actual: []\n";
    } else {
      out << "joint_actual:\n";
      for (auto item : msg.joint_actual) {
        if (indentation > 0) {
          out << std::string(indentation, ' ');
        }
        out << "-\n";
        to_block_style_yaml(item, out, indentation + 2);
      }
    }
  }

  // member: joint_desired
  {
    if (indentation > 0) {
      out << std::string(indentation, ' ');
    }
    if (msg.joint_desired.size() == 0) {
      out << "joint_desired: []\n";
    } else {
      out << "joint_desired:\n";
      for (auto item : msg.joint_desired) {
        if (indentation > 0) {
          out << std::string(indentation, ' ');
        }
        out << "-\n";
        to_block_style_yaml(item, out, indentation + 2);
      }
    }
  }

  // member: joint_error
  {
    if (indentation > 0) {
      out << std::string(indentation, ' ');
    }
    if (msg.joint_error.size() == 0) {
      out << "joint_error: []\n";
    } else {
      out << "joint_error:\n";
      for (auto item : msg.joint_error) {
        if (indentation > 0) {
          out << std::string(indentation, ' ');
        }
        out << "-\n";
        to_block_style_yaml(item, out, indentation + 2);
      }
    }
  }
}  // NOLINT(readability/fn_size)

inline std::string to_yaml(const TrajStatus & msg, bool use_flow_style = false)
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
  const g1_interfaces::msg::TrajStatus & msg,
  std::ostream & out, size_t indentation = 0)
{
  g1_interfaces::msg::to_block_style_yaml(msg, out, indentation);
}

[[deprecated("use g1_interfaces::msg::to_yaml() instead")]]
inline std::string to_yaml(const g1_interfaces::msg::TrajStatus & msg)
{
  return g1_interfaces::msg::to_yaml(msg);
}

template<>
inline const char * data_type<g1_interfaces::msg::TrajStatus>()
{
  return "g1_interfaces::msg::TrajStatus";
}

template<>
inline const char * name<g1_interfaces::msg::TrajStatus>()
{
  return "g1_interfaces/msg/TrajStatus";
}

template<>
struct has_fixed_size<g1_interfaces::msg::TrajStatus>
  : std::integral_constant<bool, false> {};

template<>
struct has_bounded_size<g1_interfaces::msg::TrajStatus>
  : std::integral_constant<bool, false> {};

template<>
struct is_message<g1_interfaces::msg::TrajStatus>
  : std::true_type {};

}  // namespace rosidl_generator_traits

#endif  // G1_INTERFACES__MSG__DETAIL__TRAJ_STATUS__TRAITS_HPP_
