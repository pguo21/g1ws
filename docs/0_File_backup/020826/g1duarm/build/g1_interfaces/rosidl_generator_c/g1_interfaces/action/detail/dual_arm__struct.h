// NOLINT: This file starts with a BOM since it contain non-ASCII characters
// generated from rosidl_generator_c/resource/idl__struct.h.em
// with input from g1_interfaces:action/DualArm.idl
// generated code does not contain a copyright notice

#ifndef G1_INTERFACES__ACTION__DETAIL__DUAL_ARM__STRUCT_H_
#define G1_INTERFACES__ACTION__DETAIL__DUAL_ARM__STRUCT_H_

#ifdef __cplusplus
extern "C"
{
#endif

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>


// Constants defined in the message

// Include directives for member types
// Member 'header'
#include "std_msgs/msg/detail/header__struct.h"
// Member 'action_info_a'
// Member 'action_info_b'
#include "g1_interfaces/msg/detail/action_info__struct.h"
// Member 'action_comp'
#include "g1_interfaces/msg/detail/action_comp__struct.h"
// Member 'traj_data'
#include "g1_interfaces/msg/detail/traj_data__struct.h"

/// Struct defined in action/DualArm in the package g1_interfaces.
typedef struct g1_interfaces__action__DualArm_Goal
{
  /// ============ Goal ============
  /// 14DOF 融合轨迹
  std_msgs__msg__Header header;
  /// 物体 A (type_a) 的信息
  g1_interfaces__msg__ActionInfo action_info_a;
  /// 物体 B (type_b) 的信息
  g1_interfaces__msg__ActionInfo action_info_b;
  g1_interfaces__msg__ActionComp action_comp;
  /// 14DOF 融合轨迹 (joints 0-6 左臂, 7-13 右臂)
  g1_interfaces__msg__TrajData traj_data;
} g1_interfaces__action__DualArm_Goal;

// Struct for a sequence of g1_interfaces__action__DualArm_Goal.
typedef struct g1_interfaces__action__DualArm_Goal__Sequence
{
  g1_interfaces__action__DualArm_Goal * data;
  /// The number of valid items in data
  size_t size;
  /// The number of allocated items in data
  size_t capacity;
} g1_interfaces__action__DualArm_Goal__Sequence;


// Constants defined in the message

// Include directives for member types
// Member 'header'
// already included above
// #include "std_msgs/msg/detail/header__struct.h"
// Member 'action_info_a'
// Member 'action_info_b'
// already included above
// #include "g1_interfaces/msg/detail/action_info__struct.h"
// Member 'action_comp'
// already included above
// #include "g1_interfaces/msg/detail/action_comp__struct.h"
// Member 'execute_status'
#include "g1_interfaces/msg/detail/execute_status__struct.h"

/// Struct defined in action/DualArm in the package g1_interfaces.
typedef struct g1_interfaces__action__DualArm_Result
{
  std_msgs__msg__Header header;
  g1_interfaces__msg__ActionInfo action_info_a;
  g1_interfaces__msg__ActionInfo action_info_b;
  g1_interfaces__msg__ActionComp action_comp;
  /// 双臂整体执行状态
  g1_interfaces__msg__ExecuteStatus execute_status;
} g1_interfaces__action__DualArm_Result;

// Struct for a sequence of g1_interfaces__action__DualArm_Result.
typedef struct g1_interfaces__action__DualArm_Result__Sequence
{
  g1_interfaces__action__DualArm_Result * data;
  /// The number of valid items in data
  size_t size;
  /// The number of allocated items in data
  size_t capacity;
} g1_interfaces__action__DualArm_Result__Sequence;


// Constants defined in the message

// Include directives for member types
// Member 'header'
// already included above
// #include "std_msgs/msg/detail/header__struct.h"
// Member 'action_info_a'
// Member 'action_info_b'
// already included above
// #include "g1_interfaces/msg/detail/action_info__struct.h"
// Member 'action_comp'
// already included above
// #include "g1_interfaces/msg/detail/action_comp__struct.h"
// Member 'traj_status'
#include "g1_interfaces/msg/detail/traj_status__struct.h"

/// Struct defined in action/DualArm in the package g1_interfaces.
typedef struct g1_interfaces__action__DualArm_Feedback
{
  std_msgs__msg__Header header;
  g1_interfaces__msg__ActionInfo action_info_a;
  g1_interfaces__msg__ActionInfo action_info_b;
  g1_interfaces__msg__ActionComp action_comp;
  /// 14DOF 轨迹执行状态
  g1_interfaces__msg__TrajStatus traj_status;
} g1_interfaces__action__DualArm_Feedback;

// Struct for a sequence of g1_interfaces__action__DualArm_Feedback.
typedef struct g1_interfaces__action__DualArm_Feedback__Sequence
{
  g1_interfaces__action__DualArm_Feedback * data;
  /// The number of valid items in data
  size_t size;
  /// The number of allocated items in data
  size_t capacity;
} g1_interfaces__action__DualArm_Feedback__Sequence;


// Constants defined in the message

// Include directives for member types
// Member 'goal_id'
#include "unique_identifier_msgs/msg/detail/uuid__struct.h"
// Member 'goal'
#include "g1_interfaces/action/detail/dual_arm__struct.h"

/// Struct defined in action/DualArm in the package g1_interfaces.
typedef struct g1_interfaces__action__DualArm_SendGoal_Request
{
  unique_identifier_msgs__msg__UUID goal_id;
  g1_interfaces__action__DualArm_Goal goal;
} g1_interfaces__action__DualArm_SendGoal_Request;

// Struct for a sequence of g1_interfaces__action__DualArm_SendGoal_Request.
typedef struct g1_interfaces__action__DualArm_SendGoal_Request__Sequence
{
  g1_interfaces__action__DualArm_SendGoal_Request * data;
  /// The number of valid items in data
  size_t size;
  /// The number of allocated items in data
  size_t capacity;
} g1_interfaces__action__DualArm_SendGoal_Request__Sequence;


// Constants defined in the message

// Include directives for member types
// Member 'stamp'
#include "builtin_interfaces/msg/detail/time__struct.h"

/// Struct defined in action/DualArm in the package g1_interfaces.
typedef struct g1_interfaces__action__DualArm_SendGoal_Response
{
  bool accepted;
  builtin_interfaces__msg__Time stamp;
} g1_interfaces__action__DualArm_SendGoal_Response;

// Struct for a sequence of g1_interfaces__action__DualArm_SendGoal_Response.
typedef struct g1_interfaces__action__DualArm_SendGoal_Response__Sequence
{
  g1_interfaces__action__DualArm_SendGoal_Response * data;
  /// The number of valid items in data
  size_t size;
  /// The number of allocated items in data
  size_t capacity;
} g1_interfaces__action__DualArm_SendGoal_Response__Sequence;


// Constants defined in the message

// Include directives for member types
// Member 'goal_id'
// already included above
// #include "unique_identifier_msgs/msg/detail/uuid__struct.h"

/// Struct defined in action/DualArm in the package g1_interfaces.
typedef struct g1_interfaces__action__DualArm_GetResult_Request
{
  unique_identifier_msgs__msg__UUID goal_id;
} g1_interfaces__action__DualArm_GetResult_Request;

// Struct for a sequence of g1_interfaces__action__DualArm_GetResult_Request.
typedef struct g1_interfaces__action__DualArm_GetResult_Request__Sequence
{
  g1_interfaces__action__DualArm_GetResult_Request * data;
  /// The number of valid items in data
  size_t size;
  /// The number of allocated items in data
  size_t capacity;
} g1_interfaces__action__DualArm_GetResult_Request__Sequence;


// Constants defined in the message

// Include directives for member types
// Member 'result'
// already included above
// #include "g1_interfaces/action/detail/dual_arm__struct.h"

/// Struct defined in action/DualArm in the package g1_interfaces.
typedef struct g1_interfaces__action__DualArm_GetResult_Response
{
  int8_t status;
  g1_interfaces__action__DualArm_Result result;
} g1_interfaces__action__DualArm_GetResult_Response;

// Struct for a sequence of g1_interfaces__action__DualArm_GetResult_Response.
typedef struct g1_interfaces__action__DualArm_GetResult_Response__Sequence
{
  g1_interfaces__action__DualArm_GetResult_Response * data;
  /// The number of valid items in data
  size_t size;
  /// The number of allocated items in data
  size_t capacity;
} g1_interfaces__action__DualArm_GetResult_Response__Sequence;


// Constants defined in the message

// Include directives for member types
// Member 'goal_id'
// already included above
// #include "unique_identifier_msgs/msg/detail/uuid__struct.h"
// Member 'feedback'
// already included above
// #include "g1_interfaces/action/detail/dual_arm__struct.h"

/// Struct defined in action/DualArm in the package g1_interfaces.
typedef struct g1_interfaces__action__DualArm_FeedbackMessage
{
  unique_identifier_msgs__msg__UUID goal_id;
  g1_interfaces__action__DualArm_Feedback feedback;
} g1_interfaces__action__DualArm_FeedbackMessage;

// Struct for a sequence of g1_interfaces__action__DualArm_FeedbackMessage.
typedef struct g1_interfaces__action__DualArm_FeedbackMessage__Sequence
{
  g1_interfaces__action__DualArm_FeedbackMessage * data;
  /// The number of valid items in data
  size_t size;
  /// The number of allocated items in data
  size_t capacity;
} g1_interfaces__action__DualArm_FeedbackMessage__Sequence;

#ifdef __cplusplus
}
#endif

#endif  // G1_INTERFACES__ACTION__DETAIL__DUAL_ARM__STRUCT_H_
