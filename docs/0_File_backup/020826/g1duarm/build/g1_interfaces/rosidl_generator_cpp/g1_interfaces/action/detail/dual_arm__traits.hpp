// generated from rosidl_generator_cpp/resource/idl__traits.hpp.em
// with input from g1_interfaces:action/DualArm.idl
// generated code does not contain a copyright notice

#ifndef G1_INTERFACES__ACTION__DETAIL__DUAL_ARM__TRAITS_HPP_
#define G1_INTERFACES__ACTION__DETAIL__DUAL_ARM__TRAITS_HPP_

#include <stdint.h>

#include <sstream>
#include <string>
#include <type_traits>

#include "g1_interfaces/action/detail/dual_arm__struct.hpp"
#include "rosidl_runtime_cpp/traits.hpp"

// Include directives for member types
// Member 'header'
#include "std_msgs/msg/detail/header__traits.hpp"
// Member 'action_info_a'
// Member 'action_info_b'
#include "g1_interfaces/msg/detail/action_info__traits.hpp"
// Member 'action_comp'
#include "g1_interfaces/msg/detail/action_comp__traits.hpp"
// Member 'traj_data'
#include "g1_interfaces/msg/detail/traj_data__traits.hpp"

namespace g1_interfaces
{

namespace action
{

inline void to_flow_style_yaml(
  const DualArm_Goal & msg,
  std::ostream & out)
{
  out << "{";
  // member: header
  {
    out << "header: ";
    to_flow_style_yaml(msg.header, out);
    out << ", ";
  }

  // member: action_info_a
  {
    out << "action_info_a: ";
    to_flow_style_yaml(msg.action_info_a, out);
    out << ", ";
  }

  // member: action_info_b
  {
    out << "action_info_b: ";
    to_flow_style_yaml(msg.action_info_b, out);
    out << ", ";
  }

  // member: action_comp
  {
    out << "action_comp: ";
    to_flow_style_yaml(msg.action_comp, out);
    out << ", ";
  }

  // member: traj_data
  {
    out << "traj_data: ";
    to_flow_style_yaml(msg.traj_data, out);
  }
  out << "}";
}  // NOLINT(readability/fn_size)

inline void to_block_style_yaml(
  const DualArm_Goal & msg,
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

  // member: action_info_a
  {
    if (indentation > 0) {
      out << std::string(indentation, ' ');
    }
    out << "action_info_a:\n";
    to_block_style_yaml(msg.action_info_a, out, indentation + 2);
  }

  // member: action_info_b
  {
    if (indentation > 0) {
      out << std::string(indentation, ' ');
    }
    out << "action_info_b:\n";
    to_block_style_yaml(msg.action_info_b, out, indentation + 2);
  }

  // member: action_comp
  {
    if (indentation > 0) {
      out << std::string(indentation, ' ');
    }
    out << "action_comp:\n";
    to_block_style_yaml(msg.action_comp, out, indentation + 2);
  }

  // member: traj_data
  {
    if (indentation > 0) {
      out << std::string(indentation, ' ');
    }
    out << "traj_data:\n";
    to_block_style_yaml(msg.traj_data, out, indentation + 2);
  }
}  // NOLINT(readability/fn_size)

inline std::string to_yaml(const DualArm_Goal & msg, bool use_flow_style = false)
{
  std::ostringstream out;
  if (use_flow_style) {
    to_flow_style_yaml(msg, out);
  } else {
    to_block_style_yaml(msg, out);
  }
  return out.str();
}

}  // namespace action

}  // namespace g1_interfaces

