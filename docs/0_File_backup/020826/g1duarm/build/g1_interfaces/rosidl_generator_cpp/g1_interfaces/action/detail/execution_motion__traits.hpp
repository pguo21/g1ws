// generated from rosidl_generator_cpp/resource/idl__traits.hpp.em
// with input from g1_interfaces:action/ExecutionMotion.idl
// generated code does not contain a copyright notice

#ifndef G1_INTERFACES__ACTION__DETAIL__EXECUTION_MOTION__TRAITS_HPP_
#define G1_INTERFACES__ACTION__DETAIL__EXECUTION_MOTION__TRAITS_HPP_

#include <stdint.h>

#include <sstream>
#include <string>
#include <type_traits>

#include "g1_interfaces/action/detail/execution_motion__struct.hpp"
#include "rosidl_runtime_cpp/traits.hpp"

// Include directives for member types
// Member 'header_a'
// Member 'header_b'
#include "std_msgs/msg/detail/header__traits.hpp"
// Member 'plan_info_a'
// Member 'plan_info_b'
#include "g1_interfaces/msg/detail/plan_one_info__traits.hpp"

namespace g1_interfaces
{

namespace action
{

inline void to_flow_style_yaml(
  const ExecutionMotion_Goal & msg,
  std::ostream & out)
{
  out << "{";
  // member: arm_num
  {
    out << "arm_num: ";
    rosidl_generator_traits::value_to_yaml(msg.arm_num, out);
    out << ", ";
  }

  // member: header_a
  {
    out << "header_a: ";
    to_flow_style_yaml(msg.header_a, out);
    out << ", ";
  }

  // member: plan_info_a
  {
    out << "plan_info_a: ";
    to_flow_style_yaml(msg.plan_info_a, out);
    out << ", ";
  }

  // member: header_b
  {
    out << "header_b: ";
    to_flow_style_yaml(msg.header_b, out);
    out << ", ";
  }

  // member: plan_info_b
  {
    out << "plan_info_b: ";
    to_flow_style_yaml(msg.plan_info_b, out);
  }
  out << "}";
}  // NOLINT(readability/fn_size)

inline void to_block_style_yaml(
  const ExecutionMotion_Goal & msg,
  std::ostream & out, size_t indentation = 0)
{
  // member: arm_num
  {
    if (indentation > 0) {
      out << std::string(indentation, ' ');
    }
    out << "arm_num: ";
    rosidl_generator_traits::value_to_yaml(msg.arm_num, out);
    out << "\n";
  }

  // member: header_a
  {
    if (indentation > 0) {
      out << std::string(indentation, ' ');
    }
    out << "header_a:\n";
    to_block_style_yaml(msg.header_a, out, indentation + 2);
  }

  // member: plan_info_a
  {
    if (indentation > 0) {
      out << std::string(indentation, ' ');
    }
    out << "plan_info_a:\n";
    to_block_style_yaml(msg.plan_info_a, out, indentation + 2);
  }

  // member: header_b
  {
    if (indentation > 0) {
      out << std::string(indentation, ' ');
    }
    out << "header_b:\n";
    to_block_style_yaml(msg.header_b, out, indentation + 2);
  }

  // member: plan_info_b
  {
    if (indentation > 0) {
      out << std::string(indentation, ' ');
    }
    out << "plan_info_b:\n";
    to_block_style_yaml(msg.plan_info_b, out, indentation + 2);
  }
}  // NOLINT(readability/fn_size)

inline std::string to_yaml(const ExecutionMotion_Goal & msg, bool use_flow_style = false)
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
  const g1_interfaces::action::ExecutionMotion_Goal & msg,
  std::ostream & out, size_t indentation = 0)
{
  g1_interfaces::action::to_block_style_yaml(msg, out, indentation);
}

[[deprecated("use g1_interfaces::action::to_yaml() instead")]]
inline std::string to_yaml(const g1_interfaces::action::ExecutionMotion_Goal & msg)
{
  return g1_interfaces::action::to_yaml(msg);
}

template<>
inline const char * data_type<g1_interfaces::action::ExecutionMotion_Goal>()
{
  return "g1_interfaces::action::ExecutionMotion_Goal";
}

template<>
inline const char * name<g1_interfaces::action::ExecutionMotion_Goal>()
{
  return "g1_interfaces/action/ExecutionMotion_Goal";
}

template<>
struct has_fixed_size<g1_interfaces::action::ExecutionMotion_Goal>
  : std::integral_constant<bool, false> {};

template<>
struct has_bounded_size<g1_interfaces::action::ExecutionMotion_Goal>
  : std::integral_constant<bool, false> {};

template<>
struct is_message<g1_interfaces::action::ExecutionMotion_Goal>
  : std::true_type {};

}  // namespace rosidl_generator_traits

