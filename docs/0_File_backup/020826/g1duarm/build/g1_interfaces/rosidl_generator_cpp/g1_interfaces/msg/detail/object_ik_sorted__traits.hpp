// generated from rosidl_generator_cpp/resource/idl__traits.hpp.em
// with input from g1_interfaces:msg/ObjectIKSorted.idl
// generated code does not contain a copyright notice

#ifndef G1_INTERFACES__MSG__DETAIL__OBJECT_IK_SORTED__TRAITS_HPP_
#define G1_INTERFACES__MSG__DETAIL__OBJECT_IK_SORTED__TRAITS_HPP_

#include <stdint.h>

#include <sstream>
#include <string>
#include <type_traits>

#include "g1_interfaces/msg/detail/object_ik_sorted__struct.hpp"
#include "rosidl_runtime_cpp/traits.hpp"

// Include directives for member types
// Member 'object_info'
#include "g1_interfaces/msg/detail/object_info__traits.hpp"
// Member 'action_info'
#include "g1_interfaces/msg/detail/action_info__traits.hpp"
// Member 'action_comp'
#include "g1_interfaces/msg/detail/action_comp__traits.hpp"
// Member 'ik_grasp_target_comp'
// Member 'ik_grasp_offset_comp'
// Member 'ik_place_target_comp'
// Member 'ik_place_offset_comp'
// Member 'ik_offset_comp'
// Member 'ik_target_comp'
#include "g1_interfaces/msg/detail/ik_joints_comp__traits.hpp"