namespace rosidl_generator_traits
{

[[deprecated("use g1_interfaces::action::to_block_style_yaml() instead")]]
inline void to_yaml(
  const g1_interfaces::action::DualArm_Goal & msg,
  std::ostream & out, size_t indentation = 0)
{
  g1_interfaces::action::to_block_style_yaml(msg, out, indentation);
}

[[deprecated("use g1_interfaces::action::to_yaml() instead")]]
inline std::string to_yaml(const g1_interfaces::action::DualArm_Goal & msg)
{
  return g1_interfaces::action::to_yaml(msg);
}

template<>
inline const char * data_type<g1_interfaces::action::DualArm_Goal>()
{
  return "g1_interfaces::action::DualArm_Goal";
}

template<>
inline const char * name<g1_interfaces::action::DualArm_Goal>()
{
  return "g1_interfaces/action/DualArm_Goal";
}

template<>
struct has_fixed_size<g1_interfaces::action::DualArm_Goal>
  : std::integral_constant<bool, has_fixed_size<g1_interfaces::msg::ActionComp>::value && has_fixed_size<g1_interfaces::msg::ActionInfo>::value && has_fixed_size<g1_interfaces::msg::TrajData>::value && has_fixed_size<std_msgs::msg::Header>::value> {};

template<>
struct has_bounded_size<g1_interfaces::action::DualArm_Goal>
  : std::integral_constant<bool, has_bounded_size<g1_interfaces::msg::ActionComp>::value && has_bounded_size<g1_interfaces::msg::ActionInfo>::value && has_bounded_size<g1_interfaces::msg::TrajData>::value && has_bounded_size<std_msgs::msg::Header>::value> {};

template<>
struct is_message<g1_interfaces::action::DualArm_Goal>
  : std::true_type {};

}  // namespace rosidl_generator_traits

// Include directives for member types
// Member 'header'
// already included above
// #include "std_msgs/msg/detail/header__traits.hpp"
// Member 'action_info_a'
// Member 'action_info_b'
// already included above
// #include "g1_interfaces/msg/detail/action_info__traits.hpp"
// Member 'action_comp'
// already included above
// #include "g1_interfaces/msg/detail/action_comp__traits.hpp"
// Member 'execute_status'
#include "g1_interfaces/msg/detail/execute_status__traits.hpp"

namespace g1_interfaces
{

namespace action
{

inline void to_flow_style_yaml(
  const DualArm_Result & msg,
  std::ostream & out)
{
  out << "{";
  // member: header
  {
    out << "header: ";
    to_flow_style_yaml(msg.header, out);
    out << ", ";
  }

  // member: action_info_a
  {
    out << "action_info_a: ";
    to_flow_style_yaml(msg.action_info_a, out);
    out << ", ";
  }

  // member: action_info_b
  {
    out << "action_info_b: ";
    to_flow_style_yaml(msg.action_info_b, out);
    out << ", ";
  }

  // member: action_comp
  {
    out << "action_comp: ";
    to_flow_style_yaml(msg.action_comp, out);
    out << ", ";
  }

  // member: execute_status
  {
    out << "execute_status: ";
    to_flow_style_yaml(msg.execute_status, out);
  }
  out << "}";
}  // NOLINT(readability/fn_size)

inline void to_block_style_yaml(
  const DualArm_Result & msg,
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

  // member: action_info_a
  {
    if (indentation > 0) {
      out << std::string(indentation, ' ');
    }
    out << "action_info_a:\n";
    to_block_style_yaml(msg.action_info_a, out, indentation + 2);
  }

  // member: action_info_b
  {
    if (indentation > 0) {
      out << std::string(indentation, ' ');
    }
    out << "action_info_b:\n";
    to_block_style_yaml(msg.action_info_b, out, indentation + 2);
  }

  // member: action_comp
  {
    if (indentation > 0) {
      out << std::string(indentation, ' ');
    }
    out << "action_comp:\n";
    to_block_style_yaml(msg.action_comp, out, indentation + 2);
  }

  // member: execute_status
  {
    if (indentation > 0) {
      out << std::string(indentation, ' ');
    }
    out << "execute_status:\n";
    to_block_style_yaml(msg.execute_status, out, indentation + 2);
  }
}  // NOLINT(readability/fn_size)

inline std::string to_yaml(const DualArm_Result & msg, bool use_flow_style = false)
{
  std::ostringstream out;
  if (use_flow_style) {
    to_flow_style_yaml(msg, out);
  } else {
    to_block_style_yaml(msg, out);
  }
  return out.str();
}

}  // namespace action

}  // namespace g1_interfaces