// Include directives for member types
// Member 'header_a'
// Member 'header_b'
// already included above
// #include "std_msgs/msg/detail/header__traits.hpp"
// Member 'execute_msg_a'
// Member 'execute_msg_b'
#include "g1_interfaces/msg/detail/execute_msg__traits.hpp"

namespace g1_interfaces
{

namespace action
{

inline void to_flow_style_yaml(
  const ExecutionMotion_Result & msg,
  std::ostream & out)
{
  out << "{";
  // member: header_a
  {
    out << "header_a: ";
    to_flow_style_yaml(msg.header_a, out);
    out << ", ";
  }

  // member: execute_msg_a
  {
    out << "execute_msg_a: ";
    to_flow_style_yaml(msg.execute_msg_a, out);
    out << ", ";
  }

  // member: header_b
  {
    out << "header_b: ";
    to_flow_style_yaml(msg.header_b, out);
    out << ", ";
  }

  // member: execute_msg_b
  {
    out << "execute_msg_b: ";
    to_flow_style_yaml(msg.execute_msg_b, out);
  }
  out << "}";
}  // NOLINT(readability/fn_size)

inline void to_block_style_yaml(
  const ExecutionMotion_Result & msg,
  std::ostream & out, size_t indentation = 0)
{
  // member: header_a
  {
    if (indentation > 0) {
      out << std::string(indentation, ' ');
    }
    out << "header_a:\n";
    to_block_style_yaml(msg.header_a, out, indentation + 2);
  }

  // member: execute_msg_a
  {
    if (indentation > 0) {
      out << std::string(indentation, ' ');
    }
    out << "execute_msg_a:\n";
    to_block_style_yaml(msg.execute_msg_a, out, indentation + 2);
  }

  // member: header_b
  {
    if (indentation > 0) {
      out << std::string(indentation, ' ');
    }
    out << "header_b:\n";
    to_block_style_yaml(msg.header_b, out, indentation + 2);
  }

  // member: execute_msg_b
  {
    if (indentation > 0) {
      out << std::string(indentation, ' ');
    }
    out << "execute_msg_b:\n";
    to_block_style_yaml(msg.execute_msg_b, out, indentation + 2);
  }
}  // NOLINT(readability/fn_size)

inline std::string to_yaml(const ExecutionMotion_Result & msg, bool use_flow_style = false)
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
  const g1_interfaces::action::ExecutionMotion_Result & msg,
  std::ostream & out, size_t indentation = 0)
{
  g1_interfaces::action::to_block_style_yaml(msg, out, indentation);
}

[[deprecated("use g1_interfaces::action::to_yaml() instead")]]
inline std::string to_yaml(const g1_interfaces::action::ExecutionMotion_Result & msg)
{
  return g1_interfaces::action::to_yaml(msg);
}

template<>
inline const char * data_type<g1_interfaces::action::ExecutionMotion_Result>()
{
  return "g1_interfaces::action::ExecutionMotion_Result";
}

template<>
inline const char * name<g1_interfaces::action::ExecutionMotion_Result>()
{
  return "g1_interfaces/action/ExecutionMotion_Result";
}

template<>
struct has_fixed_size<g1_interfaces::action::ExecutionMotion_Result>
  : std::integral_constant<bool, has_fixed_size<g1_interfaces::msg::ExecuteMsg>::value && has_fixed_size<std_msgs::msg::Header>::value> {};

template<>
struct has_bounded_size<g1_interfaces::action::ExecutionMotion_Result>
  : std::integral_constant<bool, has_bounded_size<g1_interfaces::msg::ExecuteMsg>::value && has_bounded_size<std_msgs::msg::Header>::value> {};

template<>
struct is_message<g1_interfaces::action::ExecutionMotion_Result>
  : std::true_type {};

}  // namespace rosidl_generator_traits

