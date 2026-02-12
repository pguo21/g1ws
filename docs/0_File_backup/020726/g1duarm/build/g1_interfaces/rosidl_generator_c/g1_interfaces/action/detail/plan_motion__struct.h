// NOLINT: This file starts with a BOM since it contain non-ASCII characters
// generated from rosidl_generator_c/resource/idl__struct.h.em
// with input from g1_interfaces:action/PlanMotion.idl
// generated code does not contain a copyright notice

#ifndef G1_INTERFACES__ACTION__DETAIL__PLAN_MOTION__STRUCT_H_
#define G1_INTERFACES__ACTION__DETAIL__PLAN_MOTION__STRUCT_H_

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
// Member 'action_info'
#include "g1_interfaces/msg/detail/action_info__struct.h"
// Member 'action_comp'
#include "g1_interfaces/msg/detail/action_comp__struct.h"
// Member 'plan_target'
#include "g1_interfaces/msg/detail/plan_target__struct.h"
// Member 'arm_num'
#include "rosidl_runtime_c/string.h"

/// Struct defined in action/PlanMotion in the package g1_interfaces.
typedef struct g1_interfaces__action__PlanMotion_Goal
{
  std_msgs__msg__Header header;
  g1_interfaces__msg__ActionInfo action_info;
  g1_interfaces__msg__ActionComp action_comp;
  g1_interfaces__msg__PlanTarget__Sequence plan_target;
  /// 继承自interface layer
  /// "single" - 单臂执行 (plan_target 包含1个物体)
  /// "multi" - 双臂执行 (plan_target 包含2个物体，通过 arm 字段区分左/右臂)
  rosidl_runtime_c__String arm_num;
} g1_interfaces__action__PlanMotion_Goal;

// Struct for a sequence of g1_interfaces__action__PlanMotion_Goal.
typedef struct g1_interfaces__action__PlanMotion_Goal__Sequence
{
  g1_interfaces__action__PlanMotion_Goal * data;
  /// The number of valid items in data
  size_t size;
  /// The number of allocated items in data
  size_t capacity;
} g1_interfaces__action__PlanMotion_Goal__Sequence;


// Constants defined in the message

// Include directives for member types
// Member 'header'
// already included above
// #include "std_msgs/msg/detail/header__struct.h"
// Member 'action_info'
// already included above
// #include "g1_interfaces/msg/detail/action_info__struct.h"
// Member 'object_ik_sorted'
#include "g1_interfaces/msg/detail/object_ik_sorted__struct.h"
// Member 'plan_msg'
#include "g1_interfaces/msg/detail/plan_msg__struct.h"
// Member 'plan_info'
#include "g1_interfaces/msg/detail/plan_one_info__struct.h"

/// Struct defined in action/PlanMotion in the package g1_interfaces.
typedef struct g1_interfaces__action__PlanMotion_Result
{
  std_msgs__msg__Header header;
  g1_interfaces__msg__ActionInfo action_info;
  g1_interfaces__msg__ObjectIKSorted__Sequence object_ik_sorted;
  g1_interfaces__msg__PlanMsg__Sequence plan_msg;
  /// 规划结果的 planINFO (包含 traj_id 等索引信息)
  g1_interfaces__msg__PlanOneInfo__Sequence plan_info;
} g1_interfaces__action__PlanMotion_Result;

// Struct for a sequence of g1_interfaces__action__PlanMotion_Result.
typedef struct g1_interfaces__action__PlanMotion_Result__Sequence
{
  g1_interfaces__action__PlanMotion_Result * data;
  /// The number of valid items in data
  size_t size;
  /// The number of allocated items in data
  size_t capacity;
} g1_interfaces__action__PlanMotion_Result__Sequence;


// Constants defined in the message

// Include directives for member types
// Member 'header'
// already included above
// #include "std_msgs/msg/detail/header__struct.h"
// Member 'action_info'
// already included above
// #include "g1_interfaces/msg/detail/action_info__struct.h"
// Member 'action_comp'
// already included above
// #include "g1_interfaces/msg/detail/action_comp__struct.h"
// Member 'plan_status'
#include "g1_interfaces/msg/detail/plan_status__struct.h"

/// Struct defined in action/PlanMotion in the package g1_interfaces.
typedef struct g1_interfaces__action__PlanMotion_Feedback
{
  std_msgs__msg__Header header;
  g1_interfaces__msg__ActionInfo action_info;
  g1_interfaces__msg__ActionComp action_comp;
  g1_interfaces__msg__PlanStatus plan_status;
} g1_interfaces__action__PlanMotion_Feedback;

// Struct for a sequence of g1_interfaces__action__PlanMotion_Feedback.
typedef struct g1_interfaces__action__PlanMotion_Feedback__Sequence
{
  g1_interfaces__action__PlanMotion_Feedback * data;
  /// The number of valid items in data
  size_t size;
  /// The number of allocated items in data
  size_t capacity;
} g1_interfaces__action__PlanMotion_Feedback__Sequence;