namespace rosidl_generator_traits
{

[[deprecated("use g1_interfaces::action::to_block_style_yaml() instead")]]
inline void to_yaml(
  const g1_interfaces::action::DualArm_Result & msg,
  std::ostream & out, size_t indentation = 0)
{
  g1_interfaces::action::to_block_style_yaml(msg, out, indentation);
}

[[deprecated("use g1_interfaces::action::to_yaml() instead")]]
inline std::string to_yaml(const g1_interfaces::action::DualArm_Result & msg)
{
  return g1_interfaces::action::to_yaml(msg);
}

template<>
inline const char * data_type<g1_interfaces::action::DualArm_Result>()
{
  return "g1_interfaces::action::DualArm_Result";
}

template<>
inline const char * name<g1_interfaces::action::DualArm_Result>()
{
  return "g1_interfaces/action/DualArm_Result";
}

template<>
struct has_fixed_size<g1_interfaces::action::DualArm_Result>
  : std::integral_constant<bool, has_fixed_size<g1_interfaces::msg::ActionComp>::value && has_fixed_size<g1_interfaces::msg::ActionInfo>::value && has_fixed_size<g1_interfaces::msg::ExecuteStatus>::value && has_fixed_size<std_msgs::msg::Header>::value> {};

template<>
struct has_bounded_size<g1_interfaces::action::DualArm_Result>
  : std::integral_constant<bool, has_bounded_size<g1_interfaces::msg::ActionComp>::value && has_bounded_size<g1_interfaces::msg::ActionInfo>::value && has_bounded_size<g1_interfaces::msg::ExecuteStatus>::value && has_bounded_size<std_msgs::msg::Header>::value> {};

template<>
struct is_message<g1_interfaces::action::DualArm_Result>
  : std::true_type {};

}  // namespace rosidl_generator_traits

// Include directives for member types
// Member 'header'
// already included above
// #include "std_msgs/msg/detail/header__traits.hpp"
// Member 'action_info_a'
// Member 'action_info_b'
// already included above
// #include "g1_interfaces/msg/detail/action_info__traits.hpp"
// Member 'action_comp'
// already included above
// #include "g1_interfaces/msg/detail/action_comp__traits.hpp"
// Member 'traj_status'
#include "g1_interfaces/msg/detail/traj_status__traits.hpp"

namespace g1_interfaces
{

namespace action
{

inline void to_flow_style_yaml(
  const DualArm_Feedback & msg,
  std::ostream & out)
{
  out << "{";
  // member: header
  {
    out << "header: ";
    to_flow_style_yaml(msg.header, out);
    out << ", ";
  }

  // member: action_info_a
  {
    out << "action_info_a: ";
    to_flow_style_yaml(msg.action_info_a, out);
    out << ", ";
  }

  // member: action_info_b
  {
    out << "action_info_b: ";
    to_flow_style_yaml(msg.action_info_b, out);
    out << ", ";
  }

  // member: action_comp
  {
    out << "action_comp: ";
    to_flow_style_yaml(msg.action_comp, out);
    out << ", ";
  }

  // member: traj_status
  {
    out << "traj_status: ";
    to_flow_style_yaml(msg.traj_status, out);
  }
  out << "}";
}  // NOLINT(readability/fn_size)

inline void to_block_style_yaml(
  const DualArm_Feedback & msg,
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

  // member: action_info_a
  {
    if (indentation > 0) {
      out << std::string(indentation, ' ');
    }
    out << "action_info_a:\n";
    to_block_style_yaml(msg.action_info_a, out, indentation + 2);
  }

  // member: action_info_b
  {
    if (indentation > 0) {
      out << std::string(indentation, ' ');
    }
    out << "action_info_b:\n";
    to_block_style_yaml(msg.action_info_b, out, indentation + 2);
  }

  // member: action_comp
  {
    if (indentation > 0) {
      out << std::string(indentation, ' ');
    }
    out << "action_comp:\n";
    to_block_style_yaml(msg.action_comp, out, indentation + 2);
  }

  // member: traj_status
  {
    if (indentation > 0) {
      out << std::string(indentation, ' ');
    }
    out << "traj_status:\n";
    to_block_style_yaml(msg.traj_status, out, indentation + 2);
  }
}  // NOLINT(readability/fn_size)

inline std::string to_yaml(const DualArm_Feedback & msg, bool use_flow_style = false)
{
  std::ostringstream out;
  if (use_flow_style) {
    to_flow_style_yaml(msg, out);
  } else {
    to_block_style_yaml(msg, out);
  }
  return out.str();
}

}  // namespace action

}  // namespace g1_interfaces

