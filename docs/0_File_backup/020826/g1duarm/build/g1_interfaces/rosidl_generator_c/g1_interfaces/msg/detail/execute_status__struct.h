// NOLINT: This file starts with a BOM since it contain non-ASCII characters
// generated from rosidl_generator_c/resource/idl__struct.h.em
// with input from g1_interfaces:msg/ExecuteStatus.idl
// generated code does not contain a copyright notice

#ifndef G1_INTERFACES__MSG__DETAIL__EXECUTE_STATUS__STRUCT_H_
#define G1_INTERFACES__MSG__DETAIL__EXECUTE_STATUS__STRUCT_H_

#ifdef __cplusplus
extern "C"
{
#endif

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>


// Constants defined in the message

/// Constant 'PHASE_IDLE'.
/**
  * ===== 执行阶段常量 (V2.3) =====
  * 空闲
 */
enum
{
  g1_interfaces__msg__ExecuteStatus__PHASE_IDLE = 0
};

/// Constant 'PHASE_1_GRASP_APPROACH'.
/**
  * 阶段1: Grasp 接近
 */
enum
{
  g1_interfaces__msg__ExecuteStatus__PHASE_1_GRASP_APPROACH = 1
};

/// Constant 'PHASE_2_GRIPPER_CLOSE'.
/**
  * 阶段2: Gripper 关闭
 */
enum
{
  g1_interfaces__msg__ExecuteStatus__PHASE_2_GRIPPER_CLOSE = 2
};

/// Constant 'PHASE_3_RETREAT_APPROACH'.
/**
  * 阶段3: Grasp 离开 + Place 接近
 */
enum
{
  g1_interfaces__msg__ExecuteStatus__PHASE_3_RETREAT_APPROACH = 3
};

/// Constant 'PHASE_4_GRIPPER_OPEN'.
/**
  * 阶段4: Gripper 打开
 */
enum
{
  g1_interfaces__msg__ExecuteStatus__PHASE_4_GRIPPER_OPEN = 4
};

/// Constant 'PHASE_5_PLACE_RETREAT'.
/**
  * 阶段5: Place 离开
 */
enum
{
  g1_interfaces__msg__ExecuteStatus__PHASE_5_PLACE_RETREAT = 5
};

/// Constant 'PHASE_COMPLETE'.
/**
  * 执行完成
 */
enum
{
  g1_interfaces__msg__ExecuteStatus__PHASE_COMPLETE = 6
};

// Include directives for member types
// Member 'object_info'
#include "g1_interfaces/msg/detail/object_info__struct.h"
// Member 'info'
// Member 'retryable'
#include "rosidl_runtime_c/string.h"
// Member 'err'
#include "g1_interfaces/msg/detail/err_msg__struct.h"
// Member 'arm_states'
#include "g1_interfaces/msg/detail/arm_states__struct.h"

/// Struct defined in msg/ExecuteStatus in the package g1_interfaces.
/**
  * ExecuteStatus: 对应文档 execute_Status<object_INFO, timeUSE, string>
  * 轨迹执行结果/状态信息 (V2.3)
 */
typedef struct g1_interfaces__msg__ExecuteStatus
{
  /// ===== 文档定义字段 =====
  /// object_INFO<object_id, class>
  g1_interfaces__msg__ObjectInfo object_info;
  /// 轨迹开始执行了多久 (seconds)
  float time_use;
  /// 反馈的信息 INFO
  rosidl_runtime_c__String info;
  /// ===== 扩展字段 =====
  /// 当前执行阶段 (V2.3)
  uint8_t current_phase;
  bool success;
  g1_interfaces__msg__ErrMsg err;
  g1_interfaces__msg__ArmStates arm_states;
  /// "none", "retryable", "cannot retry"
  rosidl_runtime_c__String retryable;
} g1_interfaces__msg__ExecuteStatus;

// Struct for a sequence of g1_interfaces__msg__ExecuteStatus.
typedef struct g1_interfaces__msg__ExecuteStatus__Sequence
{
  g1_interfaces__msg__ExecuteStatus * data;
  /// The number of valid items in data
  size_t size;
  /// The number of allocated items in data
  size_t capacity;
} g1_interfaces__msg__ExecuteStatus__Sequence;

#ifdef __cplusplus
}
#endif

#endif  // G1_INTERFACES__MSG__DETAIL__EXECUTE_STATUS__STRUCT_H_
