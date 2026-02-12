// NOLINT: This file starts with a BOM since it contain non-ASCII characters
// generated from rosidl_generator_c/resource/idl__struct.h.em
// with input from g1_interfaces:msg/PlanMsg.idl
// generated code does not contain a copyright notice

#ifndef G1_INTERFACES__MSG__DETAIL__PLAN_MSG__STRUCT_H_
#define G1_INTERFACES__MSG__DETAIL__PLAN_MSG__STRUCT_H_

#ifdef __cplusplus
extern "C"
{
#endif

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>


// Constants defined in the message

// Include directives for member types
// Member 'error_msg'
#include "rosidl_runtime_c/string.h"
// Member 'object_info'
#include "g1_interfaces/msg/detail/object_info__struct.h"
// Member 'action_info'
#include "g1_interfaces/msg/detail/action_info__struct.h"
// Member 'action_comp'
#include "g1_interfaces/msg/detail/action_comp__struct.h"
// Member 'traj_comp'
#include "g1_interfaces/msg/detail/traj_comp__struct.h"

/// Struct defined in msg/PlanMsg in the package g1_interfaces.
/**
  * PlanMsg: 单个规划结果
  * 对应文档 0.12: plan_Msg[]<bool success, object_INFO, action_INFO, action_COMP, planINFO>
  * Executor 输出的完整规划信息
 */
typedef struct g1_interfaces__msg__PlanMsg
{
  bool success;
  int32_t err_code;
  rosidl_runtime_c__String error_msg;
  /// 目标信息 (object_INFO, action_INFO, action_COMP)
  g1_interfaces__msg__ObjectInfo object_info;
  g1_interfaces__msg__ActionInfo action_info;
  /// 替代原来的 action_type/arm
  g1_interfaces__msg__ActionComp action_comp;
  /// 轨迹信息 (planINFO)
  /// Holder 中的轨迹 ID
  int32_t traj_id;
  /// 轨迹详情 (planner, time, distance)
  g1_interfaces__msg__TrajComp traj_comp;
} g1_interfaces__msg__PlanMsg;

// Struct for a sequence of g1_interfaces__msg__PlanMsg.
typedef struct g1_interfaces__msg__PlanMsg__Sequence
{
  g1_interfaces__msg__PlanMsg * data;
  /// The number of valid items in data
  size_t size;
  /// The number of allocated items in data
  size_t capacity;
} g1_interfaces__msg__PlanMsg__Sequence;

#ifdef __cplusplus
}
#endif

#endif  // G1_INTERFACES__MSG__DETAIL__PLAN_MSG__STRUCT_H_
