// generated from rosidl_generator_c/resource/idl__struct.h.em
// with input from g1_interfaces:action/RightArm.idl
// generated code does not contain a copyright notice

#ifndef G1_INTERFACES__ACTION__DETAIL__RIGHT_ARM__STRUCT_H_
#define G1_INTERFACES__ACTION__DETAIL__RIGHT_ARM__STRUCT_H_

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
// Member 'traj_data'
#include "g1_interfaces/msg/detail/traj_data__struct.h"

/// Struct defined in action/RightArm in the package g1_interfaces.
typedef struct g1_interfaces__action__RightArm_Goal
{
  /// ============ Goal ============
  std_msgs__msg__Header header;
  g1_interfaces__msg__ActionInfo action_info;
  g1_interfaces__msg__ActionComp action_comp;
  g1_interfaces__msg__TrajData traj_data;
} g1_interfaces__action__RightArm_Goal;

// Struct for a sequence of g1_interfaces__action__RightArm_Goal.
typedef struct g1_interfaces__action__RightArm_Goal__Sequence
{
  g1_interfaces__action__RightArm_Goal * data;
  /// The number of valid items in data
  size_t size;
  /// The number of allocated items in data
  size_t capacity;
} g1_interfaces__action__RightArm_Goal__Sequence;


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
// Member 'execute_status'
#include "g1_interfaces/msg/detail/execute_status__struct.h"

/// Struct defined in action/RightArm in the package g1_interfaces.
typedef struct g1_interfaces__action__RightArm_Result
{
  std_msgs__msg__Header header;
  g1_interfaces__msg__ActionInfo action_info;
  g1_interfaces__msg__ActionComp action_comp;
  g1_interfaces__msg__ExecuteStatus execute_status;
} g1_interfaces__action__RightArm_Result;

// Struct for a sequence of g1_interfaces__action__RightArm_Result.
typedef struct g1_interfaces__action__RightArm_Result__Sequence
{
  g1_interfaces__action__RightArm_Result * data;
  /// The number of valid items in data
  size_t size;
  /// The number of allocated items in data
  size_t capacity;
} g1_interfaces__action__RightArm_Result__Sequence;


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
// Member 'traj_status'
#include "g1_interfaces/msg/detail/traj_status__struct.h"

/// Struct defined in action/RightArm in the package g1_interfaces.
typedef struct g1_interfaces__action__RightArm_Feedback
{
  std_msgs__msg__Header header;
  g1_interfaces__msg__ActionInfo action_info;
  g1_interfaces__msg__ActionComp action_comp;
  g1_interfaces__msg__TrajStatus traj_status;
} g1_interfaces__action__RightArm_Feedback;

// Struct for a sequence of g1_interfaces__action__RightArm_Feedback.
typedef struct g1_interfaces__action__RightArm_Feedback__Sequence
{
  g1_interfaces__action__RightArm_Feedback * data;
  /// The number of valid items in data
  size_t size;
  /// The number of allocated items in data
  size_t capacity;
} g1_interfaces__action__RightArm_Feedback__Sequence;


// Constants defined in the message

// Include directives for member types
// Member 'goal_id'
#include "unique_identifier_msgs/msg/detail/uuid__struct.h"
// Member 'goal'
#include "g1_interfaces/action/detail/right_arm__struct.h"

/// Struct defined in action/RightArm in the package g1_interfaces.
typedef struct g1_interfaces__action__RightArm_SendGoal_Request
{
  unique_identifier_msgs__msg__UUID goal_id;
  g1_interfaces__action__RightArm_Goal goal;
} g1_interfaces__action__RightArm_SendGoal_Request;

// Struct for a sequence of g1_interfaces__action__RightArm_SendGoal_Request.
typedef struct g1_interfaces__action__RightArm_SendGoal_Request__Sequence
{
  g1_interfaces__action__RightArm_SendGoal_Request * data;
  /// The number of valid items in data
  size_t size;
  /// The number of allocated items in data
  size_t capacity;
} g1_interfaces__action__RightArm_SendGoal_Request__Sequence;