namespace g1_interfaces
{

namespace msg
{

inline void to_flow_style_yaml(
  const ObjectIKSorted & msg,
  std::ostream & out)
{
  out << "{";
  // member: ik_success
  {
    out << "ik_success: ";
    rosidl_generator_traits::value_to_yaml(msg.ik_success, out);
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

  // member: q_sol_id
  {
    out << "q_sol_id: ";
    rosidl_generator_traits::value_to_yaml(msg.q_sol_id, out);
    out << ", ";
  }

  // member: grasp_target_variant
  {
    out << "grasp_target_variant: ";
    rosidl_generator_traits::value_to_yaml(msg.grasp_target_variant, out);
    out << ", ";
  }

  // member: grasp_offset_variant
  {
    out << "grasp_offset_variant: ";
    rosidl_generator_traits::value_to_yaml(msg.grasp_offset_variant, out);
    out << ", ";
  }

  // member: q_grasp_target
  {
    if (msg.q_grasp_target.size() == 0) {
      out << "q_grasp_target: []";
    } else {
      out << "q_grasp_target: [";
      size_t pending_items = msg.q_grasp_target.size();
      for (auto item : msg.q_grasp_target) {
        rosidl_generator_traits::value_to_yaml(item, out);
        if (--pending_items > 0) {
          out << ", ";
        }
      }
      out << "]";
    }
    out << ", ";
  }

  // member: q_grasp_offset
  {
    if (msg.q_grasp_offset.size() == 0) {
      out << "q_grasp_offset: []";
    } else {
      out << "q_grasp_offset: [";
      size_t pending_items = msg.q_grasp_offset.size();
      for (auto item : msg.q_grasp_offset) {
        rosidl_generator_traits::value_to_yaml(item, out);
        if (--pending_items > 0) {
          out << ", ";
        }
      }
      out << "]";
    }
    out << ", ";
  }

  // member: ik_grasp_target_comp
  {
    out << "ik_grasp_target_comp: ";
    to_flow_style_yaml(msg.ik_grasp_target_comp, out);
    out << ", ";
  }

  // member: ik_grasp_offset_comp
  {
    out << "ik_grasp_offset_comp: ";
    to_flow_style_yaml(msg.ik_grasp_offset_comp, out);
    out << ", ";
  }

  // member: grasp_total_cost
  {
    out << "grasp_total_cost: ";
    rosidl_generator_traits::value_to_yaml(msg.grasp_total_cost, out);
    out << ", ";
  }

  // member: place_target_variant
  {
    out << "place_target_variant: ";
    rosidl_generator_traits::value_to_yaml(msg.place_target_variant, out);
    out << ", ";
  }

  // member: place_offset_variant
  {
    out << "place_offset_variant: ";
    rosidl_generator_traits::value_to_yaml(msg.place_offset_variant, out);
    out << ", ";
  }

  // member: q_place_target
  {
    if (msg.q_place_target.size() == 0) {
      out << "q_place_target: []";
    } else {
      out << "q_place_target: [";
      size_t pending_items = msg.q_place_target.size();
      for (auto item : msg.q_place_target) {
        rosidl_generator_traits::value_to_yaml(item, out);
        if (--pending_items > 0) {
          out << ", ";
        }
      }
      out << "]";
    }
    out << ", ";
  }

  // member: q_place_offset
  {
    if (msg.q_place_offset.size() == 0) {
      out << "q_place_offset: []";
    } else {
      out << "q_place_offset: [";
      size_t pending_items = msg.q_place_offset.size();
      for (auto item : msg.q_place_offset) {
        rosidl_generator_traits::value_to_yaml(item, out);
        if (--pending_items > 0) {
          out << ", ";
        }
      }
      out << "]";
    }
    out << ", ";
  }

  // member: ik_place_target_comp
  {
    out << "ik_place_target_comp: ";
    to_flow_style_yaml(msg.ik_place_target_comp, out);
    out << ", ";
  }

  // member: ik_place_offset_comp
  {
    out << "ik_place_offset_comp: ";
    to_flow_style_yaml(msg.ik_place_offset_comp, out);
    out << ", ";
  }

  // member: place_total_cost
  {
    out << "place_total_cost: ";
    rosidl_generator_traits::value_to_yaml(msg.place_total_cost, out);
    out << ", ";
  }

  // member: q_offset
  {
    if (msg.q_offset.size() == 0) {
      out << "q_offset: []";
    } else {
      out << "q_offset: [";
      size_t pending_items = msg.q_offset.size();
      for (auto item : msg.q_offset) {
        rosidl_generator_traits::value_to_yaml(item, out);
        if (--pending_items > 0) {
          out << ", ";
        }
      }
      out << "]";
    }
    out << ", ";
  }

  // member: q_target
  {
    if (msg.q_target.size() == 0) {
      out << "q_target: []";
    } else {
      out << "q_target: [";
      size_t pending_items = msg.q_target.size();
      for (auto item : msg.q_target) {
        rosidl_generator_traits::value_to_yaml(item, out);
        if (--pending_items > 0) {
          out << ", ";
        }
      }
      out << "]";
    }
    out << ", ";
  }

  // member: ik_offset_comp
  {
    out << "ik_offset_comp: ";
    to_flow_style_yaml(msg.ik_offset_comp, out);
    out << ", ";
  }

  // member: ik_target_comp
  {
    out << "ik_target_comp: ";
    to_flow_style_yaml(msg.ik_target_comp, out);
    out << ", ";
  }

  // member: sort_cost
  {
    out << "sort_cost: ";
    rosidl_generator_traits::value_to_yaml(msg.sort_cost, out);
  }
  out << "}";
}  // NOLINT(readability/fn_size)

inline void to_block_style_yaml(
  const ObjectIKSorted & msg,
  std::ostream & out, size_t indentation = 0)
{
  // member: ik_success
  {
    if (indentation > 0) {
      out << std::string(indentation, ' ');
    }
    out << "ik_success: ";
    rosidl_generator_traits::value_to_yaml(msg.ik_success, out);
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

  // member: q_sol_id
  {
    if (indentation > 0) {
      out << std::string(indentation, ' ');
    }
    out << "q_sol_id: ";
    rosidl_generator_traits::value_to_yaml(msg.q_sol_id, out);
    out << "\n";
  }

  // member: grasp_target_variant
  {
    if (indentation > 0) {
      out << std::string(indentation, ' ');
    }
    out << "grasp_target_variant: ";
    rosidl_generator_traits::value_to_yaml(msg.grasp_target_variant, out);
    out << "\n";
  }

  // member: grasp_offset_variant
  {
    if (indentation > 0) {
      out << std::string(indentation, ' ');
    }
    out << "grasp_offset_variant: ";
    rosidl_generator_traits::value_to_yaml(msg.grasp_offset_variant, out);
    out << "\n";
  }

  // member: q_grasp_target
  {
    if (indentation > 0) {
      out << std::string(indentation, ' ');
    }
    if (msg.q_grasp_target.size() == 0) {
      out << "q_grasp_target: []\n";
    } else {
      out << "q_grasp_target:\n";
      for (auto item : msg.q_grasp_target) {
        if (indentation > 0) {
          out << std::string(indentation, ' ');
        }
        out << "- ";
        rosidl_generator_traits::value_to_yaml(item, out);
        out << "\n";
      }
    }
  }

  // member: q_grasp_offset
  {
    if (indentation > 0) {
      out << std::string(indentation, ' ');
    }
    if (msg.q_grasp_offset.size() == 0) {
      out << "q_grasp_offset: []\n";
    } else {
      out << "q_grasp_offset:\n";
      for (auto item : msg.q_grasp_offset) {
        if (indentation > 0) {
          out << std::string(indentation, ' ');
        }
        out << "- ";
        rosidl_generator_traits::value_to_yaml(item, out);
        out << "\n";
      }
    }
  }

  // member: ik_grasp_target_comp
  {
    if (indentation > 0) {
      out << std::string(indentation, ' ');
    }
    out << "ik_grasp_target_comp:\n";
    to_block_style_yaml(msg.ik_grasp_target_comp, out, indentation + 2);
  }

  // member: ik_grasp_offset_comp
  {
    if (indentation > 0) {
      out << std::string(indentation, ' ');
    }
    out << "ik_grasp_offset_comp:\n";
    to_block_style_yaml(msg.ik_grasp_offset_comp, out, indentation + 2);
  }

  // member: grasp_total_cost
  {
    if (indentation > 0) {
      out << std::string(indentation, ' ');
    }
    out << "grasp_total_cost: ";
    rosidl_generator_traits::value_to_yaml(msg.grasp_total_cost, out);
    out << "\n";
  }

  // member: place_target_variant
  {
    if (indentation > 0) {
      out << std::string(indentation, ' ');
    }
    out << "place_target_variant: ";
    rosidl_generator_traits::value_to_yaml(msg.place_target_variant, out);
    out << "\n";
  }

  // member: place_offset_variant
  {
    if (indentation > 0) {
      out << std::string(indentation, ' ');
    }
    out << "place_offset_variant: ";
    rosidl_generator_traits::value_to_yaml(msg.place_offset_variant, out);
    out << "\n";
  }

  // member: q_place_target
  {
    if (indentation > 0) {
      out << std::string(indentation, ' ');
    }
    if (msg.q_place_target.size() == 0) {
      out << "q_place_target: []\n";
    } else {
      out << "q_place_target:\n";
      for (auto item : msg.q_place_target) {
        if (indentation > 0) {
          out << std::string(indentation, ' ');
        }
        out << "- ";
        rosidl_generator_traits::value_to_yaml(item, out);
        out << "\n";
      }
    }
  }

  // member: q_place_offset
  {
    if (indentation > 0) {
      out << std::string(indentation, ' ');
    }
    if (msg.q_place_offset.size() == 0) {
      out << "q_place_offset: []\n";
    } else {
      out << "q_place_offset:\n";
      for (auto item : msg.q_place_offset) {
        if (indentation > 0) {
          out << std::string(indentation, ' ');
        }
        out << "- ";
        rosidl_generator_traits::value_to_yaml(item, out);
        out << "\n";
      }
    }
  }

  // member: ik_place_target_comp
  {
    if (indentation > 0) {
      out << std::string(indentation, ' ');
    }
    out << "ik_place_target_comp:\n";
    to_block_style_yaml(msg.ik_place_target_comp, out, indentation + 2);
  }

  // member: ik_place_offset_comp
  {
    if (indentation > 0) {
      out << std::string(indentation, ' ');
    }
    out << "ik_place_offset_comp:\n";
    to_block_style_yaml(msg.ik_place_offset_comp, out, indentation + 2);
  }

  // member: place_total_cost
  {
    if (indentation > 0) {
      out << std::string(indentation, ' ');
    }
    out << "place_total_cost: ";
    rosidl_generator_traits::value_to_yaml(msg.place_total_cost, out);
    out << "\n";
  }

  // member: q_offset
  {
    if (indentation > 0) {
      out << std::string(indentation, ' ');
    }
    if (msg.q_offset.size() == 0) {
      out << "q_offset: []\n";
    } else {
      out << "q_offset:\n";
      for (auto item : msg.q_offset) {
        if (indentation > 0) {
          out << std::string(indentation, ' ');
        }
        out << "- ";
        rosidl_generator_traits::value_to_yaml(item, out);
        out << "\n";
      }
    }
  }

  // member: q_target
  {
    if (indentation > 0) {
      out << std::string(indentation, ' ');
    }
    if (msg.q_target.size() == 0) {
      out << "q_target: []\n";
    } else {
      out << "q_target:\n";
      for (auto item : msg.q_target) {
        if (indentation > 0) {
          out << std::string(indentation, ' ');
        }
        out << "- ";
        rosidl_generator_traits::value_to_yaml(item, out);
        out << "\n";
      }
    }
  }

  // member: ik_offset_comp
  {
    if (indentation > 0) {
      out << std::string(indentation, ' ');
    }
    out << "ik_offset_comp:\n";
    to_block_style_yaml(msg.ik_offset_comp, out, indentation + 2);
  }

  // member: ik_target_comp
  {
    if (indentation > 0) {
      out << std::string(indentation, ' ');
    }
    out << "ik_target_comp:\n";
    to_block_style_yaml(msg.ik_target_comp, out, indentation + 2);
  }

  // member: sort_cost
  {
    if (indentation > 0) {
      out << std::string(indentation, ' ');
    }
    out << "sort_cost: ";
    rosidl_generator_traits::value_to_yaml(msg.sort_cost, out);
    out << "\n";
  }
}  // NOLINT(readability/fn_size)

inline std::string to_yaml(const ObjectIKSorted & msg, bool use_flow_style = false)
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
  const g1_interfaces::msg::ObjectIKSorted & msg,
  std::ostream & out, size_t indentation = 0)
{
  g1_interfaces::msg::to_block_style_yaml(msg, out, indentation);
}

[[deprecated("use g1_interfaces::msg::to_yaml() instead")]]
inline std::string to_yaml(const g1_interfaces::msg::ObjectIKSorted & msg)
{
  return g1_interfaces::msg::to_yaml(msg);
}

template<>
inline const char * data_type<g1_interfaces::msg::ObjectIKSorted>()
{
  return "g1_interfaces::msg::ObjectIKSorted";
}

template<>
inline const char * name<g1_interfaces::msg::ObjectIKSorted>()
{
  return "g1_interfaces/msg/ObjectIKSorted";
}

template<>
struct has_fixed_size<g1_interfaces::msg::ObjectIKSorted>
  : std::integral_constant<bool, false> {};

template<>
struct has_bounded_size<g1_interfaces::msg::ObjectIKSorted>
  : std::integral_constant<bool, false> {};

template<>
struct is_message<g1_interfaces::msg::ObjectIKSorted>
  : std::true_type {};

}  // namespace rosidl_generator_traits

#endif  // G1_INTERFACES__MSG__DETAIL__OBJECT_IK_SORTED__TRAITS_HPP_
