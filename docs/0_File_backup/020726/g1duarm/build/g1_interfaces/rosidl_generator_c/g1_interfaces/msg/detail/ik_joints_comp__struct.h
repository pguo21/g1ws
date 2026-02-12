// NOLINT: This file starts with a BOM since it contain non-ASCII characters
// generated from rosidl_generator_c/resource/idl__struct.h.em
// with input from g1_interfaces:msg/IKJointsComp.idl
// generated code does not contain a copyright notice

#ifndef G1_INTERFACES__MSG__DETAIL__IK_JOINTS_COMP__STRUCT_H_
#define G1_INTERFACES__MSG__DETAIL__IK_JOINTS_COMP__STRUCT_H_

#ifdef __cplusplus
extern "C"
{
#endif

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>


// Constants defined in the message

// Include directives for member types
// Member 'action_comp'
#include "g1_interfaces/msg/detail/action_comp__struct.h"

/// Struct defined in msg/IKJointsComp in the package g1_interfaces.
/**
  * IKJointsComp: 对应 ikJoints_COMP
  * IK 代价详情，来自 ik_jointCostFunction()
  *
  * 文档 0.5:
  * ikJoints_COMP<Cost_Displ, Cost_Limit, Cost_Manip, Cost_Flip, Cost_Total, action_COMP>
 */
typedef struct g1_interfaces__msg__IKJointsComp
{
  /// 各项代价成本
  /// 加权关节位移成本
  double cost_displ;
  /// 关节限位成本
  double cost_limit;
  /// 可操作度成本
  double cost_manip;
  /// 连续性成本 (符号突变惩罚)
  double cost_flip;
  /// 总代价 = λ1*Displ + λ2*Limit + λ3*Manip + λ4*Flip
  double cost_total;
  /// 操作信息
  g1_interfaces__msg__ActionComp action_comp;
} g1_interfaces__msg__IKJointsComp;

// Struct for a sequence of g1_interfaces__msg__IKJointsComp.
typedef struct g1_interfaces__msg__IKJointsComp__Sequence
{
  g1_interfaces__msg__IKJointsComp * data;
  /// The number of valid items in data
  size_t size;
  /// The number of allocated items in data
  size_t capacity;
} g1_interfaces__msg__IKJointsComp__Sequence;

#ifdef __cplusplus
}
#endif

#endif  // G1_INTERFACES__MSG__DETAIL__IK_JOINTS_COMP__STRUCT_H_
