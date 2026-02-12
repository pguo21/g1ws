// NOLINT: This file starts with a BOM since it contain non-ASCII characters
// generated from rosidl_generator_c/resource/idl__struct.h.em
// with input from g1_interfaces:msg/GraspCOMP.idl
// generated code does not contain a copyright notice

#ifndef G1_INTERFACES__MSG__DETAIL__GRASP_COMP__STRUCT_H_
#define G1_INTERFACES__MSG__DETAIL__GRASP_COMP__STRUCT_H_

#ifdef __cplusplus
extern "C"
{
#endif

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>


// Constants defined in the message

/// Struct defined in msg/GraspCOMP in the package g1_interfaces.
/**
  * GraspCOMP: 对应文档中的 grasp_COMP
  * 抓取点额外信息 (与 graspPose_stamped 同级)
  *
  * 注意: 此结构体可扩展，目前只有 confidence
  * 未来可能添加: gripper_width, approach_direction, etc.
 */
typedef struct g1_interfaces__msg__GraspCOMP
{
  /// 抓取置信度 [0, 1]
  double confidence;
} g1_interfaces__msg__GraspCOMP;

// Struct for a sequence of g1_interfaces__msg__GraspCOMP.
typedef struct g1_interfaces__msg__GraspCOMP__Sequence
{
  g1_interfaces__msg__GraspCOMP * data;
  /// The number of valid items in data
  size_t size;
  /// The number of allocated items in data
  size_t capacity;
} g1_interfaces__msg__GraspCOMP__Sequence;

#ifdef __cplusplus
}
#endif

#endif  // G1_INTERFACES__MSG__DETAIL__GRASP_COMP__STRUCT_H_
