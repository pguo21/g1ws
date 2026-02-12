// generated from rosidl_generator_cpp/resource/idl__traits.hpp.em
// with input from g1_interfaces:msg/TrajComp.idl
// generated code does not contain a copyright notice

#ifndef G1_INTERFACES__MSG__DETAIL__TRAJ_COMP__TRAITS_HPP_
#define G1_INTERFACES__MSG__DETAIL__TRAJ_COMP__TRAITS_HPP_

#include <stdint.h>

#include <sstream>
#include <string>
#include <type_traits>

#include "g1_interfaces/msg/detail/traj_comp__struct.hpp"
#include "rosidl_runtime_cpp/traits.hpp"

// Include directives for member types
// Member 'traj_segment'
#include "g1_interfaces/msg/detail/traj_segment__traits.hpp"

namespace g1_interfaces
{

namespace msg
{

inline void to_flow_style_yaml(
  const TrajComp & msg,
  std::ostream & out)
{
  out << "{";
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
    out << ", ";
  }

  // member: planning_stage
  {
    out << "planning_stage: ";
    rosidl_generator_traits::value_to_yaml(msg.planning_stage, out);
    out << ", ";
  }

  // member: segment_name
  {
    out << "segment_name: ";
    rosidl_generator_traits::value_to_yaml(msg.segment_name, out);
    out << ", ";
  }

  // member: is_stored
  {
    out << "is_stored: ";
    rosidl_generator_traits::value_to_yaml(msg.is_stored, out);
    out << ", ";
  }

  // member: traj_segment
  {
    out << "traj_segment: ";
    to_flow_style_yaml(msg.traj_segment, out);
  }
  out << "}";
}  // NOLINT(readability/fn_size)

inline void to_block_style_yaml(
  const TrajComp & msg,
  std::ostream & out, size_t indentation = 0)
{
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

  // member: planning_stage
  {
    if (indentation > 0) {
      out << std::string(indentation, ' ');
    }
    out << "planning_stage: ";
    rosidl_generator_traits::value_to_yaml(msg.planning_stage, out);
    out << "\n";
  }

  // member: segment_name
  {
    if (indentation > 0) {
      out << std::string(indentation, ' ');
    }
    out << "segment_name: ";
    rosidl_generator_traits::value_to_yaml(msg.segment_name, out);
    out << "\n";
  }

  // member: is_stored
  {
    if (indentation > 0) {
      out << std::string(indentation, ' ');
    }
    out << "is_stored: ";
    rosidl_generator_traits::value_to_yaml(msg.is_stored, out);
    out << "\n";
  }

  // member: traj_segment
  {
    if (indentation > 0) {
      out << std::string(indentation, ' ');
    }
    out << "traj_segment:\n";
    to_block_style_yaml(msg.traj_segment, out, indentation + 2);
  }
}  // NOLINT(readability/fn_size)

inline std::string to_yaml(const TrajComp & msg, bool use_flow_style = false)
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
  const g1_interfaces::msg::TrajComp & msg,
  std::ostream & out, size_t indentation = 0)
{
  g1_interfaces::msg::to_block_style_yaml(msg, out, indentation);
}

[[deprecated("use g1_interfaces::msg::to_yaml() instead")]]
inline std::string to_yaml(const g1_interfaces::msg::TrajComp & msg)
{
  return g1_interfaces::msg::to_yaml(msg);
}

template<>
inline const char * data_type<g1_interfaces::msg::TrajComp>()
{
  return "g1_interfaces::msg::TrajComp";
}

template<>
inline const char * name<g1_interfaces::msg::TrajComp>()
{
  return "g1_interfaces/msg/TrajComp";
}

template<>
struct has_fixed_size<g1_interfaces::msg::TrajComp>
  : std::integral_constant<bool, false> {};

template<>
struct has_bounded_size<g1_interfaces::msg::TrajComp>
  : std::integral_constant<bool, false> {};

template<>
struct is_message<g1_interfaces::msg::TrajComp>
  : std::true_type {};

}  // namespace rosidl_generator_traits

#endif  // G1_INTERFACES__MSG__DETAIL__TRAJ_COMP__TRAITS_HPP_
