// NOLINT: This file starts with a BOM since it contain non-ASCII characters
// generated from rosidl_generator_c/resource/idl__struct.h.em
// with input from g1_interfaces:action/ExecutionMotion.idl
// generated code does not contain a copyright notice

#ifndef G1_INTERFACES__ACTION__DETAIL__EXECUTION_MOTION__STRUCT_H_
#define G1_INTERFACES__ACTION__DETAIL__EXECUTION_MOTION__STRUCT_H_

#ifdef __cplusplus
extern "C"
{
#endif

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>


// Constants defined in the message

// Include directives for member types
// Member 'arm_num'
#include "rosidl_runtime_c/string.h"
// Member 'header_a'
// Member 'header_b'
#include "std_msgs/msg/detail/header__struct.h"
// Member 'plan_info_a'
// Member 'plan_info_b'
#include "g1_interfaces/msg/detail/plan_one_info__struct.h"

/// Struct defined in action/ExecutionMotion in the package g1_interfaces.
typedef struct g1_interfaces__action__ExecutionMotion_Goal
{
  /// ============ Goal ============
  /// 执行模式 (必填)
  /// "single" / "multi" - 单臂/双臂执行模式
  rosidl_runtime_c__String arm_num;
  /// type_A 槽位 - 主要执行目标 (arm_num=single/multi 时必填)
  std_msgs__msg__Header header_a;
  /// 第一个物体的 planINFO (包含 object_info, action_info, traj_id 等)
  g1_interfaces__msg__PlanOneInfo plan_info_a;
  /// type_B 槽位 - 第二执行目标 (仅 arm_num=multi 时有值)
  std_msgs__msg__Header header_b;
  /// 第二个物体的 planINFO (multi模式下的配对物体)
  g1_interfaces__msg__PlanOneInfo plan_info_b;
} g1_interfaces__action__ExecutionMotion_Goal;

// Struct for a sequence of g1_interfaces__action__ExecutionMotion_Goal.
typedef struct g1_interfaces__action__ExecutionMotion_Goal__Sequence
{
  g1_interfaces__action__ExecutionMotion_Goal * data;
  /// The number of valid items in data
  size_t size;
  /// The number of allocated items in data
  size_t capacity;
} g1_interfaces__action__ExecutionMotion_Goal__Sequence;


// Constants defined in the message

// Include directives for member types
// Member 'header_a'
// Member 'header_b'
// already included above
// #include "std_msgs/msg/detail/header__struct.h"
// Member 'execute_msg_a'
// Member 'execute_msg_b'
#include "g1_interfaces/msg/detail/execute_msg__struct.h"

/// Struct defined in action/ExecutionMotion in the package g1_interfaces.
typedef struct g1_interfaces__action__ExecutionMotion_Result
{
  std_msgs__msg__Header header_a;
  g1_interfaces__msg__ExecuteMsg execute_msg_a;
  std_msgs__msg__Header header_b;
  g1_interfaces__msg__ExecuteMsg execute_msg_b;
} g1_interfaces__action__ExecutionMotion_Result;

// Struct for a sequence of g1_interfaces__action__ExecutionMotion_Result.
typedef struct g1_interfaces__action__ExecutionMotion_Result__Sequence
{
  g1_interfaces__action__ExecutionMotion_Result * data;
  /// The number of valid items in data
  size_t size;
  /// The number of allocated items in data
  size_t capacity;
} g1_interfaces__action__ExecutionMotion_Result__Sequence;


// Constants defined in the message

// Include directives for member types
// Member 'header_a'
// Member 'header_b'
// already included above
// #include "std_msgs/msg/detail/header__struct.h"
// Member 'action_info_a'
// Member 'action_info_b'
#include "g1_interfaces/msg/detail/action_info__struct.h"
// Member 'action_comp_a'
// Member 'action_comp_b'
#include "g1_interfaces/msg/detail/action_comp__struct.h"
// Member 'execute_status_a'
// Member 'execute_status_b'
#include "g1_interfaces/msg/detail/execute_status__struct.h"

/// Struct defined in action/ExecutionMotion in the package g1_interfaces.
typedef struct g1_interfaces__action__ExecutionMotion_Feedback
{
  std_msgs__msg__Header header_a;
  g1_interfaces__msg__ActionInfo action_info_a;
  g1_interfaces__msg__ActionComp action_comp_a;
  g1_interfaces__msg__ExecuteStatus execute_status_a;
  std_msgs__msg__Header header_b;
  g1_interfaces__msg__ActionInfo action_info_b;
  g1_interfaces__msg__ActionComp action_comp_b;
  g1_interfaces__msg__ExecuteStatus execute_status_b;
} g1_interfaces__action__ExecutionMotion_Feedback;

// Struct for a sequence of g1_interfaces__action__ExecutionMotion_Feedback.
typedef struct g1_interfaces__action__ExecutionMotion_Feedback__Sequence
{
  g1_interfaces__action__ExecutionMotion_Feedback * data;
  /// The number of valid items in data
  size_t size;
  /// The number of allocated items in data
  size_t capacity;
} g1_interfaces__action__ExecutionMotion_Feedback__Sequence;


// Constants defined in the message

// Include directives for member types
// Member 'goal_id'
#include "unique_identifier_msgs/msg/detail/uuid__struct.h"
// Member 'goal'
#include "g1_interfaces/action/detail/execution_motion__struct.h"

/// Struct defined in action/ExecutionMotion in the package g1_interfaces.
typedef struct g1_interfaces__action__ExecutionMotion_SendGoal_Request
{
  unique_identifier_msgs__msg__UUID goal_id;
  g1_interfaces__action__ExecutionMotion_Goal goal;
} g1_interfaces__action__ExecutionMotion_SendGoal_Request;

// Struct for a sequence of g1_interfaces__action__ExecutionMotion_SendGoal_Request.
typedef struct g1_interfaces__action__ExecutionMotion_SendGoal_Request__Sequence
{
  g1_interfaces__action__ExecutionMotion_SendGoal_Request * data;
  /// The number of valid items in data
  size_t size;
  /// The number of allocated items in data
  size_t capacity;
} g1_interfaces__action__ExecutionMotion_SendGoal_Request__Sequence;


// Constants defined in the message

// Include directives for member types
// Member 'stamp'
#include "builtin_interfaces/msg/detail/time__struct.h"

/// Struct defined in action/ExecutionMotion in the package g1_interfaces.
typedef struct g1_interfaces__action__ExecutionMotion_SendGoal_Response
{
  bool accepted;
  builtin_interfaces__msg__Time stamp;
} g1_interfaces__action__ExecutionMotion_SendGoal_Response;

// Struct for a sequence of g1_interfaces__action__ExecutionMotion_SendGoal_Response.
typedef struct g1_interfaces__action__ExecutionMotion_SendGoal_Response__Sequence
{
  g1_interfaces__action__ExecutionMotion_SendGoal_Response * data;
  /// The number of valid items in data
  size_t size;
  /// The number of allocated items in data
  size_t capacity;
} g1_interfaces__action__ExecutionMotion_SendGoal_Response__Sequence;


// Constants defined in the message

// Include directives for member types
// Member 'goal_id'
// already included above
// #include "unique_identifier_msgs/msg/detail/uuid__struct.h"

/// Struct defined in action/ExecutionMotion in the package g1_interfaces.
typedef struct g1_interfaces__action__ExecutionMotion_GetResult_Request
{
  unique_identifier_msgs__msg__UUID goal_id;
} g1_interfaces__action__ExecutionMotion_GetResult_Request;

// Struct for a sequence of g1_interfaces__action__ExecutionMotion_GetResult_Request.
typedef struct g1_interfaces__action__ExecutionMotion_GetResult_Request__Sequence
{
  g1_interfaces__action__ExecutionMotion_GetResult_Request * data;
  /// The number of valid items in data
  size_t size;
  /// The number of allocated items in data
  size_t capacity;
} g1_interfaces__action__ExecutionMotion_GetResult_Request__Sequence;


// Constants defined in the message

// Include directives for member types
// Member 'result'
// already included above
// #include "g1_interfaces/action/detail/execution_motion__struct.h"

/// Struct defined in action/ExecutionMotion in the package g1_interfaces.
typedef struct g1_interfaces__action__ExecutionMotion_GetResult_Response
{
  int8_t status;
  g1_interfaces__action__ExecutionMotion_Result result;
} g1_interfaces__action__ExecutionMotion_GetResult_Response;

// Struct for a sequence of g1_interfaces__action__ExecutionMotion_GetResult_Response.
typedef struct g1_interfaces__action__ExecutionMotion_GetResult_Response__Sequence
{
  g1_interfaces__action__ExecutionMotion_GetResult_Response * data;
  /// The number of valid items in data
  size_t size;
  /// The number of allocated items in data
  size_t capacity;
} g1_interfaces__action__ExecutionMotion_GetResult_Response__Sequence;


// Constants defined in the message

// Include directives for member types
// Member 'goal_id'
// already included above
// #include "unique_identifier_msgs/msg/detail/uuid__struct.h"
// Member 'feedback'
// already included above
// #include "g1_interfaces/action/detail/execution_motion__struct.h"

/// Struct defined in action/ExecutionMotion in the package g1_interfaces.
typedef struct g1_interfaces__action__ExecutionMotion_FeedbackMessage
{
  unique_identifier_msgs__msg__UUID goal_id;
  g1_interfaces__action__ExecutionMotion_Feedback feedback;
} g1_interfaces__action__ExecutionMotion_FeedbackMessage;

// Struct for a sequence of g1_interfaces__action__ExecutionMotion_FeedbackMessage.
typedef struct g1_interfaces__action__ExecutionMotion_FeedbackMessage__Sequence
{
  g1_interfaces__action__ExecutionMotion_FeedbackMessage * data;
  /// The number of valid items in data
  size_t size;
  /// The number of allocated items in data
  size_t capacity;
} g1_interfaces__action__ExecutionMotion_FeedbackMessage__Sequence;

#ifdef __cplusplus
}
#endif

#endif  // G1_INTERFACES__ACTION__DETAIL__EXECUTION_MOTION__STRUCT_H_