// Constants defined in the message

// Include directives for member types
// Member 'goal_id'
#include "unique_identifier_msgs/msg/detail/uuid__struct.h"
// Member 'goal'
#include "g1_interfaces/action/detail/plan_motion__struct.h"

/// Struct defined in action/PlanMotion in the package g1_interfaces.
typedef struct g1_interfaces__action__PlanMotion_SendGoal_Request
{
  unique_identifier_msgs__msg__UUID goal_id;
  g1_interfaces__action__PlanMotion_Goal goal;
} g1_interfaces__action__PlanMotion_SendGoal_Request;

// Struct for a sequence of g1_interfaces__action__PlanMotion_SendGoal_Request.
typedef struct g1_interfaces__action__PlanMotion_SendGoal_Request__Sequence
{
  g1_interfaces__action__PlanMotion_SendGoal_Request * data;
  /// The number of valid items in data
  size_t size;
  /// The number of allocated items in data
  size_t capacity;
} g1_interfaces__action__PlanMotion_SendGoal_Request__Sequence;


// Constants defined in the message

// Include directives for member types
// Member 'stamp'
#include "builtin_interfaces/msg/detail/time__struct.h"

/// Struct defined in action/PlanMotion in the package g1_interfaces.
typedef struct g1_interfaces__action__PlanMotion_SendGoal_Response
{
  bool accepted;
  builtin_interfaces__msg__Time stamp;
} g1_interfaces__action__PlanMotion_SendGoal_Response;

// Struct for a sequence of g1_interfaces__action__PlanMotion_SendGoal_Response.
typedef struct g1_interfaces__action__PlanMotion_SendGoal_Response__Sequence
{
  g1_interfaces__action__PlanMotion_SendGoal_Response * data;
  /// The number of valid items in data
  size_t size;
  /// The number of allocated items in data
  size_t capacity;
} g1_interfaces__action__PlanMotion_SendGoal_Response__Sequence;


// Constants defined in the message

// Include directives for member types
// Member 'goal_id'
// already included above
// #include "unique_identifier_msgs/msg/detail/uuid__struct.h"

/// Struct defined in action/PlanMotion in the package g1_interfaces.
typedef struct g1_interfaces__action__PlanMotion_GetResult_Request
{
  unique_identifier_msgs__msg__UUID goal_id;
} g1_interfaces__action__PlanMotion_GetResult_Request;

// Struct for a sequence of g1_interfaces__action__PlanMotion_GetResult_Request.
typedef struct g1_interfaces__action__PlanMotion_GetResult_Request__Sequence
{
  g1_interfaces__action__PlanMotion_GetResult_Request * data;
  /// The number of valid items in data
  size_t size;
  /// The number of allocated items in data
  size_t capacity;
} g1_interfaces__action__PlanMotion_GetResult_Request__Sequence;


// Constants defined in the message

// Include directives for member types
// Member 'result'
// already included above
// #include "g1_interfaces/action/detail/plan_motion__struct.h"

/// Struct defined in action/PlanMotion in the package g1_interfaces.
typedef struct g1_interfaces__action__PlanMotion_GetResult_Response
{
  int8_t status;
  g1_interfaces__action__PlanMotion_Result result;
} g1_interfaces__action__PlanMotion_GetResult_Response;

// Struct for a sequence of g1_interfaces__action__PlanMotion_GetResult_Response.
typedef struct g1_interfaces__action__PlanMotion_GetResult_Response__Sequence
{
  g1_interfaces__action__PlanMotion_GetResult_Response * data;
  /// The number of valid items in data
  size_t size;
  /// The number of allocated items in data
  size_t capacity;
} g1_interfaces__action__PlanMotion_GetResult_Response__Sequence;


// Constants defined in the message

// Include directives for member types
// Member 'goal_id'
// already included above
// #include "unique_identifier_msgs/msg/detail/uuid__struct.h"
// Member 'feedback'
// already included above
// #include "g1_interfaces/action/detail/plan_motion__struct.h"

/// Struct defined in action/PlanMotion in the package g1_interfaces.
typedef struct g1_interfaces__action__PlanMotion_FeedbackMessage
{
  unique_identifier_msgs__msg__UUID goal_id;
  g1_interfaces__action__PlanMotion_Feedback feedback;
} g1_interfaces__action__PlanMotion_FeedbackMessage;

// Struct for a sequence of g1_interfaces__action__PlanMotion_FeedbackMessage.
typedef struct g1_interfaces__action__PlanMotion_FeedbackMessage__Sequence
{
  g1_interfaces__action__PlanMotion_FeedbackMessage * data;
  /// The number of valid items in data
  size_t size;
  /// The number of allocated items in data
  size_t capacity;
} g1_interfaces__action__PlanMotion_FeedbackMessage__Sequence;

#ifdef __cplusplus
}
#endif

#endif  // G1_INTERFACES__ACTION__DETAIL__PLAN_MOTION__STRUCT_H_
