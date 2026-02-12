// generated from rosidl_typesupport_fastrtps_c/resource/idl__type_support_c.cpp.em
// with input from g1_interfaces:msg/ExecuteStatus.idl
// generated code does not contain a copyright notice
#include "g1_interfaces/msg/detail/execute_status__rosidl_typesupport_fastrtps_c.h"


#include <cassert>
#include <limits>
#include <string>
#include "rosidl_typesupport_fastrtps_c/identifier.h"
#include "rosidl_typesupport_fastrtps_c/wstring_conversion.hpp"
#include "rosidl_typesupport_fastrtps_cpp/message_type_support.h"
#include "g1_interfaces/msg/rosidl_typesupport_fastrtps_c__visibility_control.h"
#include "g1_interfaces/msg/detail/execute_status__struct.h"
#include "g1_interfaces/msg/detail/execute_status__functions.h"
#include "fastcdr/Cdr.h"

#ifndef _WIN32
# pragma GCC diagnostic push
# pragma GCC diagnostic ignored "-Wunused-parameter"
# ifdef __clang__
#  pragma clang diagnostic ignored "-Wdeprecated-register"
#  pragma clang diagnostic ignored "-Wreturn-type-c-linkage"
# endif
#endif
#ifndef _WIN32
# pragma GCC diagnostic pop
#endif

// includes and forward declarations of message dependencies and their conversion functions

