// generated from rosidl_typesupport_fastrtps_cpp/resource/idl__type_support.cpp.em
// with input from g1_interfaces:msg/ExecuteStatus.idl
// generated code does not contain a copyright notice
#include "g1_interfaces/msg/detail/execute_status__rosidl_typesupport_fastrtps_cpp.hpp"
#include "g1_interfaces/msg/detail/execute_status__struct.hpp"

#include <limits>
#include <stdexcept>
#include <string>
#include "rosidl_typesupport_cpp/message_type_support.hpp"
#include "rosidl_typesupport_fastrtps_cpp/identifier.hpp"
#include "rosidl_typesupport_fastrtps_cpp/message_type_support.h"
#include "rosidl_typesupport_fastrtps_cpp/message_type_support_decl.hpp"
#include "rosidl_typesupport_fastrtps_cpp/wstring_conversion.hpp"
#include "fastcdr/Cdr.h"


// forward declaration of message dependencies and their conversion functions
namespace g1_interfaces
{
namespace msg
{
namespace typesupport_fastrtps_cpp
{
bool cdr_serialize(
  const g1_interfaces::msg::ObjectInfo &,
  eprosima::fastcdr::Cdr &);
bool cdr_deserialize(
  eprosima::fastcdr::Cdr &,
  g1_interfaces::msg::ObjectInfo &);
size_t get_serialized_size(
  const g1_interfaces::msg::ObjectInfo &,
  size_t current_alignment);
size_t
max_serialized_size_ObjectInfo(
  bool & full_bounded,
  bool & is_plain,
  size_t current_alignment);
}  // namespace typesupport_fastrtps_cpp
}  // namespace msg
}  // namespace g1_interfaces

namespace g1_interfaces
{
namespace msg
{
namespace typesupport_fastrtps_cpp
{
bool cdr_serialize(
  const g1_interfaces::msg::ErrMsg &,
  eprosima::fastcdr::Cdr &);
bool cdr_deserialize(
  eprosima::fastcdr::Cdr &,
  g1_interfaces::msg::ErrMsg &);
size_t get_serialized_size(
  const g1_interfaces::msg::ErrMsg &,
  size_t current_alignment);
size_t
max_serialized_size_ErrMsg(
  bool & full_bounded,
  bool & is_plain,
  size_t current_alignment);
}  // namespace typesupport_fastrtps_cpp
}  // namespace msg
}  // namespace g1_interfaces

namespace g1_interfaces
{
namespace msg
{
namespace typesupport_fastrtps_cpp
{
bool cdr_serialize(
  const g1_interfaces::msg::ArmStates &,
  eprosima::fastcdr::Cdr &);
bool cdr_deserialize(
  eprosima::fastcdr::Cdr &,
  g1_interfaces::msg::ArmStates &);
size_t get_serialized_size(
  const g1_interfaces::msg::ArmStates &,
  size_t current_alignment);
size_t
max_serialized_size_ArmStates(
  bool & full_bounded,
  bool & is_plain,
  size_t current_alignment);
}  // namespace typesupport_fastrtps_cpp
}  // namespace msg
}  // namespace g1_interfaces