// Constants defined in the message

// Include directives for member types
// Member 'stamp'
#include "builtin_interfaces/msg/detail/time__struct.h"

/// Struct defined in action/RightArm in the package g1_interfaces.
typedef struct g1_interfaces__action__RightArm_SendGoal_Response
{
  bool accepted;
  builtin_interfaces__msg__Time stamp;
} g1_interfaces__action__RightArm_SendGoal_Response;

// Struct for a sequence of g1_interfaces__action__RightArm_SendGoal_Response.
typedef struct g1_interfaces__action__RightArm_SendGoal_Response__Sequence
{
  g1_interfaces__action__RightArm_SendGoal_Response * data;
  /// The number of valid items in data
  size_t size;
  /// The number of allocated items in data
  size_t capacity;
} g1_interfaces__action__RightArm_SendGoal_Response__Sequence;


// Constants defined in the message

// Include directives for member types
// Member 'goal_id'
// already included above
// #include "unique_identifier_msgs/msg/detail/uuid__struct.h"

/// Struct defined in action/RightArm in the package g1_interfaces.
typedef struct g1_interfaces__action__RightArm_GetResult_Request
{
  unique_identifier_msgs__msg__UUID goal_id;
} g1_interfaces__action__RightArm_GetResult_Request;

// Struct for a sequence of g1_interfaces__action__RightArm_GetResult_Request.
typedef struct g1_interfaces__action__RightArm_GetResult_Request__Sequence
{
  g1_interfaces__action__RightArm_GetResult_Request * data;
  /// The number of valid items in data
  size_t size;
  /// The number of allocated items in data
  size_t capacity;
} g1_interfaces__action__RightArm_GetResult_Request__Sequence;


// Constants defined in the message

// Include directives for member types
// Member 'result'
// already included above
// #include "g1_interfaces/action/detail/right_arm__struct.h"

/// Struct defined in action/RightArm in the package g1_interfaces.
typedef struct g1_interfaces__action__RightArm_GetResult_Response
{
  int8_t status;
  g1_interfaces__action__RightArm_Result result;
} g1_interfaces__action__RightArm_GetResult_Response;

// Struct for a sequence of g1_interfaces__action__RightArm_GetResult_Response.
typedef struct g1_interfaces__action__RightArm_GetResult_Response__Sequence
{
  g1_interfaces__action__RightArm_GetResult_Response * data;
  /// The number of valid items in data
  size_t size;
  /// The number of allocated items in data
  size_t capacity;
} g1_interfaces__action__RightArm_GetResult_Response__Sequence;


// Constants defined in the message

// Include directives for member types
// Member 'goal_id'
// already included above
// #include "unique_identifier_msgs/msg/detail/uuid__struct.h"
// Member 'feedback'
// already included above
// #include "g1_interfaces/action/detail/right_arm__struct.h"

/// Struct defined in action/RightArm in the package g1_interfaces.
typedef struct g1_interfaces__action__RightArm_FeedbackMessage
{
  unique_identifier_msgs__msg__UUID goal_id;
  g1_interfaces__action__RightArm_Feedback feedback;
} g1_interfaces__action__RightArm_FeedbackMessage;

// Struct for a sequence of g1_interfaces__action__RightArm_FeedbackMessage.
typedef struct g1_interfaces__action__RightArm_FeedbackMessage__Sequence
{
  g1_interfaces__action__RightArm_FeedbackMessage * data;
  /// The number of valid items in data
  size_t size;
  /// The number of allocated items in data
  size_t capacity;
} g1_interfaces__action__RightArm_FeedbackMessage__Sequence;

#ifdef __cplusplus
}
#endif

#endif  // G1_INTERFACES__ACTION__DETAIL__RIGHT_ARM__STRUCT_H_