namespace rosidl_generator_traits
{

[[deprecated("use g1_interfaces::action::to_block_style_yaml() instead")]]
inline void to_yaml(
  const g1_interfaces::action::DualArm_Feedback & msg,
  std::ostream & out, size_t indentation = 0)
{
  g1_interfaces::action::to_block_style_yaml(msg, out, indentation);
}

[[deprecated("use g1_interfaces::action::to_yaml() instead")]]
inline std::string to_yaml(const g1_interfaces::action::DualArm_Feedback & msg)
{
  return g1_interfaces::action::to_yaml(msg);
}

template<>
inline const char * data_type<g1_interfaces::action::DualArm_Feedback>()
{
  return "g1_interfaces::action::DualArm_Feedback";
}

template<>
inline const char * name<g1_interfaces::action::DualArm_Feedback>()
{
  return "g1_interfaces/action/DualArm_Feedback";
}

template<>
struct has_fixed_size<g1_interfaces::action::DualArm_Feedback>
  : std::integral_constant<bool, has_fixed_size<g1_interfaces::msg::ActionComp>::value && has_fixed_size<g1_interfaces::msg::ActionInfo>::value && has_fixed_size<g1_interfaces::msg::TrajStatus>::value && has_fixed_size<std_msgs::msg::Header>::value> {};

template<>
struct has_bounded_size<g1_interfaces::action::DualArm_Feedback>
  : std::integral_constant<bool, has_bounded_size<g1_interfaces::msg::ActionComp>::value && has_bounded_size<g1_interfaces::msg::ActionInfo>::value && has_bounded_size<g1_interfaces::msg::TrajStatus>::value && has_bounded_size<std_msgs::msg::Header>::value> {};

template<>
struct is_message<g1_interfaces::action::DualArm_Feedback>
  : std::true_type {};

}  // namespace rosidl_generator_traits

// Include directives for member types
// Member 'goal_id'
#include "unique_identifier_msgs/msg/detail/uuid__traits.hpp"
// Member 'goal'
#include "g1_interfaces/action/detail/dual_arm__traits.hpp"

namespace g1_interfaces
{

namespace action
{

inline void to_flow_style_yaml(
  const DualArm_SendGoal_Request & msg,
  std::ostream & out)
{
  out << "{";
  // member: goal_id
  {
    out << "goal_id: ";
    to_flow_style_yaml(msg.goal_id, out);
    out << ", ";
  }

  // member: goal
  {
    out << "goal: ";
    to_flow_style_yaml(msg.goal, out);
  }
  out << "}";
}  // NOLINT(readability/fn_size)

inline void to_block_style_yaml(
  const DualArm_SendGoal_Request & msg,
  std::ostream & out, size_t indentation = 0)
{
  // member: goal_id
  {
    if (indentation > 0) {
      out << std::string(indentation, ' ');
    }
    out << "goal_id:\n";
    to_block_style_yaml(msg.goal_id, out, indentation + 2);
  }

  // member: goal
  {
    if (indentation > 0) {
      out << std::string(indentation, ' ');
    }
    out << "goal:\n";
    to_block_style_yaml(msg.goal, out, indentation + 2);
  }
}  // NOLINT(readability/fn_size)

inline std::string to_yaml(const DualArm_SendGoal_Request & msg, bool use_flow_style = false)
{
  std::ostringstream out;
  if (use_flow_style) {
    to_flow_style_yaml(msg, out);
  } else {
    to_block_style_yaml(msg, out);
  }
  return out.str();
}

}  // namespace action

}  // namespace g1_interfaces

