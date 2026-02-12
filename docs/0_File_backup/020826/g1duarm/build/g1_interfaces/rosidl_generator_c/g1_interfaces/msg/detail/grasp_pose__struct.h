// NOLINT: This file starts with a BOM since it contain non-ASCII characters
// generated from rosidl_generator_c/resource/idl__struct.h.em
// with input from g1_interfaces:msg/GraspPose.idl
// generated code does not contain a copyright notice

#ifndef G1_INTERFACES__MSG__DETAIL__GRASP_POSE__STRUCT_H_
#define G1_INTERFACES__MSG__DETAIL__GRASP_POSE__STRUCT_H_

#ifdef __cplusplus
extern "C"
{
#endif

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>


// Constants defined in the message

// Include directives for member types
// Member 'grasp_pose_stamped'
#include "geometry_msgs/msg/detail/pose_stamped__struct.h"
// Member 'grasp_comp'
#include "g1_interfaces/msg/detail/grasp_comp__struct.h"

/// Struct defined in msg/GraspPose in the package g1_interfaces.
/**
  * GraspPose: 对应文档中的 grasp_pose<graspPose_stamped, grasp_COMP>
  * 抓取姿态完整信息
  *
  * 包含:
  * - grasp_pose_stamped: 抓取位姿 (geometry_msgs/PoseStamped)
  * - grasp_comp: 抓取额外信息
 */
typedef struct g1_interfaces__msg__GraspPose
{
  /// 抓取位姿
  geometry_msgs__msg__PoseStamped grasp_pose_stamped;
  /// 抓取额外信息
  g1_interfaces__msg__GraspCOMP grasp_comp;
} g1_interfaces__msg__GraspPose;

// Struct for a sequence of g1_interfaces__msg__GraspPose.
typedef struct g1_interfaces__msg__GraspPose__Sequence
{
  g1_interfaces__msg__GraspPose * data;
  /// The number of valid items in data
  size_t size;
  /// The number of allocated items in data
  size_t capacity;
} g1_interfaces__msg__GraspPose__Sequence;

#ifdef __cplusplus
}
#endif

#endif  // G1_INTERFACES__MSG__DETAIL__GRASP_POSE__STRUCT_H_