// Include directives for member types
// Member 'header_a'
// Member 'header_b'
// already included above
// #include "std_msgs/msg/detail/header__traits.hpp"
// Member 'action_info_a'
// Member 'action_info_b'
#include "g1_interfaces/msg/detail/action_info__traits.hpp"
// Member 'action_comp_a'
// Member 'action_comp_b'
#include "g1_interfaces/msg/detail/action_comp__traits.hpp"
// Member 'execute_status_a'
// Member 'execute_status_b'
#include "g1_interfaces/msg/detail/execute_status__traits.hpp"

namespace g1_interfaces
{

namespace action
{

inline void to_flow_style_yaml(
  const ExecutionMotion_Feedback & msg,
  std::ostream & out)
{
  out << "{";
  // member: header_a
  {
    out << "header_a: ";
    to_flow_style_yaml(msg.header_a, out);
    out << ", ";
  }

  // member: action_info_a
  {
    out << "action_info_a: ";
    to_flow_style_yaml(msg.action_info_a, out);
    out << ", ";
  }

  // member: action_comp_a
  {
    out << "action_comp_a: ";
    to_flow_style_yaml(msg.action_comp_a, out);
    out << ", ";
  }

  // member: execute_status_a
  {
    out << "execute_status_a: ";
    to_flow_style_yaml(msg.execute_status_a, out);
    out << ", ";
  }

  // member: header_b
  {
    out << "header_b: ";
    to_flow_style_yaml(msg.header_b, out);
    out << ", ";
  }

  // member: action_info_b
  {
    out << "action_info_b: ";
    to_flow_style_yaml(msg.action_info_b, out);
    out << ", ";
  }

  // member: action_comp_b
  {
    out << "action_comp_b: ";
    to_flow_style_yaml(msg.action_comp_b, out);
    out << ", ";
  }

  // member: execute_status_b
  {
    out << "execute_status_b: ";
    to_flow_style_yaml(msg.execute_status_b, out);
  }
  out << "}";
}  // NOLINT(readability/fn_size)

inline void to_block_style_yaml(
  const ExecutionMotion_Feedback & msg,
  std::ostream & out, size_t indentation = 0)
{
  // member: header_a
  {
    if (indentation > 0) {
      out << std::string(indentation, ' ');
    }
    out << "header_a:\n";
    to_block_style_yaml(msg.header_a, out, indentation + 2);
  }

  // member: action_info_a
  {
    if (indentation > 0) {
      out << std::string(indentation, ' ');
    }
    out << "action_info_a:\n";
    to_block_style_yaml(msg.action_info_a, out, indentation + 2);
  }

  // member: action_comp_a
  {
    if (indentation > 0) {
      out << std::string(indentation, ' ');
    }
    out << "action_comp_a:\n";
    to_block_style_yaml(msg.action_comp_a, out, indentation + 2);
  }

  // member: execute_status_a
  {
    if (indentation > 0) {
      out << std::string(indentation, ' ');
    }
    out << "execute_status_a:\n";
    to_block_style_yaml(msg.execute_status_a, out, indentation + 2);
  }

  // member: header_b
  {
    if (indentation > 0) {
      out << std::string(indentation, ' ');
    }
    out << "header_b:\n";
    to_block_style_yaml(msg.header_b, out, indentation + 2);
  }

  // member: action_info_b
  {
    if (indentation > 0) {
      out << std::string(indentation, ' ');
    }
    out << "action_info_b:\n";
    to_block_style_yaml(msg.action_info_b, out, indentation + 2);
  }

  // member: action_comp_b
  {
    if (indentation > 0) {
      out << std::string(indentation, ' ');
    }
    out << "action_comp_b:\n";
    to_block_style_yaml(msg.action_comp_b, out, indentation + 2);
  }

  // member: execute_status_b
  {
    if (indentation > 0) {
      out << std::string(indentation, ' ');
    }
    out << "execute_status_b:\n";
    to_block_style_yaml(msg.execute_status_b, out, indentation + 2);
  }
}  // NOLINT(readability/fn_size)

inline std::string to_yaml(const ExecutionMotion_Feedback & msg, bool use_flow_style = false)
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
  const g1_interfaces::action::ExecutionMotion_Feedback & msg,
  std::ostream & out, size_t indentation = 0)
{
  g1_interfaces::action::to_block_style_yaml(msg, out, indentation);
}

[[deprecated("use g1_interfaces::action::to_yaml() instead")]]
inline std::string to_yaml(const g1_interfaces::action::ExecutionMotion_Feedback & msg)
{
  return g1_interfaces::action::to_yaml(msg);
}

template<>
inline const char * data_type<g1_interfaces::action::ExecutionMotion_Feedback>()
{
  return "g1_interfaces::action::ExecutionMotion_Feedback";
}

template<>
inline const char * name<g1_interfaces::action::ExecutionMotion_Feedback>()
{
  return "g1_interfaces/action/ExecutionMotion_Feedback";
}

template<>
struct has_fixed_size<g1_interfaces::action::ExecutionMotion_Feedback>
  : std::integral_constant<bool, has_fixed_size<g1_interfaces::msg::ActionComp>::value && has_fixed_size<g1_interfaces::msg::ActionInfo>::value && has_fixed_size<g1_interfaces::msg::ExecuteStatus>::value && has_fixed_size<std_msgs::msg::Header>::value> {};

template<>
struct has_bounded_size<g1_interfaces::action::ExecutionMotion_Feedback>
  : std::integral_constant<bool, has_bounded_size<g1_interfaces::msg::ActionComp>::value && has_bounded_size<g1_interfaces::msg::ActionInfo>::value && has_bounded_size<g1_interfaces::msg::ExecuteStatus>::value && has_bounded_size<std_msgs::msg::Header>::value> {};

template<>
struct is_message<g1_interfaces::action::ExecutionMotion_Feedback>
  : std::true_type {};

}  // namespace rosidl_generator_traits

