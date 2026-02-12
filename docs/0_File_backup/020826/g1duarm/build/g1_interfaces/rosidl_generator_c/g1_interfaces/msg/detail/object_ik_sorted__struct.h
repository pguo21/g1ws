// NOLINT: This file starts with a BOM since it contain non-ASCII characters
// generated from rosidl_generator_c/resource/idl__struct.h.em
// with input from g1_interfaces:msg/ObjectIKSorted.idl
// generated code does not contain a copyright notice

#ifndef G1_INTERFACES__MSG__DETAIL__OBJECT_IK_SORTED__STRUCT_H_
#define G1_INTERFACES__MSG__DETAIL__OBJECT_IK_SORTED__STRUCT_H_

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
// Member 'grasp_target_variant'
// Member 'grasp_offset_variant'
// Member 'place_target_variant'
// Member 'place_offset_variant'
#include "rosidl_runtime_c/string.h"
// Member 'q_grasp_target'
// Member 'q_grasp_offset'
// Member 'q_place_target'
// Member 'q_place_offset'
// Member 'q_offset'
// Member 'q_target'
#include "rosidl_runtime_c/primitives_sequence.h"
// Member 'ik_grasp_target_comp'
// Member 'ik_grasp_offset_comp'
// Member 'ik_place_target_comp'
// Member 'ik_place_offset_comp'
// Member 'ik_offset_comp'
// Member 'ik_target_comp'
#include "g1_interfaces/msg/detail/ik_joints_comp__struct.h"

/// Struct defined in msg/ObjectIKSorted in the package g1_interfaces.
/**
  * ObjectIKSorted: IK 排序结果
  * 对应文档 0.6: object_iKSorted<success, object_INFO, action_COMP, q_sol_id, Cost_IK>
  * Executor 返回的 IK 解及代价排序
 */
typedef struct g1_interfaces__msg__ObjectIKSorted
{
  bool ik_success;
  /// 目标信息
  g1_interfaces__msg__ObjectInfo object_info;
  g1_interfaces__msg__ActionInfo action_info;
  /// 添加：文档要求的 action_COMP
  g1_interfaces__msg__ActionComp action_comp;
  /// IK 解 ID
  /// IK 解的 ID
  int32_t q_sol_id;
  /// ===== Grasp 部分 =====
  /// 选中的 grasp 组合 (从 4 种组合中选出 cost 最小的)
  /// 选中的 target 变体: "original" or "symmetric"
  rosidl_runtime_c__String grasp_target_variant;
  /// 选中的 offset 变体: "original" or "symmetric"
  rosidl_runtime_c__String grasp_offset_variant;
  /// grasp target 位姿的关节角
  rosidl_runtime_c__double__Sequence q_grasp_target;
  /// grasp offset 位姿的关节角
  rosidl_runtime_c__double__Sequence q_grasp_offset;
  /// grasp target IK 代价
  g1_interfaces__msg__IKJointsComp ik_grasp_target_comp;
  /// grasp offset IK 代价
  g1_interfaces__msg__IKJointsComp ik_grasp_offset_comp;
  /// grasp 部分总代价 (target + offset)
  double grasp_total_cost;
  /// ===== Place 部分 =====
  /// V3.5: 选中的 place 组合 (从 2 种组合中选出 cost 最小的)
  /// 选中的 target 变体: "original" or "symmetric"
  rosidl_runtime_c__String place_target_variant;
  /// 选中的 offset 变体: "original" or "symmetric"
  rosidl_runtime_c__String place_offset_variant;
  /// place target 位姿的关节角
  rosidl_runtime_c__double__Sequence q_place_target;
  /// place offset 位姿的关节角
  rosidl_runtime_c__double__Sequence q_place_offset;
  /// place target IK 代价
  g1_interfaces__msg__IKJointsComp ik_place_target_comp;
  /// place offset IK 代价
  g1_interfaces__msg__IKJointsComp ik_place_offset_comp;
  /// place 部分总代价 (target + offset)
  double place_total_cost;
  /// ===== 兼容旧接口 (deprecated, 保留用于过渡) =====
  /// deprecated: 使用 q_grasp_offset
  rosidl_runtime_c__double__Sequence q_offset;
  /// deprecated: 使用 q_grasp_target
  rosidl_runtime_c__double__Sequence q_target;
  /// deprecated: 使用 ik_grasp_offset_comp
  g1_interfaces__msg__IKJointsComp ik_offset_comp;
  /// deprecated: 使用 ik_grasp_target_comp
  g1_interfaces__msg__IKJointsComp ik_target_comp;
  /// 排序代价 (grasp + place 总代价)
  double sort_cost;
} g1_interfaces__msg__ObjectIKSorted;

// Struct for a sequence of g1_interfaces__msg__ObjectIKSorted.
typedef struct g1_interfaces__msg__ObjectIKSorted__Sequence
{
  g1_interfaces__msg__ObjectIKSorted * data;
  /// The number of valid items in data
  size_t size;
  /// The number of allocated items in data
  size_t capacity;
} g1_interfaces__msg__ObjectIKSorted__Sequence;

#ifdef __cplusplus
}
#endif

#endif  // G1_INTERFACES__MSG__DETAIL__OBJECT_IK_SORTED__STRUCT_H_