namespace g1_interfaces
{

namespace msg
{

namespace typesupport_fastrtps_cpp
{

bool
ROSIDL_TYPESUPPORT_FASTRTPS_CPP_PUBLIC_g1_interfaces
cdr_serialize(
  const g1_interfaces::msg::ExecuteStatus & ros_message,
  eprosima::fastcdr::Cdr & cdr)
{
  // Member: object_info
  g1_interfaces::msg::typesupport_fastrtps_cpp::cdr_serialize(
    ros_message.object_info,
    cdr);
  // Member: time_use
  cdr << ros_message.time_use;
  // Member: info
  cdr << ros_message.info;
  // Member: current_phase
  cdr << ros_message.current_phase;
  // Member: success
  cdr << (ros_message.success ? true : false);
  // Member: err
  g1_interfaces::msg::typesupport_fastrtps_cpp::cdr_serialize(
    ros_message.err,
    cdr);
  // Member: arm_states
  g1_interfaces::msg::typesupport_fastrtps_cpp::cdr_serialize(
    ros_message.arm_states,
    cdr);
  // Member: retryable
  cdr << ros_message.retryable;
  return true;
}

bool
ROSIDL_TYPESUPPORT_FASTRTPS_CPP_PUBLIC_g1_interfaces
cdr_deserialize(
  eprosima::fastcdr::Cdr & cdr,
  g1_interfaces::msg::ExecuteStatus & ros_message)
{
  // Member: object_info
  g1_interfaces::msg::typesupport_fastrtps_cpp::cdr_deserialize(
    cdr, ros_message.object_info);

  // Member: time_use
  cdr >> ros_message.time_use;

  // Member: info
  cdr >> ros_message.info;

  // Member: current_phase
  cdr >> ros_message.current_phase;

  // Member: success
  {
    uint8_t tmp;
    cdr >> tmp;
    ros_message.success = tmp ? true : false;
  }

  // Member: err
  g1_interfaces::msg::typesupport_fastrtps_cpp::cdr_deserialize(
    cdr, ros_message.err);

  // Member: arm_states
  g1_interfaces::msg::typesupport_fastrtps_cpp::cdr_deserialize(
    cdr, ros_message.arm_states);

  // Member: retryable
  cdr >> ros_message.retryable;

  return true;
}  // NOLINT(readability/fn_size)

size_t
ROSIDL_TYPESUPPORT_FASTRTPS_CPP_PUBLIC_g1_interfaces
get_serialized_size(
  const g1_interfaces::msg::ExecuteStatus & ros_message,
  size_t current_alignment)
{
  size_t initial_alignment = current_alignment;

  const size_t padding = 4;
  const size_t wchar_size = 4;
  (void)padding;
  (void)wchar_size;

  // Member: object_info

  current_alignment +=
    g1_interfaces::msg::typesupport_fastrtps_cpp::get_serialized_size(
    ros_message.object_info, current_alignment);
  // Member: time_use
  {
    size_t item_size = sizeof(ros_message.time_use);
    current_alignment += item_size +
      eprosima::fastcdr::Cdr::alignment(current_alignment, item_size);
  }
  // Member: info
  current_alignment += padding +
    eprosima::fastcdr::Cdr::alignment(current_alignment, padding) +
    (ros_message.info.size() + 1);
  // Member: current_phase
  {
    size_t item_size = sizeof(ros_message.current_phase);
    current_alignment += item_size +
      eprosima::fastcdr::Cdr::alignment(current_alignment, item_size);
  }
  // Member: success
  {
    size_t item_size = sizeof(ros_message.success);
    current_alignment += item_size +
      eprosima::fastcdr::Cdr::alignment(current_alignment, item_size);
  }
  // Member: err

  current_alignment +=
    g1_interfaces::msg::typesupport_fastrtps_cpp::get_serialized_size(
    ros_message.err, current_alignment);
  // Member: arm_states

  current_alignment +=
    g1_interfaces::msg::typesupport_fastrtps_cpp::get_serialized_size(
    ros_message.arm_states, current_alignment);
  // Member: retryable
  current_alignment += padding +
    eprosima::fastcdr::Cdr::alignment(current_alignment, padding) +
    (ros_message.retryable.size() + 1);

  return current_alignment - initial_alignment;
}

size_t
ROSIDL_TYPESUPPORT_FASTRTPS_CPP_PUBLIC_g1_interfaces
max_serialized_size_ExecuteStatus(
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


  // Member: object_info
  {
    size_t array_size = 1;


    last_member_size = 0;
    for (size_t index = 0; index < array_size; ++index) {
      bool inner_full_bounded;
      bool inner_is_plain;
      size_t inner_size =
        g1_interfaces::msg::typesupport_fastrtps_cpp::max_serialized_size_ObjectInfo(
        inner_full_bounded, inner_is_plain, current_alignment);
      last_member_size += inner_size;
      current_alignment += inner_size;
      full_bounded &= inner_full_bounded;
      is_plain &= inner_is_plain;
    }
  }

  // Member: time_use
  {
    size_t array_size = 1;

    last_member_size = array_size * sizeof(uint32_t);
    current_alignment += array_size * sizeof(uint32_t) +
      eprosima::fastcdr::Cdr::alignment(current_alignment, sizeof(uint32_t));
  }

  // Member: info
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

  // Member: current_phase
  {
    size_t array_size = 1;

    last_member_size = array_size * sizeof(uint8_t);
    current_alignment += array_size * sizeof(uint8_t);
  }

  // Member: success
  {
    size_t array_size = 1;

    last_member_size = array_size * sizeof(uint8_t);
    current_alignment += array_size * sizeof(uint8_t);
  }

  // Member: err
  {
    size_t array_size = 1;


    last_member_size = 0;
    for (size_t index = 0; index < array_size; ++index) {
      bool inner_full_bounded;
      bool inner_is_plain;
      size_t inner_size =
        g1_interfaces::msg::typesupport_fastrtps_cpp::max_serialized_size_ErrMsg(
        inner_full_bounded, inner_is_plain, current_alignment);
      last_member_size += inner_size;
      current_alignment += inner_size;
      full_bounded &= inner_full_bounded;
      is_plain &= inner_is_plain;
    }
  }

  // Member: arm_states
  {
    size_t array_size = 1;


    last_member_size = 0;
    for (size_t index = 0; index < array_size; ++index) {
      bool inner_full_bounded;
      bool inner_is_plain;
      size_t inner_size =
        g1_interfaces::msg::typesupport_fastrtps_cpp::max_serialized_size_ArmStates(
        inner_full_bounded, inner_is_plain, current_alignment);
      last_member_size += inner_size;
      current_alignment += inner_size;
      full_bounded &= inner_full_bounded;
      is_plain &= inner_is_plain;
    }
  }

  // Member: retryable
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
    using DataType = g1_interfaces::msg::ExecuteStatus;
    is_plain =
      (
      offsetof(DataType, retryable) +
      last_member_size
      ) == ret_val;
  }