// Include directives for member types
// Member 'goal_id'
#include "unique_identifier_msgs/msg/detail/uuid__traits.hpp"
// Member 'goal'
#include "g1_interfaces/action/detail/execution_motion__traits.hpp"

namespace g1_interfaces
{

namespace action
{

inline void to_flow_style_yaml(
  const ExecutionMotion_SendGoal_Request & msg,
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
  const ExecutionMotion_SendGoal_Request & msg,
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

inline std::string to_yaml(const ExecutionMotion_SendGoal_Request & msg, bool use_flow_style = false)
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
  const g1_interfaces::action::ExecutionMotion_SendGoal_Request & msg,
  std::ostream & out, size_t indentation = 0)
{
  g1_interfaces::action::to_block_style_yaml(msg, out, indentation);
}

[[deprecated("use g1_interfaces::action::to_yaml() instead")]]
inline std::string to_yaml(const g1_interfaces::action::ExecutionMotion_SendGoal_Request & msg)
{
  return g1_interfaces::action::to_yaml(msg);
}

template<>
inline const char * data_type<g1_interfaces::action::ExecutionMotion_SendGoal_Request>()
{
  return "g1_interfaces::action::ExecutionMotion_SendGoal_Request";
}

template<>
inline const char * name<g1_interfaces::action::ExecutionMotion_SendGoal_Request>()
{
  return "g1_interfaces/action/ExecutionMotion_SendGoal_Request";
}

template<>
struct has_fixed_size<g1_interfaces::action::ExecutionMotion_SendGoal_Request>
  : std::integral_constant<bool, has_fixed_size<g1_interfaces::action::ExecutionMotion_Goal>::value && has_fixed_size<unique_identifier_msgs::msg::UUID>::value> {};

template<>
struct has_bounded_size<g1_interfaces::action::ExecutionMotion_SendGoal_Request>
  : std::integral_constant<bool, has_bounded_size<g1_interfaces::action::ExecutionMotion_Goal>::value && has_bounded_size<unique_identifier_msgs::msg::UUID>::value> {};

template<>
struct is_message<g1_interfaces::action::ExecutionMotion_SendGoal_Request>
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
  const ExecutionMotion_SendGoal_Response & msg,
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
  const ExecutionMotion_SendGoal_Response & msg,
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

inline std::string to_yaml(const ExecutionMotion_SendGoal_Response & msg, bool use_flow_style = false)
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
  const g1_interfaces::action::ExecutionMotion_SendGoal_Response & msg,
  std::ostream & out, size_t indentation = 0)
{
  g1_interfaces::action::to_block_style_yaml(msg, out, indentation);
}

[[deprecated("use g1_interfaces::action::to_yaml() instead")]]
inline std::string to_yaml(const g1_interfaces::action::ExecutionMotion_SendGoal_Response & msg)
{
  return g1_interfaces::action::to_yaml(msg);
}

template<>
inline const char * data_type<g1_interfaces::action::ExecutionMotion_SendGoal_Response>()
{
  return "g1_interfaces::action::ExecutionMotion_SendGoal_Response";
}

template<>
inline const char * name<g1_interfaces::action::ExecutionMotion_SendGoal_Response>()
{
  return "g1_interfaces/action/ExecutionMotion_SendGoal_Response";
}

template<>
struct has_fixed_size<g1_interfaces::action::ExecutionMotion_SendGoal_Response>
  : std::integral_constant<bool, has_fixed_size<builtin_interfaces::msg::Time>::value> {};

template<>
struct has_bounded_size<g1_interfaces::action::ExecutionMotion_SendGoal_Response>
  : std::integral_constant<bool, has_bounded_size<builtin_interfaces::msg::Time>::value> {};

template<>
struct is_message<g1_interfaces::action::ExecutionMotion_SendGoal_Response>
  : std::true_type {};

}  // namespace rosidl_generator_traits

