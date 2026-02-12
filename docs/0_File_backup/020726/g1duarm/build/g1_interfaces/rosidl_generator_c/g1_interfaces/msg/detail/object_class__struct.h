// NOLINT: This file starts with a BOM since it contain non-ASCII characters
// generated from rosidl_generator_c/resource/idl__struct.h.em
// with input from g1_interfaces:msg/ObjectClass.idl
// generated code does not contain a copyright notice

#ifndef G1_INTERFACES__MSG__DETAIL__OBJECT_CLASS__STRUCT_H_
#define G1_INTERFACES__MSG__DETAIL__OBJECT_CLASS__STRUCT_H_

#ifdef __cplusplus
extern "C"
{
#endif

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>


// Constants defined in the message

// Include directives for member types
// Member 'name'
// Member 'type'
#include "rosidl_runtime_c/string.h"

/// Struct defined in msg/ObjectClass in the package g1_interfaces.
/**
  * ObjectClass: 对应文档中的 class<name, type>
  * 物体类别信息
 */
typedef struct g1_interfaces__msg__ObjectClass
{
  /// 物体名称 (必须)
  rosidl_runtime_c__String name;
  /// 物体类型 (必须)
  rosidl_runtime_c__String type;
} g1_interfaces__msg__ObjectClass;

// Struct for a sequence of g1_interfaces__msg__ObjectClass.
typedef struct g1_interfaces__msg__ObjectClass__Sequence
{
  g1_interfaces__msg__ObjectClass * data;
  /// The number of valid items in data
  size_t size;
  /// The number of allocated items in data
  size_t capacity;
} g1_interfaces__msg__ObjectClass__Sequence;

#ifdef __cplusplus
}
#endif

#endif  // G1_INTERFACES__MSG__DETAIL__OBJECT_CLASS__STRUCT_H_