namespace rosidl_generator_traits
{

[[deprecated("use g1_interfaces::action::to_block_style_yaml() instead")]]
inline void to_yaml(
  const g1_interfaces::action::DualArm_SendGoal_Request & msg,
  std::ostream & out, size_t indentation = 0)
{
  g1_interfaces::action::to_block_style_yaml(msg, out, indentation);
}

[[deprecated("use g1_interfaces::action::to_yaml() instead")]]
inline std::string to_yaml(const g1_interfaces::action::DualArm_SendGoal_Request & msg)
{
  return g1_interfaces::action::to_yaml(msg);
}

template<>
inline const char * data_type<g1_interfaces::action::DualArm_SendGoal_Request>()
{
  return "g1_interfaces::action::DualArm_SendGoal_Request";
}

template<>
inline const char * name<g1_interfaces::action::DualArm_SendGoal_Request>()
{
  return "g1_interfaces/action/DualArm_SendGoal_Request";
}

template<>
struct has_fixed_size<g1_interfaces::action::DualArm_SendGoal_Request>
  : std::integral_constant<bool, has_fixed_size<g1_interfaces::action::DualArm_Goal>::value && has_fixed_size<unique_identifier_msgs::msg::UUID>::value> {};

template<>
struct has_bounded_size<g1_interfaces::action::DualArm_SendGoal_Request>
  : std::integral_constant<bool, has_bounded_size<g1_interfaces::action::DualArm_Goal>::value && has_bounded_size<unique_identifier_msgs::msg::UUID>::value> {};

template<>
struct is_message<g1_interfaces::action::DualArm_SendGoal_Request>
  : std::true_type {};

}  // namespace rosidl_generator_traits

// Include directives for member types
// Member 'stamp'
#include "builtin_interfaces/msg/detail/time__traits.hpp"

namespace g1_interfaces
{

namespace action
{

inline void to_flow_style_yaml(
  const DualArm_SendGoal_Response & msg,
  std::ostream & out)
{
  out << "{";
  // member: accepted
  {
    out << "accepted: ";
    rosidl_generator_traits::value_to_yaml(msg.accepted, out);
    out << ", ";
  }

  // member: stamp
  {
    out << "stamp: ";
    to_flow_style_yaml(msg.stamp, out);
  }
  out << "}";
}  // NOLINT(readability/fn_size)

inline void to_block_style_yaml(
  const DualArm_SendGoal_Response & msg,
  std::ostream & out, size_t indentation = 0)
{
  // member: accepted
  {
    if (indentation > 0) {
      out << std::string(indentation, ' ');
    }
    out << "accepted: ";
    rosidl_generator_traits::value_to_yaml(msg.accepted, out);
    out << "\n";
  }

  // member: stamp
  {
    if (indentation > 0) {
      out << std::string(indentation, ' ');
    }
    out << "stamp:\n";
    to_block_style_yaml(msg.stamp, out, indentation + 2);
  }
}  // NOLINT(readability/fn_size)

inline std::string to_yaml(const DualArm_SendGoal_Response & msg, bool use_flow_style = false)
{
  std::ostringstream out;
  if (use_flow_style) {
    to_flow_style_yaml(msg, out);
  } else {
    to_block_style_yaml(msg, out);
  }
  return out.str();
}

}  // namespace action

}  // namespace g1_interfaces

namespace rosidl_generator_traits
{

[[deprecated("use g1_interfaces::action::to_block_style_yaml() instead")]]
inline void to_yaml(
  const g1_interfaces::action::DualArm_SendGoal_Response & msg,
  std::ostream & out, size_t indentation = 0)
{
  g1_interfaces::action::to_block_style_yaml(msg, out, indentation);
}

[[deprecated("use g1_interfaces::action::to_yaml() instead")]]
inline std::string to_yaml(const g1_interfaces::action::DualArm_SendGoal_Response & msg)
{
  return g1_interfaces::action::to_yaml(msg);
}

template<>
inline const char * data_type<g1_interfaces::action::DualArm_SendGoal_Response>()
{
  return "g1_interfaces::action::DualArm_SendGoal_Response";
}

template<>
inline const char * name<g1_interfaces::action::DualArm_SendGoal_Response>()
{
  return "g1_interfaces/action/DualArm_SendGoal_Response";
}

template<>
struct has_fixed_size<g1_interfaces::action::DualArm_SendGoal_Response>
  : std::integral_constant<bool, has_fixed_size<builtin_interfaces::msg::Time>::value> {};

template<>
struct has_bounded_size<g1_interfaces::action::DualArm_SendGoal_Response>
  : std::integral_constant<bool, has_bounded_size<builtin_interfaces::msg::Time>::value> {};

template<>
struct is_message<g1_interfaces::action::DualArm_SendGoal_Response>
  : std::true_type {};

}  // namespace rosidl_generator_traits