namespace rosidl_generator_traits
{

template<>
inline const char * data_type<g1_interfaces::action::ExecutionMotion_SendGoal>()
{
  return "g1_interfaces::action::ExecutionMotion_SendGoal";
}

template<>
inline const char * name<g1_interfaces::action::ExecutionMotion_SendGoal>()
{
  return "g1_interfaces/action/ExecutionMotion_SendGoal";
}

template<>
struct has_fixed_size<g1_interfaces::action::ExecutionMotion_SendGoal>
  : std::integral_constant<
    bool,
    has_fixed_size<g1_interfaces::action::ExecutionMotion_SendGoal_Request>::value &&
    has_fixed_size<g1_interfaces::action::ExecutionMotion_SendGoal_Response>::value
  >
{
};

template<>
struct has_bounded_size<g1_interfaces::action::ExecutionMotion_SendGoal>
  : std::integral_constant<
    bool,
    has_bounded_size<g1_interfaces::action::ExecutionMotion_SendGoal_Request>::value &&
    has_bounded_size<g1_interfaces::action::ExecutionMotion_SendGoal_Response>::value
  >
{
};

template<>
struct is_service<g1_interfaces::action::ExecutionMotion_SendGoal>
  : std::true_type
{
};

template<>
struct is_service_request<g1_interfaces::action::ExecutionMotion_SendGoal_Request>
  : std::true_type
{
};

template<>
struct is_service_response<g1_interfaces::action::ExecutionMotion_SendGoal_Response>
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
  const ExecutionMotion_GetResult_Request & msg,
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
  const ExecutionMotion_GetResult_Request & msg,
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

inline std::string to_yaml(const ExecutionMotion_GetResult_Request & msg, bool use_flow_style = false)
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
  const g1_interfaces::action::ExecutionMotion_GetResult_Request & msg,
  std::ostream & out, size_t indentation = 0)
{
  g1_interfaces::action::to_block_style_yaml(msg, out, indentation);
}

