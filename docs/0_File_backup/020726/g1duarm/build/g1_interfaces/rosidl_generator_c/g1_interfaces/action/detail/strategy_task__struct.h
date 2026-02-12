// generated from rosidl_generator_c/resource/idl__struct.h.em
// with input from g1_interfaces:action/StrategyTask.idl
// generated code does not contain a copyright notice

#ifndef G1_INTERFACES__ACTION__DETAIL__STRATEGY_TASK__STRUCT_H_
#define G1_INTERFACES__ACTION__DETAIL__STRATEGY_TASK__STRUCT_H_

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
// Member 'task_type'
// Member 'arm_num'
#include "rosidl_runtime_c/string.h"
// Member 'grasp_targets'
#include "g1_interfaces/msg/detail/grasp_target__struct.h"
// Member 'place_targets'
#include "g1_interfaces/msg/detail/place_target__struct.h"

/// Struct defined in action/StrategyTask in the package g1_interfaces.
typedef struct g1_interfaces__action__StrategyTask_Goal
{
  std_msgs__msg__Header header;
  int32_t scene_id;
  rosidl_runtime_c__String task_type;
  rosidl_runtime_c__String arm_num;
  g1_interfaces__msg__GraspTarget__Sequence grasp_targets;
  g1_interfaces__msg__PlaceTarget__Sequence place_targets;
} g1_interfaces__action__StrategyTask_Goal;

// Struct for a sequence of g1_interfaces__action__StrategyTask_Goal.
typedef struct g1_interfaces__action__StrategyTask_Goal__Sequence
{
  g1_interfaces__action__StrategyTask_Goal * data;
  /// The number of valid items in data
  size_t size;
  /// The number of allocated items in data
  size_t capacity;
} g1_interfaces__action__StrategyTask_Goal__Sequence;


// Constants defined in the message

// Include directives for member types
// Member 'header'
// already included above
// #include "std_msgs/msg/detail/header__struct.h"
// Member 'action_info'
#include "g1_interfaces/msg/detail/action_info__struct.h"
// Member 'action_comp'
#include "g1_interfaces/msg/detail/action_comp__struct.h"
// Member 'task_module'
// already included above
// #include "rosidl_runtime_c/string.h"
// Member 'task_status'
#include "g1_interfaces/msg/detail/task_status__struct.h"

/// Struct defined in action/StrategyTask in the package g1_interfaces.
typedef struct g1_interfaces__action__StrategyTask_Result
{
  std_msgs__msg__Header header;
  g1_interfaces__msg__ActionInfo action_info;
  g1_interfaces__msg__ActionComp action_comp;
  rosidl_runtime_c__String task_module;
  g1_interfaces__msg__TaskStatus task_status;
} g1_interfaces__action__StrategyTask_Result;

// Struct for a sequence of g1_interfaces__action__StrategyTask_Result.
typedef struct g1_interfaces__action__StrategyTask_Result__Sequence
{
  g1_interfaces__action__StrategyTask_Result * data;
  /// The number of valid items in data
  size_t size;
  /// The number of allocated items in data
  size_t capacity;
} g1_interfaces__action__StrategyTask_Result__Sequence;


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
// Member 'task_module'
// already included above
// #include "rosidl_runtime_c/string.h"
// Member 'task_status'
// already included above
// #include "g1_interfaces/msg/detail/task_status__struct.h"

/// Struct defined in action/StrategyTask in the package g1_interfaces.
typedef struct g1_interfaces__action__StrategyTask_Feedback
{
  std_msgs__msg__Header header;
  g1_interfaces__msg__ActionInfo action_info;
  g1_interfaces__msg__ActionComp action_comp;
  rosidl_runtime_c__String task_module;
  g1_interfaces__msg__TaskStatus task_status;
} g1_interfaces__action__StrategyTask_Feedback;

// Struct for a sequence of g1_interfaces__action__StrategyTask_Feedback.
typedef struct g1_interfaces__action__StrategyTask_Feedback__Sequence
{
  g1_interfaces__action__StrategyTask_Feedback * data;
  /// The number of valid items in data
  size_t size;
  /// The number of allocated items in data
  size_t capacity;
} g1_interfaces__action__StrategyTask_Feedback__Sequence;


// Constants defined in the message

// Include directives for member types
// Member 'goal_id'
#include "unique_identifier_msgs/msg/detail/uuid__struct.h"
// Member 'goal'
#include "g1_interfaces/action/detail/strategy_task__struct.h"

