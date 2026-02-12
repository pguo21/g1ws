// generated from rosidl_generator_cpp/resource/idl__traits.hpp.em
// with input from g1_interfaces:msg/InterfaceOutput.idl
// generated code does not contain a copyright notice

#ifndef G1_INTERFACES__MSG__DETAIL__INTERFACE_OUTPUT__TRAITS_HPP_
#define G1_INTERFACES__MSG__DETAIL__INTERFACE_OUTPUT__TRAITS_HPP_

#include <stdint.h>

#include <sstream>
#include <string>
#include <type_traits>

#include "g1_interfaces/msg/detail/interface_output__struct.hpp"
#include "rosidl_runtime_cpp/traits.hpp"

// Include directives for member types
// Member 'header'
#include "std_msgs/msg/detail/header__traits.hpp"
// Member 'grasp_targets'
#include "g1_interfaces/msg/detail/grasp_target__traits.hpp"
// Member 'place_targets'
#include "g1_interfaces/msg/detail/place_target__traits.hpp"

namespace g1_interfaces
{

namespace msg
{

inline void to_flow_style_yaml(
  const InterfaceOutput & msg,
  std::ostream & out)
{
  out << "{";
  // member: header
  {
    out << "header: ";
    to_flow_style_yaml(msg.header, out);
    out << ", ";
  }

  // member: scene_id
  {
    out << "scene_id: ";
    rosidl_generator_traits::value_to_yaml(msg.scene_id, out);
    out << ", ";
  }

  // member: task_type
  {
    out << "task_type: ";
    rosidl_generator_traits::value_to_yaml(msg.task_type, out);
    out << ", ";
  }

  // member: arm_num
  {
    out << "arm_num: ";
    rosidl_generator_traits::value_to_yaml(msg.arm_num, out);
    out << ", ";
  }

  // member: grasp_targets
  {
    if (msg.grasp_targets.size() == 0) {
      out << "grasp_targets: []";
    } else {
      out << "grasp_targets: [";
      size_t pending_items = msg.grasp_targets.size();
      for (auto item : msg.grasp_targets) {
        to_flow_style_yaml(item, out);
        if (--pending_items > 0) {
          out << ", ";
        }
      }
      out << "]";
    }
    out << ", ";
  }

  // member: place_targets
  {
    if (msg.place_targets.size() == 0) {
      out << "place_targets: []";
    } else {
      out << "place_targets: [";
      size_t pending_items = msg.place_targets.size();
      for (auto item : msg.place_targets) {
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
  const InterfaceOutput & msg,
  std::ostream & out, size_t indentation = 0)
{
  // member: header
  {
    if (indentation > 0) {
      out << std::string(indentation, ' ');
    }
    out << "header:\n";
    to_block_style_yaml(msg.header, out, indentation + 2);
  }

  // member: scene_id
  {
    if (indentation > 0) {
      out << std::string(indentation, ' ');
    }
    out << "scene_id: ";
    rosidl_generator_traits::value_to_yaml(msg.scene_id, out);
    out << "\n";
  }

  // member: task_type
  {
    if (indentation > 0) {
      out << std::string(indentation, ' ');
    }
    out << "task_type: ";
    rosidl_generator_traits::value_to_yaml(msg.task_type, out);
    out << "\n";
  }

  // member: arm_num
  {
    if (indentation > 0) {
      out << std::string(indentation, ' ');
    }
    out << "arm_num: ";
    rosidl_generator_traits::value_to_yaml(msg.arm_num, out);
    out << "\n";
  }

  // member: grasp_targets
  {
    if (indentation > 0) {
      out << std::string(indentation, ' ');
    }
    if (msg.grasp_targets.size() == 0) {
      out << "grasp_targets: []\n";
    } else {
      out << "grasp_targets:\n";
      for (auto item : msg.grasp_targets) {
        if (indentation > 0) {
          out << std::string(indentation, ' ');
        }
        out << "-\n";
        to_block_style_yaml(item, out, indentation + 2);
      }
    }
  }

  // member: place_targets
  {
    if (indentation > 0) {
      out << std::string(indentation, ' ');
    }
    if (msg.place_targets.size() == 0) {
      out << "place_targets: []\n";
    } else {
      out << "place_targets:\n";
      for (auto item : msg.place_targets) {
        if (indentation > 0) {
          out << std::string(indentation, ' ');
        }
        out << "-\n";
        to_block_style_yaml(item, out, indentation + 2);
      }
    }
  }
}  // NOLINT(readability/fn_size)

inline std::string to_yaml(const InterfaceOutput & msg, bool use_flow_style = false)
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
  const g1_interfaces::msg::InterfaceOutput & msg,
  std::ostream & out, size_t indentation = 0)
{
  g1_interfaces::msg::to_block_style_yaml(msg, out, indentation);
}

[[deprecated("use g1_interfaces::msg::to_yaml() instead")]]
inline std::string to_yaml(const g1_interfaces::msg::InterfaceOutput & msg)
{
  return g1_interfaces::msg::to_yaml(msg);
}

template<>
inline const char * data_type<g1_interfaces::msg::InterfaceOutput>()
{
  return "g1_interfaces::msg::InterfaceOutput";
}

template<>
inline const char * name<g1_interfaces::msg::InterfaceOutput>()
{
  return "g1_interfaces/msg/InterfaceOutput";
}

template<>
struct has_fixed_size<g1_interfaces::msg::InterfaceOutput>
  : std::integral_constant<bool, false> {};

template<>
struct has_bounded_size<g1_interfaces::msg::InterfaceOutput>
  : std::integral_constant<bool, false> {};

template<>
struct is_message<g1_interfaces::msg::InterfaceOutput>
  : std::true_type {};

}  // namespace rosidl_generator_traits

#endif  // G1_INTERFACES__MSG__DETAIL__INTERFACE_OUTPUT__TRAITS_HPP_