[[deprecated("use g1_interfaces::action::to_yaml() instead")]]
inline std::string to_yaml(const g1_interfaces::action::ExecutionMotion_GetResult_Request & msg)
{
  return g1_interfaces::action::to_yaml(msg);
}

template<>
inline const char * data_type<g1_interfaces::action::ExecutionMotion_GetResult_Request>()
{
  return "g1_interfaces::action::ExecutionMotion_GetResult_Request";
}

template<>
inline const char * name<g1_interfaces::action::ExecutionMotion_GetResult_Request>()
{
  return "g1_interfaces/action/ExecutionMotion_GetResult_Request";
}

template<>
struct has_fixed_size<g1_interfaces::action::ExecutionMotion_GetResult_Request>
  : std::integral_constant<bool, has_fixed_size<unique_identifier_msgs::msg::UUID>::value> {};

template<>
struct has_bounded_size<g1_interfaces::action::ExecutionMotion_GetResult_Request>
  : std::integral_constant<bool, has_bounded_size<unique_identifier_msgs::msg::UUID>::value> {};

template<>
struct is_message<g1_interfaces::action::ExecutionMotion_GetResult_Request>
  : std::true_type {};

}  // namespace rosidl_generator_traits

// Include directives for member types
// Member 'result'
// already included above
// #include "g1_interfaces/action/detail/execution_motion__traits.hpp"

