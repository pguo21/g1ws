// generated from rosidl_typesupport_fastrtps_c/resource/idl__type_support_c.cpp.em
// with input from g1_interfaces:msg/IKJointsComp.idl
// generated code does not contain a copyright notice
#include "g1_interfaces/msg/detail/ik_joints_comp__rosidl_typesupport_fastrtps_c.h"


#include <cassert>
#include <limits>
#include <string>
#include "rosidl_typesupport_fastrtps_c/identifier.h"
#include "rosidl_typesupport_fastrtps_c/wstring_conversion.hpp"
#include "rosidl_typesupport_fastrtps_cpp/message_type_support.h"
#include "g1_interfaces/msg/rosidl_typesupport_fastrtps_c__visibility_control.h"
#include "g1_interfaces/msg/detail/ik_joints_comp__struct.h"
#include "g1_interfaces/msg/detail/ik_joints_comp__functions.h"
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

#include "g1_interfaces/msg/detail/action_comp__functions.h"  // action_comp

// forward declare type support functions
size_t get_serialized_size_g1_interfaces__msg__ActionComp(
  const void * untyped_ros_message,
  size_t current_alignment);

size_t max_serialized_size_g1_interfaces__msg__ActionComp(
  bool & full_bounded,
  bool & is_plain,
  size_t current_alignment);

const rosidl_message_type_support_t *
  ROSIDL_TYPESUPPORT_INTERFACE__MESSAGE_SYMBOL_NAME(rosidl_typesupport_fastrtps_c, g1_interfaces, msg, ActionComp)();


using _IKJointsComp__ros_msg_type = g1_interfaces__msg__IKJointsComp;

static bool _IKJointsComp__cdr_serialize(
  const void * untyped_ros_message,
  eprosima::fastcdr::Cdr & cdr)
{
  if (!untyped_ros_message) {
    fprintf(stderr, "ros message handle is null\n");
    return false;
  }
  const _IKJointsComp__ros_msg_type * ros_message = static_cast<const _IKJointsComp__ros_msg_type *>(untyped_ros_message);
  // Field name: cost_displ
  {
    cdr << ros_message->cost_displ;
  }

  // Field name: cost_limit
  {
    cdr << ros_message->cost_limit;
  }

  // Field name: cost_manip
  {
    cdr << ros_message->cost_manip;
  }

  // Field name: cost_flip
  {
    cdr << ros_message->cost_flip;
  }

  // Field name: cost_total
  {
    cdr << ros_message->cost_total;
  }

  // Field name: action_comp
  {
    const message_type_support_callbacks_t * callbacks =
      static_cast<const message_type_support_callbacks_t *>(
      ROSIDL_TYPESUPPORT_INTERFACE__MESSAGE_SYMBOL_NAME(
        rosidl_typesupport_fastrtps_c, g1_interfaces, msg, ActionComp
      )()->data);
    if (!callbacks->cdr_serialize(
        &ros_message->action_comp, cdr))
    {
      return false;
    }
  }

  return true;
}

static bool _IKJointsComp__cdr_deserialize(
  eprosima::fastcdr::Cdr & cdr,
  void * untyped_ros_message)
{
  if (!untyped_ros_message) {
    fprintf(stderr, "ros message handle is null\n");
    return false;
  }
  _IKJointsComp__ros_msg_type * ros_message = static_cast<_IKJointsComp__ros_msg_type *>(untyped_ros_message);
  // Field name: cost_displ
  {
    cdr >> ros_message->cost_displ;
  }

  // Field name: cost_limit
  {
    cdr >> ros_message->cost_limit;
  }

  // Field name: cost_manip
  {
    cdr >> ros_message->cost_manip;
  }

  // Field name: cost_flip
  {
    cdr >> ros_message->cost_flip;
  }

  // Field name: cost_total
  {
    cdr >> ros_message->cost_total;
  }

  // Field name: action_comp
  {
    const message_type_support_callbacks_t * callbacks =
      static_cast<const message_type_support_callbacks_t *>(
      ROSIDL_TYPESUPPORT_INTERFACE__MESSAGE_SYMBOL_NAME(
        rosidl_typesupport_fastrtps_c, g1_interfaces, msg, ActionComp
      )()->data);
    if (!callbacks->cdr_deserialize(
        cdr, &ros_message->action_comp))
    {
      return false;
    }
  }

  return true;
}  // NOLINT(readability/fn_size)

