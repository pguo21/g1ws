// generated from rosidl_generator_cpp/resource/idl__traits.hpp.em
// with input from g1_interfaces:msg/PlanOneInfo.idl
// generated code does not contain a copyright notice

#ifndef G1_INTERFACES__MSG__DETAIL__PLAN_ONE_INFO__TRAITS_HPP_
#define G1_INTERFACES__MSG__DETAIL__PLAN_ONE_INFO__TRAITS_HPP_

#include <stdint.h>

#include <sstream>
#include <string>
#include <type_traits>

#include "g1_interfaces/msg/detail/plan_one_info__struct.hpp"
#include "rosidl_runtime_cpp/traits.hpp"

// Include directives for member types
// Member 'object_info'
#include "g1_interfaces/msg/detail/object_info__traits.hpp"
// Member 'action_info'
#include "g1_interfaces/msg/detail/action_info__traits.hpp"
// Member 'action_comp'
#include "g1_interfaces/msg/detail/action_comp__traits.hpp"

namespace g1_interfaces
{

namespace msg
{

inline void to_flow_style_yaml(
  const PlanOneInfo & msg,
  std::ostream & out)
{
  out << "{";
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

  // member: traj_planner
  {
    out << "traj_planner: ";
    rosidl_generator_traits::value_to_yaml(msg.traj_planner, out);
    out << ", ";
  }

  // member: plan_time
  {
    out << "plan_time: ";
    rosidl_generator_traits::value_to_yaml(msg.plan_time, out);
    out << ", ";
  }

  // member: traj_distance
  {
    out << "traj_distance: ";
    rosidl_generator_traits::value_to_yaml(msg.traj_distance, out);
    out << ", ";
  }

  // member: traj_duration
  {
    out << "traj_duration: ";
    rosidl_generator_traits::value_to_yaml(msg.traj_duration, out);
    out << ", ";
  }

  // member: max_velocity
  {
    out << "max_velocity: ";
    rosidl_generator_traits::value_to_yaml(msg.max_velocity, out);
    out << ", ";
  }

  // member: avg_velocity
  {
    out << "avg_velocity: ";
    rosidl_generator_traits::value_to_yaml(msg.avg_velocity, out);
    out << ", ";
  }

  // member: max_acceleration
  {
    out << "max_acceleration: ";
    rosidl_generator_traits::value_to_yaml(msg.max_acceleration, out);
    out << ", ";
  }

  // member: avg_acceleration
  {
    out << "avg_acceleration: ";
    rosidl_generator_traits::value_to_yaml(msg.avg_acceleration, out);
    out << ", ";
  }

  // member: num_points
  {
    out << "num_points: ";
    rosidl_generator_traits::value_to_yaml(msg.num_points, out);
  }
  out << "}";
}  // NOLINT(readability/fn_size)

inline void to_block_style_yaml(
  const PlanOneInfo & msg,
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

  // member: traj_planner
  {
    if (indentation > 0) {
      out << std::string(indentation, ' ');
    }
    out << "traj_planner: ";
    rosidl_generator_traits::value_to_yaml(msg.traj_planner, out);
    out << "\n";
  }

  // member: plan_time
  {
    if (indentation > 0) {
      out << std::string(indentation, ' ');
    }
    out << "plan_time: ";
    rosidl_generator_traits::value_to_yaml(msg.plan_time, out);
    out << "\n";
  }

  // member: traj_distance
  {
    if (indentation > 0) {
      out << std::string(indentation, ' ');
    }
    out << "traj_distance: ";
    rosidl_generator_traits::value_to_yaml(msg.traj_distance, out);
    out << "\n";
  }

  // member: traj_duration
  {
    if (indentation > 0) {
      out << std::string(indentation, ' ');
    }
    out << "traj_duration: ";
    rosidl_generator_traits::value_to_yaml(msg.traj_duration, out);
    out << "\n";
  }

  // member: max_velocity
  {
    if (indentation > 0) {
      out << std::string(indentation, ' ');
    }
    out << "max_velocity: ";
    rosidl_generator_traits::value_to_yaml(msg.max_velocity, out);
    out << "\n";
  }

  // member: avg_velocity
  {
    if (indentation > 0) {
      out << std::string(indentation, ' ');
    }
    out << "avg_velocity: ";
    rosidl_generator_traits::value_to_yaml(msg.avg_velocity, out);
    out << "\n";
  }

  // member: max_acceleration
  {
    if (indentation > 0) {
      out << std::string(indentation, ' ');
    }
    out << "max_acceleration: ";
    rosidl_generator_traits::value_to_yaml(msg.max_acceleration, out);
    out << "\n";
  }

  // member: avg_acceleration
  {
    if (indentation > 0) {
      out << std::string(indentation, ' ');
    }
    out << "avg_acceleration: ";
    rosidl_generator_traits::value_to_yaml(msg.avg_acceleration, out);
    out << "\n";
  }

  // member: num_points
  {
    if (indentation > 0) {
      out << std::string(indentation, ' ');
    }
    out << "num_points: ";
    rosidl_generator_traits::value_to_yaml(msg.num_points, out);
    out << "\n";
  }
}  // NOLINT(readability/fn_size)

inline std::string to_yaml(const PlanOneInfo & msg, bool use_flow_style = false)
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
  const g1_interfaces::msg::PlanOneInfo & msg,
  std::ostream & out, size_t indentation = 0)
{
  g1_interfaces::msg::to_block_style_yaml(msg, out, indentation);
}

[[deprecated("use g1_interfaces::msg::to_yaml() instead")]]
inline std::string to_yaml(const g1_interfaces::msg::PlanOneInfo & msg)
{
  return g1_interfaces::msg::to_yaml(msg);
}

template<>
inline const char * data_type<g1_interfaces::msg::PlanOneInfo>()
{
  return "g1_interfaces::msg::PlanOneInfo";
}

template<>
inline const char * name<g1_interfaces::msg::PlanOneInfo>()
{
  return "g1_interfaces/msg/PlanOneInfo";
}

template<>
struct has_fixed_size<g1_interfaces::msg::PlanOneInfo>
  : std::integral_constant<bool, false> {};

template<>
struct has_bounded_size<g1_interfaces::msg::PlanOneInfo>
  : std::integral_constant<bool, false> {};

template<>
struct is_message<g1_interfaces::msg::PlanOneInfo>
  : std::true_type {};

}  // namespace rosidl_generator_traits

#endif  // G1_INTERFACES__MSG__DETAIL__PLAN_ONE_INFO__TRAITS_HPP_