namespace g1_interfaces
{

namespace action
{

inline void to_flow_style_yaml(
  const ExecutionMotion_GetResult_Response & msg,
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
  const ExecutionMotion_GetResult_Response & msg,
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

inline std::string to_yaml(const ExecutionMotion_GetResult_Response & msg, bool use_flow_style = false)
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
  const g1_interfaces::action::ExecutionMotion_GetResult_Response & msg,
  std::ostream & out, size_t indentation = 0)
{
  g1_interfaces::action::to_block_style_yaml(msg, out, indentation);
}

[[deprecated("use g1_interfaces::action::to_yaml() instead")]]
inline std::string to_yaml(const g1_interfaces::action::ExecutionMotion_GetResult_Response & msg)
{
  return g1_interfaces::action::to_yaml(msg);
}

template<>
inline const char * data_type<g1_interfaces::action::ExecutionMotion_GetResult_Response>()
{
  return "g1_interfaces::action::ExecutionMotion_GetResult_Response";
}

template<>
inline const char * name<g1_interfaces::action::ExecutionMotion_GetResult_Response>()
{
  return "g1_interfaces/action/ExecutionMotion_GetResult_Response";
}

template<>
struct has_fixed_size<g1_interfaces::action::ExecutionMotion_GetResult_Response>
  : std::integral_constant<bool, has_fixed_size<g1_interfaces::action::ExecutionMotion_Result>::value> {};

template<>
struct has_bounded_size<g1_interfaces::action::ExecutionMotion_GetResult_Response>
  : std::integral_constant<bool, has_bounded_size<g1_interfaces::action::ExecutionMotion_Result>::value> {};

template<>
struct is_message<g1_interfaces::action::ExecutionMotion_GetResult_Response>
  : std::true_type {};

}  // namespace rosidl_generator_traits

namespace rosidl_generator_traits
{

template<>
inline const char * data_type<g1_interfaces::action::ExecutionMotion_GetResult>()
{
  return "g1_interfaces::action::ExecutionMotion_GetResult";
}

template<>
inline const char * name<g1_interfaces::action::ExecutionMotion_GetResult>()
{
  return "g1_interfaces/action/ExecutionMotion_GetResult";
}

template<>
struct has_fixed_size<g1_interfaces::action::ExecutionMotion_GetResult>
  : std::integral_constant<
    bool,
    has_fixed_size<g1_interfaces::action::ExecutionMotion_GetResult_Request>::value &&
    has_fixed_size<g1_interfaces::action::ExecutionMotion_GetResult_Response>::value
  >
{
};

template<>
struct has_bounded_size<g1_interfaces::action::ExecutionMotion_GetResult>
  : std::integral_constant<
    bool,
    has_bounded_size<g1_interfaces::action::ExecutionMotion_GetResult_Request>::value &&
    has_bounded_size<g1_interfaces::action::ExecutionMotion_GetResult_Response>::value
  >
{
};

template<>
struct is_service<g1_interfaces::action::ExecutionMotion_GetResult>
  : std::true_type
{
};

template<>
struct is_service_request<g1_interfaces::action::ExecutionMotion_GetResult_Request>
  : std::true_type
{
};

template<>
struct is_service_response<g1_interfaces::action::ExecutionMotion_GetResult_Response>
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
// #include "g1_interfaces/action/detail/execution_motion__traits.hpp"

namespace g1_interfaces
{

namespace action
{

inline void to_flow_style_yaml(
  const ExecutionMotion_FeedbackMessage & msg,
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
  const ExecutionMotion_FeedbackMessage & msg,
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

inline std::string to_yaml(const ExecutionMotion_FeedbackMessage & msg, bool use_flow_style = false)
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
  const g1_interfaces::action::ExecutionMotion_FeedbackMessage & msg,
  std::ostream & out, size_t indentation = 0)
{
  g1_interfaces::action::to_block_style_yaml(msg, out, indentation);
}

[[deprecated("use g1_interfaces::action::to_yaml() instead")]]
inline std::string to_yaml(const g1_interfaces::action::ExecutionMotion_FeedbackMessage & msg)
{
  return g1_interfaces::action::to_yaml(msg);
}

template<>
inline const char * data_type<g1_interfaces::action::ExecutionMotion_FeedbackMessage>()
{
  return "g1_interfaces::action::ExecutionMotion_FeedbackMessage";
}

template<>
inline const char * name<g1_interfaces::action::ExecutionMotion_FeedbackMessage>()
{
  return "g1_interfaces/action/ExecutionMotion_FeedbackMessage";
}

template<>
struct has_fixed_size<g1_interfaces::action::ExecutionMotion_FeedbackMessage>
  : std::integral_constant<bool, has_fixed_size<g1_interfaces::action::ExecutionMotion_Feedback>::value && has_fixed_size<unique_identifier_msgs::msg::UUID>::value> {};

template<>
struct has_bounded_size<g1_interfaces::action::ExecutionMotion_FeedbackMessage>
  : std::integral_constant<bool, has_bounded_size<g1_interfaces::action::ExecutionMotion_Feedback>::value && has_bounded_size<unique_identifier_msgs::msg::UUID>::value> {};

template<>
struct is_message<g1_interfaces::action::ExecutionMotion_FeedbackMessage>
  : std::true_type {};

}  // namespace rosidl_generator_traits


namespace rosidl_generator_traits
{

template<>
struct is_action<g1_interfaces::action::ExecutionMotion>
  : std::true_type
{
};

template<>
struct is_action_goal<g1_interfaces::action::ExecutionMotion_Goal>
  : std::true_type
{
};

template<>
struct is_action_result<g1_interfaces::action::ExecutionMotion_Result>
  : std::true_type
{
};

template<>
struct is_action_feedback<g1_interfaces::action::ExecutionMotion_Feedback>
  : std::true_type
{
};

}  // namespace rosidl_generator_traits


#endif  // G1_INTERFACES__ACTION__DETAIL__EXECUTION_MOTION__TRAITS_HPP_