ROSIDL_TYPESUPPORT_FASTRTPS_C_PUBLIC_g1_interfaces
size_t get_serialized_size_g1_interfaces__msg__IKJointsComp(
  const void * untyped_ros_message,
  size_t current_alignment)
{
  const _IKJointsComp__ros_msg_type * ros_message = static_cast<const _IKJointsComp__ros_msg_type *>(untyped_ros_message);
  (void)ros_message;
  size_t initial_alignment = current_alignment;

  const size_t padding = 4;
  const size_t wchar_size = 4;
  (void)padding;
  (void)wchar_size;

  // field.name cost_displ
  {
    size_t item_size = sizeof(ros_message->cost_displ);
    current_alignment += item_size +
      eprosima::fastcdr::Cdr::alignment(current_alignment, item_size);
  }
  // field.name cost_limit
  {
    size_t item_size = sizeof(ros_message->cost_limit);
    current_alignment += item_size +
      eprosima::fastcdr::Cdr::alignment(current_alignment, item_size);
  }
  // field.name cost_manip
  {
    size_t item_size = sizeof(ros_message->cost_manip);
    current_alignment += item_size +
      eprosima::fastcdr::Cdr::alignment(current_alignment, item_size);
  }
  // field.name cost_flip
  {
    size_t item_size = sizeof(ros_message->cost_flip);
    current_alignment += item_size +
      eprosima::fastcdr::Cdr::alignment(current_alignment, item_size);
  }
  // field.name cost_total
  {
    size_t item_size = sizeof(ros_message->cost_total);
    current_alignment += item_size +
      eprosima::fastcdr::Cdr::alignment(current_alignment, item_size);
  }
  // field.name action_comp

  current_alignment += get_serialized_size_g1_interfaces__msg__ActionComp(
    &(ros_message->action_comp), current_alignment);

  return current_alignment - initial_alignment;
}

static uint32_t _IKJointsComp__get_serialized_size(const void * untyped_ros_message)
{
  return static_cast<uint32_t>(
    get_serialized_size_g1_interfaces__msg__IKJointsComp(
      untyped_ros_message, 0));
}

ROSIDL_TYPESUPPORT_FASTRTPS_C_PUBLIC_g1_interfaces
size_t max_serialized_size_g1_interfaces__msg__IKJointsComp(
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

  // member: cost_displ
  {
    size_t array_size = 1;

    last_member_size = array_size * sizeof(uint64_t);
    current_alignment += array_size * sizeof(uint64_t) +
      eprosima::fastcdr::Cdr::alignment(current_alignment, sizeof(uint64_t));
  }
  // member: cost_limit
  {
    size_t array_size = 1;

    last_member_size = array_size * sizeof(uint64_t);
    current_alignment += array_size * sizeof(uint64_t) +
      eprosima::fastcdr::Cdr::alignment(current_alignment, sizeof(uint64_t));
  }
  // member: cost_manip
  {
    size_t array_size = 1;

    last_member_size = array_size * sizeof(uint64_t);
    current_alignment += array_size * sizeof(uint64_t) +
      eprosima::fastcdr::Cdr::alignment(current_alignment, sizeof(uint64_t));
  }
  // member: cost_flip
  {
    size_t array_size = 1;

    last_member_size = array_size * sizeof(uint64_t);
    current_alignment += array_size * sizeof(uint64_t) +
      eprosima::fastcdr::Cdr::alignment(current_alignment, sizeof(uint64_t));
  }
  // member: cost_total
  {
    size_t array_size = 1;

    last_member_size = array_size * sizeof(uint64_t);
    current_alignment += array_size * sizeof(uint64_t) +
      eprosima::fastcdr::Cdr::alignment(current_alignment, sizeof(uint64_t));
  }
  // member: action_comp
  {
    size_t array_size = 1;


    last_member_size = 0;
    for (size_t index = 0; index < array_size; ++index) {
      bool inner_full_bounded;
      bool inner_is_plain;
      size_t inner_size;
      inner_size =
        max_serialized_size_g1_interfaces__msg__ActionComp(
        inner_full_bounded, inner_is_plain, current_alignment);
      last_member_size += inner_size;
      current_alignment += inner_size;
      full_bounded &= inner_full_bounded;
      is_plain &= inner_is_plain;
    }
  }

  size_t ret_val = current_alignment - initial_alignment;
  if (is_plain) {
    // All members are plain, and type is not empty.
    // We still need to check that the in-memory alignment
    // is the same as the CDR mandated alignment.
    using DataType = g1_interfaces__msg__IKJointsComp;
    is_plain =
      (
      offsetof(DataType, action_comp) +
      last_member_size
      ) == ret_val;
  }

  return ret_val;
}

static size_t _IKJointsComp__max_serialized_size(char & bounds_info)
{
  bool full_bounded;
  bool is_plain;
  size_t ret_val;

  ret_val = max_serialized_size_g1_interfaces__msg__IKJointsComp(
    full_bounded, is_plain, 0);

  bounds_info =
    is_plain ? ROSIDL_TYPESUPPORT_FASTRTPS_PLAIN_TYPE :
    full_bounded ? ROSIDL_TYPESUPPORT_FASTRTPS_BOUNDED_TYPE : ROSIDL_TYPESUPPORT_FASTRTPS_UNBOUNDED_TYPE;
  return ret_val;
}


static message_type_support_callbacks_t __callbacks_IKJointsComp = {
  "g1_interfaces::msg",
  "IKJointsComp",
  _IKJointsComp__cdr_serialize,
  _IKJointsComp__cdr_deserialize,
  _IKJointsComp__get_serialized_size,
  _IKJointsComp__max_serialized_size
};

static rosidl_message_type_support_t _IKJointsComp__type_support = {
  rosidl_typesupport_fastrtps_c__identifier,
  &__callbacks_IKJointsComp,
  get_message_typesupport_handle_function,
};

const rosidl_message_type_support_t *
ROSIDL_TYPESUPPORT_INTERFACE__MESSAGE_SYMBOL_NAME(rosidl_typesupport_fastrtps_c, g1_interfaces, msg, IKJointsComp)() {
  return &_IKJointsComp__type_support;
}

#if defined(__cplusplus)
}
#endif