  return ret_val;
}

static bool _ExecuteStatus__cdr_serialize(
  const void * untyped_ros_message,
  eprosima::fastcdr::Cdr & cdr)
{
  auto typed_message =
    static_cast<const g1_interfaces::msg::ExecuteStatus *>(
    untyped_ros_message);
  return cdr_serialize(*typed_message, cdr);
}

static bool _ExecuteStatus__cdr_deserialize(
  eprosima::fastcdr::Cdr & cdr,
  void * untyped_ros_message)
{
  auto typed_message =
    static_cast<g1_interfaces::msg::ExecuteStatus *>(
    untyped_ros_message);
  return cdr_deserialize(cdr, *typed_message);
}

static uint32_t _ExecuteStatus__get_serialized_size(
  const void * untyped_ros_message)
{
  auto typed_message =
    static_cast<const g1_interfaces::msg::ExecuteStatus *>(
    untyped_ros_message);
  return static_cast<uint32_t>(get_serialized_size(*typed_message, 0));
}

static size_t _ExecuteStatus__max_serialized_size(char & bounds_info)
{
  bool full_bounded;
  bool is_plain;
  size_t ret_val;

  ret_val = max_serialized_size_ExecuteStatus(full_bounded, is_plain, 0);

  bounds_info =
    is_plain ? ROSIDL_TYPESUPPORT_FASTRTPS_PLAIN_TYPE :
    full_bounded ? ROSIDL_TYPESUPPORT_FASTRTPS_BOUNDED_TYPE : ROSIDL_TYPESUPPORT_FASTRTPS_UNBOUNDED_TYPE;
  return ret_val;
}

static message_type_support_callbacks_t _ExecuteStatus__callbacks = {
  "g1_interfaces::msg",
  "ExecuteStatus",
  _ExecuteStatus__cdr_serialize,
  _ExecuteStatus__cdr_deserialize,
  _ExecuteStatus__get_serialized_size,
  _ExecuteStatus__max_serialized_size
};

static rosidl_message_type_support_t _ExecuteStatus__handle = {
  rosidl_typesupport_fastrtps_cpp::typesupport_identifier,
  &_ExecuteStatus__callbacks,
  get_message_typesupport_handle_function,
};

}  // namespace typesupport_fastrtps_cpp

}  // namespace msg

}  // namespace g1_interfaces

namespace rosidl_typesupport_fastrtps_cpp
{

template<>
ROSIDL_TYPESUPPORT_FASTRTPS_CPP_EXPORT_g1_interfaces
const rosidl_message_type_support_t *
get_message_type_support_handle<g1_interfaces::msg::ExecuteStatus>()
{
  return &g1_interfaces::msg::typesupport_fastrtps_cpp::_ExecuteStatus__handle;
}

}  // namespace rosidl_typesupport_fastrtps_cpp

#ifdef __cplusplus
extern "C"
{
#endif

const rosidl_message_type_support_t *
ROSIDL_TYPESUPPORT_INTERFACE__MESSAGE_SYMBOL_NAME(rosidl_typesupport_fastrtps_cpp, g1_interfaces, msg, ExecuteStatus)() {
  return &g1_interfaces::msg::typesupport_fastrtps_cpp::_ExecuteStatus__handle;
}

#ifdef __cplusplus
}
#endif
