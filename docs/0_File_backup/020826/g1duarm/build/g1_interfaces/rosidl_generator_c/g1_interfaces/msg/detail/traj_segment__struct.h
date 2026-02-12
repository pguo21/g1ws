// NOLINT: This file starts with a BOM since it contain non-ASCII characters
// generated from rosidl_generator_c/resource/idl__struct.h.em
// with input from g1_interfaces:msg/TrajSegment.idl
// generated code does not contain a copyright notice

#ifndef G1_INTERFACES__MSG__DETAIL__TRAJ_SEGMENT__STRUCT_H_
#define G1_INTERFACES__MSG__DETAIL__TRAJ_SEGMENT__STRUCT_H_

#ifdef __cplusplus
extern "C"
{
#endif

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>


// Constants defined in the message

/// Constant 'FREE_SPACE'.
/**
  * segment_type 枚举常量
  * 自由空间轨迹（从当前位置到 offset 或 offset 之间的轨迹）
 */
enum
{
  g1_interfaces__msg__TrajSegment__FREE_SPACE = 0
};

/// Constant 'LINEAR_SEG1'.
/**
  * 线性轨迹第一段（offset → target）
 */
enum
{
  g1_interfaces__msg__TrajSegment__LINEAR_SEG1 = 1
};

/// Constant 'LINEAR_SEG2'.
/**
  * 线性轨迹第二段（target → offset）
 */
enum
{
  g1_interfaces__msg__TrajSegment__LINEAR_SEG2 = 2
};

/// Struct defined in msg/TrajSegment in the package g1_interfaces.
/**
  * TrajSegment: 对应 traj_segment<segment_type, boundary_index>
  * 轨迹分段信息（用于 ExecutionMotion 分段执行）
 */
typedef struct g1_interfaces__msg__TrajSegment
{
  /// 轨迹分段类型
  uint8_t segment_type;
  /// boundary_index: 轨迹分段边界索引
  /// - 对于 FREE_SPACE：boundary_index = -1（无分段）
  /// - 对于 LINEAR_SEG1 和 LINEAR_SEG2：记录在原始融合轨迹中的 points[] 边界索引
  int32_t boundary_index;
} g1_interfaces__msg__TrajSegment;

// Struct for a sequence of g1_interfaces__msg__TrajSegment.
typedef struct g1_interfaces__msg__TrajSegment__Sequence
{
  g1_interfaces__msg__TrajSegment * data;
  /// The number of valid items in data
  size_t size;
  /// The number of allocated items in data
  size_t capacity;
} g1_interfaces__msg__TrajSegment__Sequence;

#ifdef __cplusplus
}
#endif

#endif  // G1_INTERFACES__MSG__DETAIL__TRAJ_SEGMENT__STRUCT_H_
