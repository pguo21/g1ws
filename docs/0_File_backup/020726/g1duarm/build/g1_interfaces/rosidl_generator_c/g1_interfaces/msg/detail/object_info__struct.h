// NOLINT: This file starts with a BOM since it contain non-ASCII characters
// generated from rosidl_generator_c/resource/idl__struct.h.em
// with input from g1_interfaces:msg/ObjectInfo.idl
// generated code does not contain a copyright notice

#ifndef G1_INTERFACES__MSG__DETAIL__OBJECT_INFO__STRUCT_H_
#define G1_INTERFACES__MSG__DETAIL__OBJECT_INFO__STRUCT_H_

#ifdef __cplusplus
extern "C"
{
#endif

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>


// Constants defined in the message

// Include directives for member types
// Member 'object_class'
#include "g1_interfaces/msg/detail/object_class__struct.h"

/// Struct defined in msg/ObjectInfo in the package g1_interfaces.
/**
  * ObjectInfo: 对应文档中的 object_INFO<object_id, class>
  * 物体信息
  *
  * 包含:
  * - object_id: 物体唯一标识
  * - object_class: 物体类别 (ObjectClass)
 */
typedef struct g1_interfaces__msg__ObjectInfo
{
  int32_t object_id;
  /// class<name, type> (字段名改为 object_class 避免 C++ 保留字冲突)
  g1_interfaces__msg__ObjectClass object_class;
} g1_interfaces__msg__ObjectInfo;

// Struct for a sequence of g1_interfaces__msg__ObjectInfo.
typedef struct g1_interfaces__msg__ObjectInfo__Sequence
{
  g1_interfaces__msg__ObjectInfo * data;
  /// The number of valid items in data
  size_t size;
  /// The number of allocated items in data
  size_t capacity;
} g1_interfaces__msg__ObjectInfo__Sequence;

#ifdef __cplusplus
}
#endif

#endif  // G1_INTERFACES__MSG__DETAIL__OBJECT_INFO__STRUCT_H_
