// NOLINT: This file starts with a BOM since it contain non-ASCII characters
// generated from rosidl_generator_c/resource/idl__struct.h.em
// with input from g1_interfaces:msg/PlanTarget.idl
// generated code does not contain a copyright notice

#ifndef G1_INTERFACES__MSG__DETAIL__PLAN_TARGET__STRUCT_H_
#define G1_INTERFACES__MSG__DETAIL__PLAN_TARGET__STRUCT_H_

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
// Member 'object_pose'
#include "geometry_msgs/msg/detail/pose_stamped__struct.h"
// Member 'pose_type'
// Member 'action_type'
// Member 'pose_variant'
// Member 'arm'
#include "rosidl_runtime_c/string.h"

/// Struct defined in msg/PlanTarget in the package g1_interfaces.
/**
  * PlanTarget: 对应 plan_target[]<object_INFO, object_pose, h_offset>
  * PlanMotion Goal 的目标列表项
  *
  * Stage 1 (init) 阶段的 plan_target[] 是分块的一维数组:
  *   Block 1: Grasp Target Poses (成对: original + symmetric)
  *   Block 2: Grasp Offset Poses (成对: original + symmetric)  
  *   Block 3: Place Target Poses (无 symmetric)
  *   Block 4: Place Offset Poses (无 symmetric)
  *   每块内部按 object_id 排序，grasp 部分成对出现 (orig, sym, orig, sym, ...)
  *
  * Stage 2 (evaluate) plan_target[] 包含左右臂的目标:
  *   每个目标通过 arm 字段标识属于哪条臂
  *   one arm只有一个目标，multi arm有2个目标
 */
typedef struct g1_interfaces__msg__PlanTarget
{
  g1_interfaces__msg__ObjectInfo object_info;
  geometry_msgs__msg__PoseStamped object_pose;
  /// 位姿类型标识
  /// "target" or "offset" - 目标点还是预备点
  rosidl_runtime_c__String pose_type;
  /// "grasp" or "place" - 抓取还是放置
  rosidl_runtime_c__String action_type;
  /// "original" or "symmetric" - 原始姿态还是对称姿态 (place 时为 "original")
  rosidl_runtime_c__String pose_variant;
  /// 手臂标识 (Stage 2 DUAL 模式使用)
  /// "LEFT" / "RIGHT" / "" (空表示使用 ActionComp.arm)
  rosidl_runtime_c__String arm;
  /// h_offset 控制
  bool h_offset_enable;
  /// offset 距离 (meters), 仅当 pose_type="offset" 时有效
  double h_offset_distance;
} g1_interfaces__msg__PlanTarget;

// Struct for a sequence of g1_interfaces__msg__PlanTarget.
typedef struct g1_interfaces__msg__PlanTarget__Sequence
{
  g1_interfaces__msg__PlanTarget * data;
  /// The number of valid items in data
  size_t size;
  /// The number of allocated items in data
  size_t capacity;
} g1_interfaces__msg__PlanTarget__Sequence;

#ifdef __cplusplus
}
#endif

#endif  // G1_INTERFACES__MSG__DETAIL__PLAN_TARGET__STRUCT_H_
