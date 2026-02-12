// generated from rosidl_generator_cpp/resource/idl__traits.hpp.em
// with input from g1_interfaces:action/StrategyTask.idl
// generated code does not contain a copyright notice

#ifndef G1_INTERFACES__ACTION__DETAIL__STRATEGY_TASK__TRAITS_HPP_
#define G1_INTERFACES__ACTION__DETAIL__STRATEGY_TASK__TRAITS_HPP_

#include <stdint.h>

#include <sstream>
#include <string>
#include <type_traits>

#include "g1_interfaces/action/detail/strategy_task__struct.hpp"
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

namespace action
{

inline void to_flow_style_yaml(
  const StrategyTask_Goal & msg,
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
  const StrategyTask_Goal & msg,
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

inline std::string to_yaml(const StrategyTask_Goal & msg, bool use_flow_style = false)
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
  const g1_interfaces::action::StrategyTask_Goal & msg,
  std::ostream & out, size_t indentation = 0)
{
  g1_interfaces::action::to_block_style_yaml(msg, out, indentation);
}

[[deprecated("use g1_interfaces::action::to_yaml() instead")]]
inline std::string to_yaml(const g1_interfaces::action::StrategyTask_Goal & msg)
{
  return g1_interfaces::action::to_yaml(msg);
}

template<>
inline const char * data_type<g1_interfaces::action::StrategyTask_Goal>()
{
  return "g1_interfaces::action::StrategyTask_Goal";
}

template<>
inline const char * name<g1_interfaces::action::StrategyTask_Goal>()
{
  return "g1_interfaces/action/StrategyTask_Goal";
}

template<>
struct has_fixed_size<g1_interfaces::action::StrategyTask_Goal>
  : std::integral_constant<bool, false> {};

template<>
struct has_bounded_size<g1_interfaces::action::StrategyTask_Goal>
  : std::integral_constant<bool, false> {};

template<>
struct is_message<g1_interfaces::action::StrategyTask_Goal>
  : std::true_type {};

}  // namespace rosidl_generator_traits

// Include directives for member types
// Member 'header'
// already included above
// #include "std_msgs/msg/detail/header__traits.hpp"
// Member 'action_info'
#include "g1_interfaces/msg/detail/action_info__traits.hpp"
// Member 'action_comp'
#include "g1_interfaces/msg/detail/action_comp__traits.hpp"
// Member 'task_status'
#include "g1_interfaces/msg/detail/task_status__traits.hpp"