/// Struct defined in action/StrategyTask in the package g1_interfaces.
typedef struct g1_interfaces__action__StrategyTask_SendGoal_Request
{
  unique_identifier_msgs__msg__UUID goal_id;
  g1_interfaces__action__StrategyTask_Goal goal;
} g1_interfaces__action__StrategyTask_SendGoal_Request;

// Struct for a sequence of g1_interfaces__action__StrategyTask_SendGoal_Request.
typedef struct g1_interfaces__action__StrategyTask_SendGoal_Request__Sequence
{
  g1_interfaces__action__StrategyTask_SendGoal_Request * data;
  /// The number of valid items in data
  size_t size;
  /// The number of allocated items in data
  size_t capacity;
} g1_interfaces__action__StrategyTask_SendGoal_Request__Sequence;


// Constants defined in the message

// Include directives for member types
// Member 'stamp'
#include "builtin_interfaces/msg/detail/time__struct.h"

/// Struct defined in action/StrategyTask in the package g1_interfaces.
typedef struct g1_interfaces__action__StrategyTask_SendGoal_Response
{
  bool accepted;
  builtin_interfaces__msg__Time stamp;
} g1_interfaces__action__StrategyTask_SendGoal_Response;

// Struct for a sequence of g1_interfaces__action__StrategyTask_SendGoal_Response.
typedef struct g1_interfaces__action__StrategyTask_SendGoal_Response__Sequence
{
  g1_interfaces__action__StrategyTask_SendGoal_Response * data;
  /// The number of valid items in data
  size_t size;
  /// The number of allocated items in data
  size_t capacity;
} g1_interfaces__action__StrategyTask_SendGoal_Response__Sequence;


// Constants defined in the message

// Include directives for member types
// Member 'goal_id'
// already included above
// #include "unique_identifier_msgs/msg/detail/uuid__struct.h"

/// Struct defined in action/StrategyTask in the package g1_interfaces.
typedef struct g1_interfaces__action__StrategyTask_GetResult_Request
{
  unique_identifier_msgs__msg__UUID goal_id;
} g1_interfaces__action__StrategyTask_GetResult_Request;

// Struct for a sequence of g1_interfaces__action__StrategyTask_GetResult_Request.
typedef struct g1_interfaces__action__StrategyTask_GetResult_Request__Sequence
{
  g1_interfaces__action__StrategyTask_GetResult_Request * data;
  /// The number of valid items in data
  size_t size;
  /// The number of allocated items in data
  size_t capacity;
} g1_interfaces__action__StrategyTask_GetResult_Request__Sequence;


// Constants defined in the message

// Include directives for member types
// Member 'result'
// already included above
// #include "g1_interfaces/action/detail/strategy_task__struct.h"

/// Struct defined in action/StrategyTask in the package g1_interfaces.
typedef struct g1_interfaces__action__StrategyTask_GetResult_Response
{
  int8_t status;
  g1_interfaces__action__StrategyTask_Result result;
} g1_interfaces__action__StrategyTask_GetResult_Response;

// Struct for a sequence of g1_interfaces__action__StrategyTask_GetResult_Response.
typedef struct g1_interfaces__action__StrategyTask_GetResult_Response__Sequence
{
  g1_interfaces__action__StrategyTask_GetResult_Response * data;
  /// The number of valid items in data
  size_t size;
  /// The number of allocated items in data
  size_t capacity;
} g1_interfaces__action__StrategyTask_GetResult_Response__Sequence;


// Constants defined in the message

// Include directives for member types
// Member 'goal_id'
// already included above
// #include "unique_identifier_msgs/msg/detail/uuid__struct.h"
// Member 'feedback'
// already included above
// #include "g1_interfaces/action/detail/strategy_task__struct.h"

/// Struct defined in action/StrategyTask in the package g1_interfaces.
typedef struct g1_interfaces__action__StrategyTask_FeedbackMessage
{
  unique_identifier_msgs__msg__UUID goal_id;
  g1_interfaces__action__StrategyTask_Feedback feedback;
} g1_interfaces__action__StrategyTask_FeedbackMessage;

// Struct for a sequence of g1_interfaces__action__StrategyTask_FeedbackMessage.
typedef struct g1_interfaces__action__StrategyTask_FeedbackMessage__Sequence
{
  g1_interfaces__action__StrategyTask_FeedbackMessage * data;
  /// The number of valid items in data
  size_t size;
  /// The number of allocated items in data
  size_t capacity;
} g1_interfaces__action__StrategyTask_FeedbackMessage__Sequence;

#ifdef __cplusplus
}
#endif

#endif  // G1_INTERFACES__ACTION__DETAIL__STRATEGY_TASK__STRUCT_H_