namespace rosidl_generator_traits
{

template<>
inline const char * data_type<g1_interfaces::action::DualArm_SendGoal>()
{
  return "g1_interfaces::action::DualArm_SendGoal";
}

template<>
inline const char * name<g1_interfaces::action::DualArm_SendGoal>()
{
  return "g1_interfaces/action/DualArm_SendGoal";
}

template<>
struct has_fixed_size<g1_interfaces::action::DualArm_SendGoal>
  : std::integral_constant<
    bool,
    has_fixed_size<g1_interfaces::action::DualArm_SendGoal_Request>::value &&
    has_fixed_size<g1_interfaces::action::DualArm_SendGoal_Response>::value
  >
{
};

template<>
struct has_bounded_size<g1_interfaces::action::DualArm_SendGoal>
  : std::integral_constant<
    bool,
    has_bounded_size<g1_interfaces::action::DualArm_SendGoal_Request>::value &&
    has_bounded_size<g1_interfaces::action::DualArm_SendGoal_Response>::value
  >
{
};

template<>
struct is_service<g1_interfaces::action::DualArm_SendGoal>
  : std::true_type
{
};

template<>
struct is_service_request<g1_interfaces::action::DualArm_SendGoal_Request>
  : std::true_type
{
};

template<>
struct is_service_response<g1_interfaces::action::DualArm_SendGoal_Response>
  : std::true_type
{
};

}  // namespace rosidl_generator_traits

// Include directives for member types
// Member 'goal_id'
// already included above
// #include "unique_identifier_msgs/msg/detail/uuid__traits.hpp"

namespace g1_interfaces
{

namespace action
{

inline void to_flow_style_yaml(
  const DualArm_GetResult_Request & msg,
  std::ostream & out)
{
  out << "{";
  // member: goal_id
  {
    out << "goal_id: ";
    to_flow_style_yaml(msg.goal_id, out);
  }
  out << "}";
}  // NOLINT(readability/fn_size)

inline void to_block_style_yaml(
  const DualArm_GetResult_Request & msg,
  std::ostream & out, size_t indentation = 0)
{
  // member: goal_id
  {
    if (indentation > 0) {
      out << std::string(indentation, ' ');
    }
    out << "goal_id:\n";
    to_block_style_yaml(msg.goal_id, out, indentation + 2);
  }
}  // NOLINT(readability/fn_size)

inline std::string to_yaml(const DualArm_GetResult_Request & msg, bool use_flow_style = false)
{
  std::ostringstream out;
  if (use_flow_style) {
    to_flow_style_yaml(msg, out);
  } else {
    to_block_style_yaml(msg, out);
  }
  return out.str();
}

}  // namespace action

}  // namespace g1_interfaces

namespace rosidl_generator_traits
{

[[deprecated("use g1_interfaces::action::to_block_style_yaml() instead")]]
inline void to_yaml(
  const g1_interfaces::action::DualArm_GetResult_Request & msg,
  std::ostream & out, size_t indentation = 0)
{
  g1_interfaces::action::to_block_style_yaml(msg, out, indentation);
}

[[deprecated("use g1_interfaces::action::to_yaml() instead")]]
inline std::string to_yaml(const g1_interfaces::action::DualArm_GetResult_Request & msg)
{
  return g1_interfaces::action::to_yaml(msg);
}

template<>
inline const char * data_type<g1_interfaces::action::DualArm_GetResult_Request>()
{
  return "g1_interfaces::action::DualArm_GetResult_Request";
}

template<>
inline const char * name<g1_interfaces::action::DualArm_GetResult_Request>()
{
  return "g1_interfaces/action/DualArm_GetResult_Request";
}

template<>
struct has_fixed_size<g1_interfaces::action::DualArm_GetResult_Request>
  : std::integral_constant<bool, has_fixed_size<unique_identifier_msgs::msg::UUID>::value> {};

template<>
struct has_bounded_size<g1_interfaces::action::DualArm_GetResult_Request>
  : std::integral_constant<bool, has_bounded_size<unique_identifier_msgs::msg::UUID>::value> {};

template<>
struct is_message<g1_interfaces::action::DualArm_GetResult_Request>
  : std::true_type {};

}  // namespace rosidl_generator_traits

// Include directives for member types
// Member 'result'
// already included above
// #include "g1_interfaces/action/detail/dual_arm__traits.hpp"