namespace g1_interfaces
{

namespace action
{

inline void to_flow_style_yaml(
  const StrategyTask_Result & msg,
  std::ostream & out)
{
  out << "{";
  // member: header
  {
    out << "header: ";
    to_flow_style_yaml(msg.header, out);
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

  // member: task_module
  {
    out << "task_module: ";
    rosidl_generator_traits::value_to_yaml(msg.task_module, out);
    out << ", ";
  }

  // member: task_status
  {
    out << "task_status: ";
    to_flow_style_yaml(msg.task_status, out);
  }
  out << "}";
}  // NOLINT(readability/fn_size)

inline void to_block_style_yaml(
  const StrategyTask_Result & msg,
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

  // member: task_module
  {
    if (indentation > 0) {
      out << std::string(indentation, ' ');
    }
    out << "task_module: ";
    rosidl_generator_traits::value_to_yaml(msg.task_module, out);
    out << "\n";
  }

  // member: task_status
  {
    if (indentation > 0) {
      out << std::string(indentation, ' ');
    }
    out << "task_status:\n";
    to_block_style_yaml(msg.task_status, out, indentation + 2);
  }
}  // NOLINT(readability/fn_size)

inline std::string to_yaml(const StrategyTask_Result & msg, bool use_flow_style = false)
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
  const g1_interfaces::action::StrategyTask_Result & msg,
  std::ostream & out, size_t indentation = 0)
{
  g1_interfaces::action::to_block_style_yaml(msg, out, indentation);
}

[[deprecated("use g1_interfaces::action::to_yaml() instead")]]
inline std::string to_yaml(const g1_interfaces::action::StrategyTask_Result & msg)
{
  return g1_interfaces::action::to_yaml(msg);
}

template<>
inline const char * data_type<g1_interfaces::action::StrategyTask_Result>()
{
  return "g1_interfaces::action::StrategyTask_Result";
}

template<>
inline const char * name<g1_interfaces::action::StrategyTask_Result>()
{
  return "g1_interfaces/action/StrategyTask_Result";
}

template<>
struct has_fixed_size<g1_interfaces::action::StrategyTask_Result>
  : std::integral_constant<bool, false> {};

template<>
struct has_bounded_size<g1_interfaces::action::StrategyTask_Result>
  : std::integral_constant<bool, false> {};

template<>
struct is_message<g1_interfaces::action::StrategyTask_Result>
  : std::true_type {};

}  // namespace rosidl_generator_traits

// Include directives for member types
// Member 'header'
// already included above
// #include "std_msgs/msg/detail/header__traits.hpp"
// Member 'action_info'
// already included above
// #include "g1_interfaces/msg/detail/action_info__traits.hpp"
// Member 'action_comp'
// already included above
// #include "g1_interfaces/msg/detail/action_comp__traits.hpp"
// Member 'task_status'
// already included above
// #include "g1_interfaces/msg/detail/task_status__traits.hpp"

namespace g1_interfaces
{

namespace action
{

inline void to_flow_style_yaml(
  const StrategyTask_Feedback & msg,
  std::ostream & out)
{
  out << "{";
  // member: header
  {
    out << "header: ";
    to_flow_style_yaml(msg.header, out);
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

  // member: task_module
  {
    out << "task_module: ";
    rosidl_generator_traits::value_to_yaml(msg.task_module, out);
    out << ", ";
  }

  // member: task_status
  {
    out << "task_status: ";
    to_flow_style_yaml(msg.task_status, out);
  }
  out << "}";
}  // NOLINT(readability/fn_size)

inline void to_block_style_yaml(
  const StrategyTask_Feedback & msg,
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

  // member: task_module
  {
    if (indentation > 0) {
      out << std::string(indentation, ' ');
    }
    out << "task_module: ";
    rosidl_generator_traits::value_to_yaml(msg.task_module, out);
    out << "\n";
  }

  // member: task_status
  {
    if (indentation > 0) {
      out << std::string(indentation, ' ');
    }
    out << "task_status:\n";
    to_block_style_yaml(msg.task_status, out, indentation + 2);
  }
}  // NOLINT(readability/fn_size)

inline std::string to_yaml(const StrategyTask_Feedback & msg, bool use_flow_style = false)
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
  const g1_interfaces::action::StrategyTask_Feedback & msg,
  std::ostream & out, size_t indentation = 0)
{
  g1_interfaces::action::to_block_style_yaml(msg, out, indentation);
}

[[deprecated("use g1_interfaces::action::to_yaml() instead")]]
inline std::string to_yaml(const g1_interfaces::action::StrategyTask_Feedback & msg)
{
  return g1_interfaces::action::to_yaml(msg);
}

template<>
inline const char * data_type<g1_interfaces::action::StrategyTask_Feedback>()
{
  return "g1_interfaces::action::StrategyTask_Feedback";
}

template<>
inline const char * name<g1_interfaces::action::StrategyTask_Feedback>()
{
  return "g1_interfaces/action/StrategyTask_Feedback";
}

template<>
struct has_fixed_size<g1_interfaces::action::StrategyTask_Feedback>
  : std::integral_constant<bool, false> {};

template<>
struct has_bounded_size<g1_interfaces::action::StrategyTask_Feedback>
  : std::integral_constant<bool, false> {};

template<>
struct is_message<g1_interfaces::action::StrategyTask_Feedback>
  : std::true_type {};

}  // namespace rosidl_generator_traits

// Include directives for member types
// Member 'goal_id'
#include "unique_identifier_msgs/msg/detail/uuid__traits.hpp"
// Member 'goal'
#include "g1_interfaces/action/detail/strategy_task__traits.hpp"

namespace g1_interfaces
{

namespace action
{

inline void to_flow_style_yaml(
  const StrategyTask_SendGoal_Request & msg,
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
  const StrategyTask_SendGoal_Request & msg,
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

inline std::string to_yaml(const StrategyTask_SendGoal_Request & msg, bool use_flow_style = false)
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
  const g1_interfaces::action::StrategyTask_SendGoal_Request & msg,
  std::ostream & out, size_t indentation = 0)
{
  g1_interfaces::action::to_block_style_yaml(msg, out, indentation);
}

[[deprecated("use g1_interfaces::action::to_yaml() instead")]]
inline std::string to_yaml(const g1_interfaces::action::StrategyTask_SendGoal_Request & msg)
{
  return g1_interfaces::action::to_yaml(msg);
}

template<>
inline const char * data_type<g1_interfaces::action::StrategyTask_SendGoal_Request>()
{
  return "g1_interfaces::action::StrategyTask_SendGoal_Request";
}

template<>
inline const char * name<g1_interfaces::action::StrategyTask_SendGoal_Request>()
{
  return "g1_interfaces/action/StrategyTask_SendGoal_Request";
}

template<>
struct has_fixed_size<g1_interfaces::action::StrategyTask_SendGoal_Request>
  : std::integral_constant<bool, has_fixed_size<g1_interfaces::action::StrategyTask_Goal>::value && has_fixed_size<unique_identifier_msgs::msg::UUID>::value> {};

template<>
struct has_bounded_size<g1_interfaces::action::StrategyTask_SendGoal_Request>
  : std::integral_constant<bool, has_bounded_size<g1_interfaces::action::StrategyTask_Goal>::value && has_bounded_size<unique_identifier_msgs::msg::UUID>::value> {};

template<>
struct is_message<g1_interfaces::action::StrategyTask_SendGoal_Request>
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
  const StrategyTask_SendGoal_Response & msg,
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
  const StrategyTask_SendGoal_Response & msg,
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

inline std::string to_yaml(const StrategyTask_SendGoal_Response & msg, bool use_flow_style = false)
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
  const g1_interfaces::action::StrategyTask_SendGoal_Response & msg,
  std::ostream & out, size_t indentation = 0)
{
  g1_interfaces::action::to_block_style_yaml(msg, out, indentation);
}

[[deprecated("use g1_interfaces::action::to_yaml() instead")]]
inline std::string to_yaml(const g1_interfaces::action::StrategyTask_SendGoal_Response & msg)
{
  return g1_interfaces::action::to_yaml(msg);
}

template<>
inline const char * data_type<g1_interfaces::action::StrategyTask_SendGoal_Response>()
{
  return "g1_interfaces::action::StrategyTask_SendGoal_Response";
}

template<>
inline const char * name<g1_interfaces::action::StrategyTask_SendGoal_Response>()
{
  return "g1_interfaces/action/StrategyTask_SendGoal_Response";
}

template<>
struct has_fixed_size<g1_interfaces::action::StrategyTask_SendGoal_Response>
  : std::integral_constant<bool, has_fixed_size<builtin_interfaces::msg::Time>::value> {};

template<>
struct has_bounded_size<g1_interfaces::action::StrategyTask_SendGoal_Response>
  : std::integral_constant<bool, has_bounded_size<builtin_interfaces::msg::Time>::value> {};

template<>
struct is_message<g1_interfaces::action::StrategyTask_SendGoal_Response>
  : std::true_type {};

}  // namespace rosidl_generator_traits

namespace rosidl_generator_traits
{

template<>
inline const char * data_type<g1_interfaces::action::StrategyTask_SendGoal>()
{
  return "g1_interfaces::action::StrategyTask_SendGoal";
}

template<>
inline const char * name<g1_interfaces::action::StrategyTask_SendGoal>()
{
  return "g1_interfaces/action/StrategyTask_SendGoal";
}

template<>
struct has_fixed_size<g1_interfaces::action::StrategyTask_SendGoal>
  : std::integral_constant<
    bool,
    has_fixed_size<g1_interfaces::action::StrategyTask_SendGoal_Request>::value &&
    has_fixed_size<g1_interfaces::action::StrategyTask_SendGoal_Response>::value
  >
{
};

template<>
struct has_bounded_size<g1_interfaces::action::StrategyTask_SendGoal>
  : std::integral_constant<
    bool,
    has_bounded_size<g1_interfaces::action::StrategyTask_SendGoal_Request>::value &&
    has_bounded_size<g1_interfaces::action::StrategyTask_SendGoal_Response>::value
  >
{
};

template<>
struct is_service<g1_interfaces::action::StrategyTask_SendGoal>
  : std::true_type
{
};

template<>
struct is_service_request<g1_interfaces::action::StrategyTask_SendGoal_Request>
  : std::true_type
{
};

template<>
struct is_service_response<g1_interfaces::action::StrategyTask_SendGoal_Response>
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
  const StrategyTask_GetResult_Request & msg,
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
  const StrategyTask_GetResult_Request & msg,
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

inline std::string to_yaml(const StrategyTask_GetResult_Request & msg, bool use_flow_style = false)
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
  const g1_interfaces::action::StrategyTask_GetResult_Request & msg,
  std::ostream & out, size_t indentation = 0)
{
  g1_interfaces::action::to_block_style_yaml(msg, out, indentation);
}

[[deprecated("use g1_interfaces::action::to_yaml() instead")]]
inline std::string to_yaml(const g1_interfaces::action::StrategyTask_GetResult_Request & msg)
{
  return g1_interfaces::action::to_yaml(msg);
}

template<>
inline const char * data_type<g1_interfaces::action::StrategyTask_GetResult_Request>()
{
  return "g1_interfaces::action::StrategyTask_GetResult_Request";
}

template<>
inline const char * name<g1_interfaces::action::StrategyTask_GetResult_Request>()
{
  return "g1_interfaces/action/StrategyTask_GetResult_Request";
}

template<>
struct has_fixed_size<g1_interfaces::action::StrategyTask_GetResult_Request>
  : std::integral_constant<bool, has_fixed_size<unique_identifier_msgs::msg::UUID>::value> {};

template<>
struct has_bounded_size<g1_interfaces::action::StrategyTask_GetResult_Request>
  : std::integral_constant<bool, has_bounded_size<unique_identifier_msgs::msg::UUID>::value> {};

template<>
struct is_message<g1_interfaces::action::StrategyTask_GetResult_Request>
  : std::true_type {};

}  // namespace rosidl_generator_traits

// Include directives for member types
// Member 'result'
// already included above
// #include "g1_interfaces/action/detail/strategy_task__traits.hpp"

namespace g1_interfaces
{

namespace action
{

inline void to_flow_style_yaml(
  const StrategyTask_GetResult_Response & msg,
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
  const StrategyTask_GetResult_Response & msg,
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

inline std::string to_yaml(const StrategyTask_GetResult_Response & msg, bool use_flow_style = false)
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
  const g1_interfaces::action::StrategyTask_GetResult_Response & msg,
  std::ostream & out, size_t indentation = 0)
{
  g1_interfaces::action::to_block_style_yaml(msg, out, indentation);
}

[[deprecated("use g1_interfaces::action::to_yaml() instead")]]
inline std::string to_yaml(const g1_interfaces::action::StrategyTask_GetResult_Response & msg)
{
  return g1_interfaces::action::to_yaml(msg);
}

template<>
inline const char * data_type<g1_interfaces::action::StrategyTask_GetResult_Response>()
{
  return "g1_interfaces::action::StrategyTask_GetResult_Response";
}

template<>
inline const char * name<g1_interfaces::action::StrategyTask_GetResult_Response>()
{
  return "g1_interfaces/action/StrategyTask_GetResult_Response";
}

template<>
struct has_fixed_size<g1_interfaces::action::StrategyTask_GetResult_Response>
  : std::integral_constant<bool, has_fixed_size<g1_interfaces::action::StrategyTask_Result>::value> {};

template<>
struct has_bounded_size<g1_interfaces::action::StrategyTask_GetResult_Response>
  : std::integral_constant<bool, has_bounded_size<g1_interfaces::action::StrategyTask_Result>::value> {};

template<>
struct is_message<g1_interfaces::action::StrategyTask_GetResult_Response>
  : std::true_type {};

}  // namespace rosidl_generator_traits

namespace rosidl_generator_traits
{

template<>
inline const char * data_type<g1_interfaces::action::StrategyTask_GetResult>()
{
  return "g1_interfaces::action::StrategyTask_GetResult";
}

template<>
inline const char * name<g1_interfaces::action::StrategyTask_GetResult>()
{
  return "g1_interfaces/action/StrategyTask_GetResult";
}

template<>
struct has_fixed_size<g1_interfaces::action::StrategyTask_GetResult>
  : std::integral_constant<
    bool,
    has_fixed_size<g1_interfaces::action::StrategyTask_GetResult_Request>::value &&
    has_fixed_size<g1_interfaces::action::StrategyTask_GetResult_Response>::value
  >
{
};

template<>
struct has_bounded_size<g1_interfaces::action::StrategyTask_GetResult>
  : std::integral_constant<
    bool,
    has_bounded_size<g1_interfaces::action::StrategyTask_GetResult_Request>::value &&
    has_bounded_size<g1_interfaces::action::StrategyTask_GetResult_Response>::value
  >
{
};

template<>
struct is_service<g1_interfaces::action::StrategyTask_GetResult>
  : std::true_type
{
};

template<>
struct is_service_request<g1_interfaces::action::StrategyTask_GetResult_Request>
  : std::true_type
{
};

template<>
struct is_service_response<g1_interfaces::action::StrategyTask_GetResult_Response>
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
// #include "g1_interfaces/action/detail/strategy_task__traits.hpp"

namespace g1_interfaces
{

namespace action
{

inline void to_flow_style_yaml(
  const StrategyTask_FeedbackMessage & msg,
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
  const StrategyTask_FeedbackMessage & msg,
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

inline std::string to_yaml(const StrategyTask_FeedbackMessage & msg, bool use_flow_style = false)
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
  const g1_interfaces::action::StrategyTask_FeedbackMessage & msg,
  std::ostream & out, size_t indentation = 0)
{
  g1_interfaces::action::to_block_style_yaml(msg, out, indentation);
}

[[deprecated("use g1_interfaces::action::to_yaml() instead")]]
inline std::string to_yaml(const g1_interfaces::action::StrategyTask_FeedbackMessage & msg)
{
  return g1_interfaces::action::to_yaml(msg);
}

template<>
inline const char * data_type<g1_interfaces::action::StrategyTask_FeedbackMessage>()
{
  return "g1_interfaces::action::StrategyTask_FeedbackMessage";
}

template<>
inline const char * name<g1_interfaces::action::StrategyTask_FeedbackMessage>()
{
  return "g1_interfaces/action/StrategyTask_FeedbackMessage";
}

template<>
struct has_fixed_size<g1_interfaces::action::StrategyTask_FeedbackMessage>
  : std::integral_constant<bool, has_fixed_size<g1_interfaces::action::StrategyTask_Feedback>::value && has_fixed_size<unique_identifier_msgs::msg::UUID>::value> {};

template<>
struct has_bounded_size<g1_interfaces::action::StrategyTask_FeedbackMessage>
  : std::integral_constant<bool, has_bounded_size<g1_interfaces::action::StrategyTask_Feedback>::value && has_bounded_size<unique_identifier_msgs::msg::UUID>::value> {};

template<>
struct is_message<g1_interfaces::action::StrategyTask_FeedbackMessage>
  : std::true_type {};

}  // namespace rosidl_generator_traits


namespace rosidl_generator_traits
{

template<>
struct is_action<g1_interfaces::action::StrategyTask>
  : std::true_type
{
};

template<>
struct is_action_goal<g1_interfaces::action::StrategyTask_Goal>
  : std::true_type
{
};

template<>
struct is_action_result<g1_interfaces::action::StrategyTask_Result>
  : std::true_type
{
};

template<>
struct is_action_feedback<g1_interfaces::action::StrategyTask_Feedback>
  : std::true_type
{
};

}  // namespace rosidl_generator_traits


#endif  // G1_INTERFACES__ACTION__DETAIL__STRATEGY_TASK__TRAITS_HPP_
