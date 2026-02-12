// NOLINT: This file starts with a BOM since it contain non-ASCII characters
// generated from rosidl_generator_c/resource/idl__struct.h.em
// with input from g1_interfaces:msg/TrajComp.idl
// generated code does not contain a copyright notice

#ifndef G1_INTERFACES__MSG__DETAIL__TRAJ_COMP__STRUCT_H_
#define G1_INTERFACES__MSG__DETAIL__TRAJ_COMP__STRUCT_H_

#ifdef __cplusplus
extern "C"
{
#endif

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>


// Constants defined in the message

// Include directives for member types
// Member 'traj_planner'
// Member 'planning_stage'
// Member 'segment_name'
#include "rosidl_runtime_c/string.h"
// Member 'traj_segment'
#include "g1_interfaces/msg/detail/traj_segment__struct.h"

/// Struct defined in msg/TrajComp in the package g1_interfaces.
/**
  * TrajComp: 对应 traj_COMP
  * 轨迹详情 (v2.0 - 增加速度/加速度/时长统计，便于论文数据分析)
 */
typedef struct g1_interfaces__msg__TrajComp
{
  /// ===== 基础信息 =====
  /// 规划器名称 (e.g., "RRTConnect", "RRTStar", "LIN")
  rosidl_runtime_c__String traj_planner;
  /// 规划时间 (seconds)
  double plan_time;
  /// 轨迹长度 (关节空间 L2 距离)
  double traj_distance;
  /// ===== 时间统计 =====
  /// 轨迹执行总时长 (seconds)
  double traj_duration;
  /// ===== 速度统计 =====
  /// 最大关节速度 (rad/s)
  double max_velocity;
  /// 平均关节速度 (rad/s)
  double avg_velocity;
  /// ===== 加速度统计 =====
  /// 最大关节加速度 (rad/s²)
  double max_acceleration;
  /// 平均关节加速度 (rad/s²)
  double avg_acceleration;
  /// ===== 轨迹点统计 =====
  /// 轨迹点数量
  int32_t num_points;
  /// ===== 阶段标记 =====
  /// "init" / "evaluate" / "execute"
  rosidl_runtime_c__String planning_stage;
  /// "pre" / "ongoing" / "post" / "transition"
  rosidl_runtime_c__String segment_name;
  /// 是否存入永久 Holder (false = quick planning, 计算后清除)
  bool is_stored;
  /// ===== 分段信息 =====
  /// 轨迹分段信息（用于 ExecutionMotion 分段执行）
  g1_interfaces__msg__TrajSegment traj_segment;
} g1_interfaces__msg__TrajComp;

// Struct for a sequence of g1_interfaces__msg__TrajComp.
typedef struct g1_interfaces__msg__TrajComp__Sequence
{
  g1_interfaces__msg__TrajComp * data;
  /// The number of valid items in data
  size_t size;
  /// The number of allocated items in data
  size_t capacity;
} g1_interfaces__msg__TrajComp__Sequence;

#ifdef __cplusplus
}
#endif

#endif  // G1_INTERFACES__MSG__DETAIL__TRAJ_COMP__STRUCT_H_
