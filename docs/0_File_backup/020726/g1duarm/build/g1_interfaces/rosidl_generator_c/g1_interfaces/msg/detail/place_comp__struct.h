// NOLINT: This file starts with a BOM since it contain non-ASCII characters
// generated from rosidl_generator_c/resource/idl__struct.h.em
// with input from g1_interfaces:msg/PlaceCOMP.idl
// generated code does not contain a copyright notice

#ifndef G1_INTERFACES__MSG__DETAIL__PLACE_COMP__STRUCT_H_
#define G1_INTERFACES__MSG__DETAIL__PLACE_COMP__STRUCT_H_

#ifdef __cplusplus
extern "C"
{
#endif

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>


// Constants defined in the message

/// Struct defined in msg/PlaceCOMP in the package g1_interfaces.
/**
  * PlaceCOMP: 对应文档中的 place_COMP
  * 放置点额外信息 (与 placePose_stamped 同级)
  *
  * 注意: 此结构体可扩展，目前只有 confidence
  * 文档说明: "如果没有就为空"
  * 未来可能添加: placement_stability, clearance, etc.
 */
typedef struct g1_interfaces__msg__PlaceCOMP
{
  /// 放置置信度 [0, 1]，可选，无则为 0
  double confidence;
} g1_interfaces__msg__PlaceCOMP;

// Struct for a sequence of g1_interfaces__msg__PlaceCOMP.
typedef struct g1_interfaces__msg__PlaceCOMP__Sequence
{
  g1_interfaces__msg__PlaceCOMP * data;
  /// The number of valid items in data
  size_t size;
  /// The number of allocated items in data
  size_t capacity;
} g1_interfaces__msg__PlaceCOMP__Sequence;

#ifdef __cplusplus
}
#endif

#endif  // G1_INTERFACES__MSG__DETAIL__PLACE_COMP__STRUCT_H_