namespace g1_interfaces
{

namespace action
{

inline void to_flow_style_yaml(
  const DualArm_GetResult_Response & msg,
  std::ostream & out)
{
  out << "{";
  // member: status
  {
    out << "status: ";
    rosidl_generator_traits::value_to_yaml(msg.status, out);
    out << ", ";
  }

  // member: result
  {
    out << "result: ";
    to_flow_style_yaml(msg.result, out);
  }
  out << "}";
}  // NOLINT(readability/fn_size)

inline void to_block_style_yaml(
  const DualArm_GetResult_Response & msg,
  std::ostream & out, size_t indentation = 0)
{
  // member: status
  {
    if (indentation > 0) {
      out << std::string(indentation, ' ');
    }
    out << "status: ";
    rosidl_generator_traits::value_to_yaml(msg.status, out);
    out << "\n";
  }

  // member: result
  {
    if (indentation > 0) {
      out << std::string(indentation, ' ');
    }
    out << "result:\n";
    to_block_style_yaml(msg.result, out, indentation + 2);
  }
}  // NOLINT(readability/fn_size)

inline std::string to_yaml(const DualArm_GetResult_Response & msg, bool use_flow_style = false)
{
  std::ostringstream out;
  if (use_flow_style) {
    to_flow_style_yaml(msg, out);
  } else {
    to_block_style_yaml(msg, out);
  }
  return out.str();
}

}  // namespace action

}  // namespace g1_interfaces

namespace rosidl_generator_traits
{

[[deprecated("use g1_interfaces::action::to_block_style_yaml() instead")]]
inline void to_yaml(
  const g1_interfaces::action::DualArm_GetResult_Response & msg,
  std::ostream & out, size_t indentation = 0)
{
  g1_interfaces::action::to_block_style_yaml(msg, out, indentation);
}

[[deprecated("use g1_interfaces::action::to_yaml() instead")]]
inline std::string to_yaml(const g1_interfaces::action::DualArm_GetResult_Response & msg)
{
  return g1_interfaces::action::to_yaml(msg);
}

template<>
inline const char * data_type<g1_interfaces::action::DualArm_GetResult_Response>()
{
  return "g1_interfaces::action::DualArm_GetResult_Response";
}

template<>
inline const char * name<g1_interfaces::action::DualArm_GetResult_Response>()
{
  return "g1_interfaces/action/DualArm_GetResult_Response";
}

template<>
struct has_fixed_size<g1_interfaces::action::DualArm_GetResult_Response>
  : std::integral_constant<bool, has_fixed_size<g1_interfaces::action::DualArm_Result>::value> {};

template<>
struct has_bounded_size<g1_interfaces::action::DualArm_GetResult_Response>
  : std::integral_constant<bool, has_bounded_size<g1_interfaces::action::DualArm_Result>::value> {};

template<>
struct is_message<g1_interfaces::action::DualArm_GetResult_Response>
  : std::true_type {};

}  // namespace rosidl_generator_traits

namespace rosidl_generator_traits
{

template<>
inline const char * data_type<g1_interfaces::action::DualArm_GetResult>()
{
  return "g1_interfaces::action::DualArm_GetResult";
}

template<>
inline const char * name<g1_interfaces::action::DualArm_GetResult>()
{
  return "g1_interfaces/action/DualArm_GetResult";
}

template<>
struct has_fixed_size<g1_interfaces::action::DualArm_GetResult>
  : std::integral_constant<
    bool,
    has_fixed_size<g1_interfaces::action::DualArm_GetResult_Request>::value &&
    has_fixed_size<g1_interfaces::action::DualArm_GetResult_Response>::value
  >
{
};

template<>
struct has_bounded_size<g1_interfaces::action::DualArm_GetResult>
  : std::integral_constant<
    bool,
    has_bounded_size<g1_interfaces::action::DualArm_GetResult_Request>::value &&
    has_bounded_size<g1_interfaces::action::DualArm_GetResult_Response>::value
  >
{
};

template<>
struct is_service<g1_interfaces::action::DualArm_GetResult>
  : std::true_type
{
};

template<>
struct is_service_request<g1_interfaces::action::DualArm_GetResult_Request>
  : std::true_type
{
};

template<>
struct is_service_response<g1_interfaces::action::DualArm_GetResult_Response>
  : std::true_type
{
};

}  // namespace rosidl_generator_traits

