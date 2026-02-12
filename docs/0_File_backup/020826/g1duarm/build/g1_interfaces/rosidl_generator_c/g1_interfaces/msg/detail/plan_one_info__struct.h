// NOLINT: This file starts with a BOM since it contain non-ASCII characters
// generated from rosidl_generator_c/resource/idl__struct.h.em
// with input from g1_interfaces:msg/PlanOneInfo.idl
// generated code does not contain a copyright notice

#ifndef G1_INTERFACES__MSG__DETAIL__PLAN_ONE_INFO__STRUCT_H_
#define G1_INTERFACES__MSG__DETAIL__PLAN_ONE_INFO__STRUCT_H_

#ifdef __cplusplus
extern "C"
{
#endif

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>


// Constants defined in the message

// Include directives for member types
// Member 'object_info'
#include "g1_interfaces/msg/detail/object_info__struct.h"
// Member 'action_info'
#include "g1_interfaces/msg/detail/action_info__struct.h"
// Member 'action_comp'
#include "g1_interfaces/msg/detail/action_comp__struct.h"
// Member 'traj_planner'
#include "rosidl_runtime_c/string.h"

/// Struct defined in msg/PlanOneInfo in the package g1_interfaces.
/**
  * PlanOneInfo: 对应 planINFO<traj_INFO, traj_COMP>
  * 单条轨迹的完整信息 (v2.0 - 增加统计字段)
 */
typedef struct g1_interfaces__msg__PlanOneInfo
{
  /// traj_INFO 部分
  g1_interfaces__msg__ObjectInfo object_info;
  g1_interfaces__msg__ActionInfo action_info;
  g1_interfaces__msg__ActionComp action_comp;
  int32_t traj_id;
  /// traj_COMP 基础部分
  /// 规划器名称
  rosidl_runtime_c__String traj_planner;
  /// 规划时间 (seconds)
  double plan_time;
  /// 轨迹长度 (关节空间 L2)
  double traj_distance;
  /// traj_COMP 统计部分 (v2.0 新增，供论文数据使用)
  /// 轨迹执行总时长 (seconds)
  double traj_duration;
  /// 最大关节速度 (rad/s)
  double max_velocity;
  /// 平均关节速度 (rad/s)
  double avg_velocity;
  /// 最大关节加速度 (rad/s²)
  double max_acceleration;
  /// 平均关节加速度 (rad/s²)
  double avg_acceleration;
  /// 轨迹点数量
  int32_t num_points;
} g1_interfaces__msg__PlanOneInfo;

// Struct for a sequence of g1_interfaces__msg__PlanOneInfo.
typedef struct g1_interfaces__msg__PlanOneInfo__Sequence
{
  g1_interfaces__msg__PlanOneInfo * data;
  /// The number of valid items in data
  size_t size;
  /// The number of allocated items in data
  size_t capacity;
} g1_interfaces__msg__PlanOneInfo__Sequence;

#ifdef __cplusplus
}
#endif

#endif  // G1_INTERFACES__MSG__DETAIL__PLAN_ONE_INFO__STRUCT_H_
