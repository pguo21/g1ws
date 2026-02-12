// NOLINT: This file starts with a BOM since it contain non-ASCII characters
// generated from rosidl_generator_c/resource/idl__struct.h.em
// with input from g1_interfaces:msg/ActionComp.idl
// generated code does not contain a copyright notice

#ifndef G1_INTERFACES__MSG__DETAIL__ACTION_COMP__STRUCT_H_
#define G1_INTERFACES__MSG__DETAIL__ACTION_COMP__STRUCT_H_

#ifdef __cplusplus
extern "C"
{
#endif

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>


// Constants defined in the message

// Include directives for member types
// Member 'type'
// Member 'stage'
// Member 'arm'
#include "rosidl_runtime_c/string.h"

/// Struct defined in msg/ActionComp in the package g1_interfaces.
/**
  * ActionComp: 动作组件信息
  * 对应文档 0.2: action_COMP<type, stage, arm>
 */
typedef struct g1_interfaces__msg__ActionComp
{
  /// 动作类型 "GRASP" / "PLACE" / "BOTH"
  rosidl_runtime_c__String type;
  /// 阶段 "init" / "evaluate" / "execute"
  rosidl_runtime_c__String stage;
  /// 手臂 "LEFT" / "RIGHT" / "DUAL"
  rosidl_runtime_c__String arm;
} g1_interfaces__msg__ActionComp;

// Struct for a sequence of g1_interfaces__msg__ActionComp.
typedef struct g1_interfaces__msg__ActionComp__Sequence
{
  g1_interfaces__msg__ActionComp * data;
  /// The number of valid items in data
  size_t size;
  /// The number of allocated items in data
  size_t capacity;
} g1_interfaces__msg__ActionComp__Sequence;

#ifdef __cplusplus
}
#endif

#endif  // G1_INTERFACES__MSG__DETAIL__ACTION_COMP__STRUCT_H_