#if defined(__cplusplus)
extern "C"
{
#endif

#include "g1_interfaces/msg/detail/arm_states__functions.h"  // arm_states
#include "g1_interfaces/msg/detail/err_msg__functions.h"  // err
#include "g1_interfaces/msg/detail/object_info__functions.h"  // object_info
#include "rosidl_runtime_c/string.h"  // info, retryable
#include "rosidl_runtime_c/string_functions.h"  // info, retryable

// forward declare type support functions
size_t get_serialized_size_g1_interfaces__msg__ArmStates(
  const void * untyped_ros_message,
  size_t current_alignment);

size_t max_serialized_size_g1_interfaces__msg__ArmStates(
  bool & full_bounded,
  bool & is_plain,
  size_t current_alignment);

const rosidl_message_type_support_t *
  ROSIDL_TYPESUPPORT_INTERFACE__MESSAGE_SYMBOL_NAME(rosidl_typesupport_fastrtps_c, g1_interfaces, msg, ArmStates)();
size_t get_serialized_size_g1_interfaces__msg__ErrMsg(
  const void * untyped_ros_message,
  size_t current_alignment);

size_t max_serialized_size_g1_interfaces__msg__ErrMsg(
  bool & full_bounded,
  bool & is_plain,
  size_t current_alignment);

const rosidl_message_type_support_t *
  ROSIDL_TYPESUPPORT_INTERFACE__MESSAGE_SYMBOL_NAME(rosidl_typesupport_fastrtps_c, g1_interfaces, msg, ErrMsg)();
size_t get_serialized_size_g1_interfaces__msg__ObjectInfo(
  const void * untyped_ros_message,
  size_t current_alignment);

size_t max_serialized_size_g1_interfaces__msg__ObjectInfo(
  bool & full_bounded,
  bool & is_plain,
  size_t current_alignment);

const rosidl_message_type_support_t *
  ROSIDL_TYPESUPPORT_INTERFACE__MESSAGE_SYMBOL_NAME(rosidl_typesupport_fastrtps_c, g1_interfaces, msg, ObjectInfo)();


using _ExecuteStatus__ros_msg_type = g1_interfaces__msg__ExecuteStatus;

static bool _ExecuteStatus__cdr_serialize(
  const void * untyped_ros_message,
  eprosima::fastcdr::Cdr & cdr)
{
  if (!untyped_ros_message) {
    fprintf(stderr, "ros message handle is null\n");
    return false;
  }
  const _ExecuteStatus__ros_msg_type * ros_message = static_cast<const _ExecuteStatus__ros_msg_type *>(untyped_ros_message);
  // Field name: object_info
  {
    const message_type_support_callbacks_t * callbacks =
      static_cast<const message_type_support_callbacks_t *>(
      ROSIDL_TYPESUPPORT_INTERFACE__MESSAGE_SYMBOL_NAME(
        rosidl_typesupport_fastrtps_c, g1_interfaces, msg, ObjectInfo
      )()->data);
    if (!callbacks->cdr_serialize(
        &ros_message->object_info, cdr))
    {
      return false;
    }
  }

  // Field name: time_use
  {
    cdr << ros_message->time_use;
  }

  // Field name: info
  {
    const rosidl_runtime_c__String * str = &ros_message->info;
    if (str->capacity == 0 || str->capacity <= str->size) {
      fprintf(stderr, "string capacity not greater than size\n");
      return false;
    }
    if (str->data[str->size] != '\0') {
      fprintf(stderr, "string not null-terminated\n");
      return false;
    }
    cdr << str->data;
  }

  // Field name: current_phase
  {
    cdr << ros_message->current_phase;
  }

  // Field name: success
  {
    cdr << (ros_message->success ? true : false);
  }

  // Field name: err
  {
    const message_type_support_callbacks_t * callbacks =
      static_cast<const message_type_support_callbacks_t *>(
      ROSIDL_TYPESUPPORT_INTERFACE__MESSAGE_SYMBOL_NAME(
        rosidl_typesupport_fastrtps_c, g1_interfaces, msg, ErrMsg
      )()->data);
    if (!callbacks->cdr_serialize(
        &ros_message->err, cdr))
    {
      return false;
    }
  }

  // Field name: arm_states
  {
    const message_type_support_callbacks_t * callbacks =
      static_cast<const message_type_support_callbacks_t *>(
      ROSIDL_TYPESUPPORT_INTERFACE__MESSAGE_SYMBOL_NAME(
        rosidl_typesupport_fastrtps_c, g1_interfaces, msg, ArmStates
      )()->data);
    if (!callbacks->cdr_serialize(
        &ros_message->arm_states, cdr))
    {
      return false;
    }
  }

  // Field name: retryable
  {
    const rosidl_runtime_c__String * str = &ros_message->retryable;
    if (str->capacity == 0 || str->capacity <= str->size) {
      fprintf(stderr, "string capacity not greater than size\n");
      return false;
    }
    if (str->data[str->size] != '\0') {
      fprintf(stderr, "string not null-terminated\n");
      return false;
    }
    cdr << str->data;
  }

  return true;
}

static bool _ExecuteStatus__cdr_deserialize(
  eprosima::fastcdr::Cdr & cdr,
  void * untyped_ros_message)
{
  if (!untyped_ros_message) {
    fprintf(stderr, "ros message handle is null\n");
    return false;
  }
  _ExecuteStatus__ros_msg_type * ros_message = static_cast<_ExecuteStatus__ros_msg_type *>(untyped_ros_message);
  // Field name: object_info
  {
    const message_type_support_callbacks_t * callbacks =
      static_cast<const message_type_support_callbacks_t *>(
      ROSIDL_TYPESUPPORT_INTERFACE__MESSAGE_SYMBOL_NAME(
        rosidl_typesupport_fastrtps_c, g1_interfaces, msg, ObjectInfo
      )()->data);
    if (!callbacks->cdr_deserialize(
        cdr, &ros_message->object_info))
    {
      return false;
    }
  }

  // Field name: time_use
  {
    cdr >> ros_message->time_use;
  }

  // Field name: info
  {
    std::string tmp;
    cdr >> tmp;
    if (!ros_message->info.data) {
      rosidl_runtime_c__String__init(&ros_message->info);
    }
    bool succeeded = rosidl_runtime_c__String__assign(
      &ros_message->info,
      tmp.c_str());
    if (!succeeded) {
      fprintf(stderr, "failed to assign string into field 'info'\n");
      return false;
    }
  }

  // Field name: current_phase
  {
    cdr >> ros_message->current_phase;
  }

  // Field name: success
  {
    uint8_t tmp;
    cdr >> tmp;
    ros_message->success = tmp ? true : false;
  }

  // Field name: err
  {
    const message_type_support_callbacks_t * callbacks =
      static_cast<const message_type_support_callbacks_t *>(
      ROSIDL_TYPESUPPORT_INTERFACE__MESSAGE_SYMBOL_NAME(
        rosidl_typesupport_fastrtps_c, g1_interfaces, msg, ErrMsg
      )()->data);
    if (!callbacks->cdr_deserialize(
        cdr, &ros_message->err))
    {
      return false;
    }
  }

  // Field name: arm_states
  {
    const message_type_support_callbacks_t * callbacks =
      static_cast<const message_type_support_callbacks_t *>(
      ROSIDL_TYPESUPPORT_INTERFACE__MESSAGE_SYMBOL_NAME(
        rosidl_typesupport_fastrtps_c, g1_interfaces, msg, ArmStates
      )()->data);
    if (!callbacks->cdr_deserialize(
        cdr, &ros_message->arm_states))
    {
      return false;
    }
  }

  // Field name: retryable
  {
    std::string tmp;
    cdr >> tmp;
    if (!ros_message->retryable.data) {
      rosidl_runtime_c__String__init(&ros_message->retryable);
    }
    bool succeeded = rosidl_runtime_c__String__assign(
      &ros_message->retryable,
      tmp.c_str());
    if (!succeeded) {
      fprintf(stderr, "failed to assign string into field 'retryable'\n");
      return false;
    }
  }

  return true;
}  // NOLINT(readability/fn_size)

ROSIDL_TYPESUPPORT_FASTRTPS_C_PUBLIC_g1_interfaces
size_t get_serialized_size_g1_interfaces__msg__ExecuteStatus(
  const void * untyped_ros_message,
  size_t current_alignment)
{
  const _ExecuteStatus__ros_msg_type * ros_message = static_cast<const _ExecuteStatus__ros_msg_type *>(untyped_ros_message);
  (void)ros_message;
  size_t initial_alignment = current_alignment;

  const size_t padding = 4;
  const size_t wchar_size = 4;
  (void)padding;
  (void)wchar_size;

  // field.name object_info

  current_alignment += get_serialized_size_g1_interfaces__msg__ObjectInfo(
    &(ros_message->object_info), current_alignment);
  // field.name time_use
  {
    size_t item_size = sizeof(ros_message->time_use);
    current_alignment += item_size +
      eprosima::fastcdr::Cdr::alignment(current_alignment, item_size);
  }
  // field.name info
  current_alignment += padding +
    eprosima::fastcdr::Cdr::alignment(current_alignment, padding) +
    (ros_message->info.size + 1);
  // field.name current_phase
  {
    size_t item_size = sizeof(ros_message->current_phase);
    current_alignment += item_size +
      eprosima::fastcdr::Cdr::alignment(current_alignment, item_size);
  }
  // field.name success
  {
    size_t item_size = sizeof(ros_message->success);
    current_alignment += item_size +
      eprosima::fastcdr::Cdr::alignment(current_alignment, item_size);
  }
  // field.name err

  current_alignment += get_serialized_size_g1_interfaces__msg__ErrMsg(
    &(ros_message->err), current_alignment);
  // field.name arm_states

  current_alignment += get_serialized_size_g1_interfaces__msg__ArmStates(
    &(ros_message->arm_states), current_alignment);
  // field.name retryable
  current_alignment += padding +
    eprosima::fastcdr::Cdr::alignment(current_alignment, padding) +
    (ros_message->retryable.size + 1);

  return current_alignment - initial_alignment;
}

static uint32_t _ExecuteStatus__get_serialized_size(const void * untyped_ros_message)
{
  return static_cast<uint32_t>(
    get_serialized_size_g1_interfaces__msg__ExecuteStatus(
      untyped_ros_message, 0));
}

ROSIDL_TYPESUPPORT_FASTRTPS_C_PUBLIC_g1_interfaces
size_t max_serialized_size_g1_interfaces__msg__ExecuteStatus(
  bool & full_bounded,
  bool & is_plain,
  size_t current_alignment)
{
  size_t initial_alignment = current_alignment;

  const size_t padding = 4;
  const size_t wchar_size = 4;
  size_t last_member_size = 0;
  (void)last_member_size;
  (void)padding;
  (void)wchar_size;

  full_bounded = true;
  is_plain = true;

  // member: object_info
  {
    size_t array_size = 1;


    last_member_size = 0;
    for (size_t index = 0; index < array_size; ++index) {
      bool inner_full_bounded;
      bool inner_is_plain;
      size_t inner_size;
      inner_size =
        max_serialized_size_g1_interfaces__msg__ObjectInfo(
        inner_full_bounded, inner_is_plain, current_alignment);
      last_member_size += inner_size;
      current_alignment += inner_size;
      full_bounded &= inner_full_bounded;
      is_plain &= inner_is_plain;
    }
  }
  // member: time_use
  {
    size_t array_size = 1;

    last_member_size = array_size * sizeof(uint32_t);
    current_alignment += array_size * sizeof(uint32_t) +
      eprosima::fastcdr::Cdr::alignment(current_alignment, sizeof(uint32_t));
  }
  // member: info
  {
    size_t array_size = 1;

    full_bounded = false;
    is_plain = false;
    for (size_t index = 0; index < array_size; ++index) {
      current_alignment += padding +
        eprosima::fastcdr::Cdr::alignment(current_alignment, padding) +
        1;
    }
  }
  // member: current_phase
  {
    size_t array_size = 1;

    last_member_size = array_size * sizeof(uint8_t);
    current_alignment += array_size * sizeof(uint8_t);
  }
  // member: success
  {
    size_t array_size = 1;

    last_member_size = array_size * sizeof(uint8_t);
    current_alignment += array_size * sizeof(uint8_t);
  }
  // member: err
  {
    size_t array_size = 1;


    last_member_size = 0;
    for (size_t index = 0; index < array_size; ++index) {
      bool inner_full_bounded;
      bool inner_is_plain;
      size_t inner_size;
      inner_size =
        max_serialized_size_g1_interfaces__msg__ErrMsg(
        inner_full_bounded, inner_is_plain, current_alignment);
      last_member_size += inner_size;
      current_alignment += inner_size;
      full_bounded &= inner_full_bounded;
      is_plain &= inner_is_plain;
    }
  }
  // member: arm_states
  {
    size_t array_size = 1;


    last_member_size = 0;
    for (size_t index = 0; index < array_size; ++index) {
      bool inner_full_bounded;
      bool inner_is_plain;
      size_t inner_size;
      inner_size =
        max_serialized_size_g1_interfaces__msg__ArmStates(
        inner_full_bounded, inner_is_plain, current_alignment);
      last_member_size += inner_size;
      current_alignment += inner_size;
      full_bounded &= inner_full_bounded;
      is_plain &= inner_is_plain;
    }
  }
  // member: retryable
  {
    size_t array_size = 1;

    full_bounded = false;
    is_plain = false;
    for (size_t index = 0; index < array_size; ++index) {
      current_alignment += padding +
        eprosima::fastcdr::Cdr::alignment(current_alignment, padding) +
        1;
    }
  }

  size_t ret_val = current_alignment - initial_alignment;
  if (is_plain) {
    // All members are plain, and type is not empty.
    // We still need to check that the in-memory alignment
    // is the same as the CDR mandated alignment.
    using DataType = g1_interfaces__msg__ExecuteStatus;
    is_plain =
      (
      offsetof(DataType, retryable) +
      last_member_size
      ) == ret_val;
  }

  return ret_val;
}

static size_t _ExecuteStatus__max_serialized_size(char & bounds_info)
{
  bool full_bounded;
  bool is_plain;
  size_t ret_val;

  ret_val = max_serialized_size_g1_interfaces__msg__ExecuteStatus(
    full_bounded, is_plain, 0);

  bounds_info =
    is_plain ? ROSIDL_TYPESUPPORT_FASTRTPS_PLAIN_TYPE :
    full_bounded ? ROSIDL_TYPESUPPORT_FASTRTPS_BOUNDED_TYPE : ROSIDL_TYPESUPPORT_FASTRTPS_UNBOUNDED_TYPE;
  return ret_val;
}


static message_type_support_callbacks_t __callbacks_ExecuteStatus = {
  "g1_interfaces::msg",
  "ExecuteStatus",
  _ExecuteStatus__cdr_serialize,
  _ExecuteStatus__cdr_deserialize,
  _ExecuteStatus__get_serialized_size,
  _ExecuteStatus__max_serialized_size
};

static rosidl_message_type_support_t _ExecuteStatus__type_support = {
  rosidl_typesupport_fastrtps_c__identifier,
  &__callbacks_ExecuteStatus,
  get_message_typesupport_handle_function,
};

const rosidl_message_type_support_t *
ROSIDL_TYPESUPPORT_INTERFACE__MESSAGE_SYMBOL_NAME(rosidl_typesupport_fastrtps_c, g1_interfaces, msg, ExecuteStatus)() {
  return &_ExecuteStatus__type_support;
}

#if defined(__cplusplus)
}
#endif