// Include directives for member types
// Member 'goal_id'
// already included above
// #include "unique_identifier_msgs/msg/detail/uuid__traits.hpp"
// Member 'feedback'
// already included above
// #include "g1_interfaces/action/detail/dual_arm__traits.hpp"

namespace g1_interfaces
{

namespace action
{

inline void to_flow_style_yaml(
  const DualArm_FeedbackMessage & msg,
  std::ostream & out)
{
  out << "{";
  // member: goal_id
  {
    out << "goal_id: ";
    to_flow_style_yaml(msg.goal_id, out);
    out << ", ";
  }

  // member: feedback
  {
    out << "feedback: ";
    to_flow_style_yaml(msg.feedback, out);
  }
  out << "}";
}  // NOLINT(readability/fn_size)

inline void to_block_style_yaml(
  const DualArm_FeedbackMessage & msg,
  std::ostream & out, size_t indentation = 0)
{
  // member: goal_id
  {
    if (indentation > 0) {
      out << std::string(indentation, ' ');
    }
    out << "goal_id:\n";
    to_block_style_yaml(msg.goal_id, out, indentation + 2);
  }

  // member: feedback
  {
    if (indentation > 0) {
      out << std::string(indentation, ' ');
    }
    out << "feedback:\n";
    to_block_style_yaml(msg.feedback, out, indentation + 2);
  }
}  // NOLINT(readability/fn_size)

inline std::string to_yaml(const DualArm_FeedbackMessage & msg, bool use_flow_style = false)
{
  std::ostringstream out;
  if (use_flow_style) {
    to_flow_style_yaml(msg, out);
  } else {
    to_block_style_yaml(msg, out);
  }
  return out.str();
}

}  // namespace action

}  // namespace g1_interfaces

namespace rosidl_generator_traits
{

[[deprecated("use g1_interfaces::action::to_block_style_yaml() instead")]]
inline void to_yaml(
  const g1_interfaces::action::DualArm_FeedbackMessage & msg,
  std::ostream & out, size_t indentation = 0)
{
  g1_interfaces::action::to_block_style_yaml(msg, out, indentation);
}

[[deprecated("use g1_interfaces::action::to_yaml() instead")]]
inline std::string to_yaml(const g1_interfaces::action::DualArm_FeedbackMessage & msg)
{
  return g1_interfaces::action::to_yaml(msg);
}

template<>
inline const char * data_type<g1_interfaces::action::DualArm_FeedbackMessage>()
{
  return "g1_interfaces::action::DualArm_FeedbackMessage";
}

template<>
inline const char * name<g1_interfaces::action::DualArm_FeedbackMessage>()
{
  return "g1_interfaces/action/DualArm_FeedbackMessage";
}

template<>
struct has_fixed_size<g1_interfaces::action::DualArm_FeedbackMessage>
  : std::integral_constant<bool, has_fixed_size<g1_interfaces::action::DualArm_Feedback>::value && has_fixed_size<unique_identifier_msgs::msg::UUID>::value> {};

template<>
struct has_bounded_size<g1_interfaces::action::DualArm_FeedbackMessage>
  : std::integral_constant<bool, has_bounded_size<g1_interfaces::action::DualArm_Feedback>::value && has_bounded_size<unique_identifier_msgs::msg::UUID>::value> {};

template<>
struct is_message<g1_interfaces::action::DualArm_FeedbackMessage>
  : std::true_type {};

}  // namespace rosidl_generator_traits


namespace rosidl_generator_traits
{

template<>
struct is_action<g1_interfaces::action::DualArm>
  : std::true_type
{
};

template<>
struct is_action_goal<g1_interfaces::action::DualArm_Goal>
  : std::true_type
{
};

template<>
struct is_action_result<g1_interfaces::action::DualArm_Result>
  : std::true_type
{
};

template<>
struct is_action_feedback<g1_interfaces::action::DualArm_Feedback>
  : std::true_type
{
};

}  // namespace rosidl_generator_traits


#endif  // G1_INTERFACES__ACTION__DETAIL__DUAL_ARM__TRAITS_HPP_
