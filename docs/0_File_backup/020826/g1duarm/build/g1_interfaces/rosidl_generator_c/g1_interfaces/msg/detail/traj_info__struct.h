// NOLINT: This file starts with a BOM since it contain non-ASCII characters
// generated from rosidl_generator_c/resource/idl__struct.h.em
// with input from g1_interfaces:msg/TrajInfo.idl
// generated code does not contain a copyright notice

#ifndef G1_INTERFACES__MSG__DETAIL__TRAJ_INFO__STRUCT_H_
#define G1_INTERFACES__MSG__DETAIL__TRAJ_INFO__STRUCT_H_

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

/// Struct defined in msg/TrajInfo in the package g1_interfaces.
/**
  * TrajInfo: 对应 traj_INFO<object_INFO, action_INFO, action_COMP, traj_id>
  * 轨迹基础信息
  *
  * 注：stage_id, op_id 从 action_info 获取
  *     object_id 从 object_info 获取
  *     action_type 从 action_comp.type 获取
 */
typedef struct g1_interfaces__msg__TrajInfo
{
  g1_interfaces__msg__ObjectInfo object_info;
  g1_interfaces__msg__ActionInfo action_info;
  g1_interfaces__msg__ActionComp action_comp;
  int32_t traj_id;
} g1_interfaces__msg__TrajInfo;

// Struct for a sequence of g1_interfaces__msg__TrajInfo.
typedef struct g1_interfaces__msg__TrajInfo__Sequence
{
  g1_interfaces__msg__TrajInfo * data;
  /// The number of valid items in data
  size_t size;
  /// The number of allocated items in data
  size_t capacity;
} g1_interfaces__msg__TrajInfo__Sequence;

#ifdef __cplusplus
}
#endif

#endif  // G1_INTERFACES__MSG__DETAIL__TRAJ_INFO__STRUCT_H_
