// generated from rosidl_typesupport_fastrtps_c/resource/idl__type_support_c.cpp.em
// with input from g1_interfaces:msg/TrajComp.idl
// generated code does not contain a copyright notice
#include "g1_interfaces/msg/detail/traj_comp__rosidl_typesupport_fastrtps_c.h"


#include <cassert>
#include <limits>
#include <string>
#include "rosidl_typesupport_fastrtps_c/identifier.h"
#include "rosidl_typesupport_fastrtps_c/wstring_conversion.hpp"
#include "rosidl_typesupport_fastrtps_cpp/message_type_support.h"
#include "g1_interfaces/msg/rosidl_typesupport_fastrtps_c__visibility_control.h"
#include "g1_interfaces/msg/detail/traj_comp__struct.h"
#include "g1_interfaces/msg/detail/traj_comp__functions.h"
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

#include "g1_interfaces/msg/detail/traj_segment__functions.h"  // traj_segment
#include "rosidl_runtime_c/string.h"  // planning_stage, segment_name, traj_planner
#include "rosidl_runtime_c/string_functions.h"  // planning_stage, segment_name, traj_planner

// forward declare type support functions
size_t get_serialized_size_g1_interfaces__msg__TrajSegment(
  const void * untyped_ros_message,
  size_t current_alignment);

size_t max_serialized_size_g1_interfaces__msg__TrajSegment(
  bool & full_bounded,
  bool & is_plain,
  size_t current_alignment);

const rosidl_message_type_support_t *
  ROSIDL_TYPESUPPORT_INTERFACE__MESSAGE_SYMBOL_NAME(rosidl_typesupport_fastrtps_c, g1_interfaces, msg, TrajSegment)();


using _TrajComp__ros_msg_type = g1_interfaces__msg__TrajComp;

static bool _TrajComp__cdr_serialize(
  const void * untyped_ros_message,
  eprosima::fastcdr::Cdr & cdr)
{
  if (!untyped_ros_message) {
    fprintf(stderr, "ros message handle is null\n");
    return false;
  }
  const _TrajComp__ros_msg_type * ros_message = static_cast<const _TrajComp__ros_msg_type *>(untyped_ros_message);
  // Field name: traj_planner
  {
    const rosidl_runtime_c__String * str = &ros_message->traj_planner;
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

  // Field name: plan_time
  {
    cdr << ros_message->plan_time;
  }

  // Field name: traj_distance
  {
    cdr << ros_message->traj_distance;
  }

  // Field name: traj_duration
  {
    cdr << ros_message->traj_duration;
  }

  // Field name: max_velocity
  {
    cdr << ros_message->max_velocity;
  }

  // Field name: avg_velocity
  {
    cdr << ros_message->avg_velocity;
  }

  // Field name: max_acceleration
  {
    cdr << ros_message->max_acceleration;
  }

  // Field name: avg_acceleration
  {
    cdr << ros_message->avg_acceleration;
  }

  // Field name: num_points
  {
    cdr << ros_message->num_points;
  }

  // Field name: planning_stage
  {
    const rosidl_runtime_c__String * str = &ros_message->planning_stage;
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

  // Field name: segment_name
  {
    const rosidl_runtime_c__String * str = &ros_message->segment_name;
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

  // Field name: is_stored
  {
    cdr << (ros_message->is_stored ? true : false);
  }

  // Field name: traj_segment
  {
    const message_type_support_callbacks_t * callbacks =
      static_cast<const message_type_support_callbacks_t *>(
      ROSIDL_TYPESUPPORT_INTERFACE__MESSAGE_SYMBOL_NAME(
        rosidl_typesupport_fastrtps_c, g1_interfaces, msg, TrajSegment
      )()->data);
    if (!callbacks->cdr_serialize(
        &ros_message->traj_segment, cdr))
    {
      return false;
    }
  }

  return true;
}

static bool _TrajComp__cdr_deserialize(
  eprosima::fastcdr::Cdr & cdr,
  void * untyped_ros_message)
{
  if (!untyped_ros_message) {
    fprintf(stderr, "ros message handle is null\n");
    return false;
  }
  _TrajComp__ros_msg_type * ros_message = static_cast<_TrajComp__ros_msg_type *>(untyped_ros_message);
  // Field name: traj_planner
  {
    std::string tmp;
    cdr >> tmp;
    if (!ros_message->traj_planner.data) {
      rosidl_runtime_c__String__init(&ros_message->traj_planner);
    }
    bool succeeded = rosidl_runtime_c__String__assign(
      &ros_message->traj_planner,
      tmp.c_str());
    if (!succeeded) {
      fprintf(stderr, "failed to assign string into field 'traj_planner'\n");
      return false;
    }
  }

  // Field name: plan_time
  {
    cdr >> ros_message->plan_time;
  }

  // Field name: traj_distance
  {
    cdr >> ros_message->traj_distance;
  }

  // Field name: traj_duration
  {
    cdr >> ros_message->traj_duration;
  }

  // Field name: max_velocity
  {
    cdr >> ros_message->max_velocity;
  }

  // Field name: avg_velocity
  {
    cdr >> ros_message->avg_velocity;
  }

  // Field name: max_acceleration
  {
    cdr >> ros_message->max_acceleration;
  }

  // Field name: avg_acceleration
  {
    cdr >> ros_message->avg_acceleration;
  }

  // Field name: num_points
  {
    cdr >> ros_message->num_points;
  }

  // Field name: planning_stage
  {
    std::string tmp;
    cdr >> tmp;
    if (!ros_message->planning_stage.data) {
      rosidl_runtime_c__String__init(&ros_message->planning_stage);
    }
    bool succeeded = rosidl_runtime_c__String__assign(
      &ros_message->planning_stage,
      tmp.c_str());
    if (!succeeded) {
      fprintf(stderr, "failed to assign string into field 'planning_stage'\n");
      return false;
    }
  }

  // Field name: segment_name
  {
    std::string tmp;
    cdr >> tmp;
    if (!ros_message->segment_name.data) {
      rosidl_runtime_c__String__init(&ros_message->segment_name);
    }
    bool succeeded = rosidl_runtime_c__String__assign(
      &ros_message->segment_name,
      tmp.c_str());
    if (!succeeded) {
      fprintf(stderr, "failed to assign string into field 'segment_name'\n");
      return false;
    }
  }

  // Field name: is_stored
  {
    uint8_t tmp;
    cdr >> tmp;
    ros_message->is_stored = tmp ? true : false;
  }

  // Field name: traj_segment
  {
    const message_type_support_callbacks_t * callbacks =
      static_cast<const message_type_support_callbacks_t *>(
      ROSIDL_TYPESUPPORT_INTERFACE__MESSAGE_SYMBOL_NAME(
        rosidl_typesupport_fastrtps_c, g1_interfaces, msg, TrajSegment
      )()->data);
    if (!callbacks->cdr_deserialize(
        cdr, &ros_message->traj_segment))
    {
      return false;
    }
  }

  return true;
}  // NOLINT(readability/fn_size)

ROSIDL_TYPESUPPORT_FASTRTPS_C_PUBLIC_g1_interfaces
size_t get_serialized_size_g1_interfaces__msg__TrajComp(
  const void * untyped_ros_message,
  size_t current_alignment)
{
  const _TrajComp__ros_msg_type * ros_message = static_cast<const _TrajComp__ros_msg_type *>(untyped_ros_message);
  (void)ros_message;
  size_t initial_alignment = current_alignment;

  const size_t padding = 4;
  const size_t wchar_size = 4;
  (void)padding;
  (void)wchar_size;

  // field.name traj_planner
  current_alignment += padding +
    eprosima::fastcdr::Cdr::alignment(current_alignment, padding) +
    (ros_message->traj_planner.size + 1);
  // field.name plan_time
  {
    size_t item_size = sizeof(ros_message->plan_time);
    current_alignment += item_size +
      eprosima::fastcdr::Cdr::alignment(current_alignment, item_size);
  }
  // field.name traj_distance
  {
    size_t item_size = sizeof(ros_message->traj_distance);
    current_alignment += item_size +
      eprosima::fastcdr::Cdr::alignment(current_alignment, item_size);
  }
  // field.name traj_duration
  {
    size_t item_size = sizeof(ros_message->traj_duration);
    current_alignment += item_size +
      eprosima::fastcdr::Cdr::alignment(current_alignment, item_size);
  }
  // field.name max_velocity
  {
    size_t item_size = sizeof(ros_message->max_velocity);
    current_alignment += item_size +
      eprosima::fastcdr::Cdr::alignment(current_alignment, item_size);
  }
  // field.name avg_velocity
  {
    size_t item_size = sizeof(ros_message->avg_velocity);
    current_alignment += item_size +
      eprosima::fastcdr::Cdr::alignment(current_alignment, item_size);
  }
  // field.name max_acceleration
  {
    size_t item_size = sizeof(ros_message->max_acceleration);
    current_alignment += item_size +
      eprosima::fastcdr::Cdr::alignment(current_alignment, item_size);
  }
  // field.name avg_acceleration
  {
    size_t item_size = sizeof(ros_message->avg_acceleration);
    current_alignment += item_size +
      eprosima::fastcdr::Cdr::alignment(current_alignment, item_size);
  }
  // field.name num_points
  {
    size_t item_size = sizeof(ros_message->num_points);
    current_alignment += item_size +
      eprosima::fastcdr::Cdr::alignment(current_alignment, item_size);
  }
  // field.name planning_stage
  current_alignment += padding +
    eprosima::fastcdr::Cdr::alignment(current_alignment, padding) +
    (ros_message->planning_stage.size + 1);
  // field.name segment_name
  current_alignment += padding +
    eprosima::fastcdr::Cdr::alignment(current_alignment, padding) +
    (ros_message->segment_name.size + 1);
  // field.name is_stored
  {
    size_t item_size = sizeof(ros_message->is_stored);
    current_alignment += item_size +
      eprosima::fastcdr::Cdr::alignment(current_alignment, item_size);
  }
  // field.name traj_segment

  current_alignment += get_serialized_size_g1_interfaces__msg__TrajSegment(
    &(ros_message->traj_segment), current_alignment);

  return current_alignment - initial_alignment;
}

static uint32_t _TrajComp__get_serialized_size(const void * untyped_ros_message)
{
  return static_cast<uint32_t>(
    get_serialized_size_g1_interfaces__msg__TrajComp(
      untyped_ros_message, 0));
}

ROSIDL_TYPESUPPORT_FASTRTPS_C_PUBLIC_g1_interfaces
size_t max_serialized_size_g1_interfaces__msg__TrajComp(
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

  // member: traj_planner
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
  // member: plan_time
  {
    size_t array_size = 1;

    last_member_size = array_size * sizeof(uint64_t);
    current_alignment += array_size * sizeof(uint64_t) +
      eprosima::fastcdr::Cdr::alignment(current_alignment, sizeof(uint64_t));
  }
  // member: traj_distance
  {
    size_t array_size = 1;

    last_member_size = array_size * sizeof(uint64_t);
    current_alignment += array_size * sizeof(uint64_t) +
      eprosima::fastcdr::Cdr::alignment(current_alignment, sizeof(uint64_t));
  }
  // member: traj_duration
  {
    size_t array_size = 1;

    last_member_size = array_size * sizeof(uint64_t);
    current_alignment += array_size * sizeof(uint64_t) +
      eprosima::fastcdr::Cdr::alignment(current_alignment, sizeof(uint64_t));
  }
  // member: max_velocity
  {
    size_t array_size = 1;

    last_member_size = array_size * sizeof(uint64_t);
    current_alignment += array_size * sizeof(uint64_t) +
      eprosima::fastcdr::Cdr::alignment(current_alignment, sizeof(uint64_t));
  }
  // member: avg_velocity
  {
    size_t array_size = 1;

    last_member_size = array_size * sizeof(uint64_t);
    current_alignment += array_size * sizeof(uint64_t) +
      eprosima::fastcdr::Cdr::alignment(current_alignment, sizeof(uint64_t));
  }
  // member: max_acceleration
  {
    size_t array_size = 1;

    last_member_size = array_size * sizeof(uint64_t);
    current_alignment += array_size * sizeof(uint64_t) +
      eprosima::fastcdr::Cdr::alignment(current_alignment, sizeof(uint64_t));
  }
  // member: avg_acceleration
  {
    size_t array_size = 1;

    last_member_size = array_size * sizeof(uint64_t);
    current_alignment += array_size * sizeof(uint64_t) +
      eprosima::fastcdr::Cdr::alignment(current_alignment, sizeof(uint64_t));
  }
  // member: num_points
  {
    size_t array_size = 1;

    last_member_size = array_size * sizeof(uint32_t);
    current_alignment += array_size * sizeof(uint32_t) +
      eprosima::fastcdr::Cdr::alignment(current_alignment, sizeof(uint32_t));
  }
  // member: planning_stage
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
  // member: segment_name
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
  // member: is_stored
  {
    size_t array_size = 1;

    last_member_size = array_size * sizeof(uint8_t);
    current_alignment += array_size * sizeof(uint8_t);
  }
  // member: traj_segment
  {
    size_t array_size = 1;


    last_member_size = 0;
    for (size_t index = 0; index < array_size; ++index) {
      bool inner_full_bounded;
      bool inner_is_plain;
      size_t inner_size;
      inner_size =
        max_serialized_size_g1_interfaces__msg__TrajSegment(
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
    using DataType = g1_interfaces__msg__TrajComp;
    is_plain =
      (
      offsetof(DataType, traj_segment) +
      last_member_size
      ) == ret_val;
  }

  return ret_val;
}

static size_t _TrajComp__max_serialized_size(char & bounds_info)
{
  bool full_bounded;
  bool is_plain;
  size_t ret_val;

  ret_val = max_serialized_size_g1_interfaces__msg__TrajComp(
    full_bounded, is_plain, 0);

  bounds_info =
    is_plain ? ROSIDL_TYPESUPPORT_FASTRTPS_PLAIN_TYPE :
    full_bounded ? ROSIDL_TYPESUPPORT_FASTRTPS_BOUNDED_TYPE : ROSIDL_TYPESUPPORT_FASTRTPS_UNBOUNDED_TYPE;
  return ret_val;
}


static message_type_support_callbacks_t __callbacks_TrajComp = {
  "g1_interfaces::msg",
  "TrajComp",
  _TrajComp__cdr_serialize,
  _TrajComp__cdr_deserialize,
  _TrajComp__get_serialized_size,
  _TrajComp__max_serialized_size
};

static rosidl_message_type_support_t _TrajComp__type_support = {
  rosidl_typesupport_fastrtps_c__identifier,
  &__callbacks_TrajComp,
  get_message_typesupport_handle_function,
};

const rosidl_message_type_support_t *
ROSIDL_TYPESUPPORT_INTERFACE__MESSAGE_SYMBOL_NAME(rosidl_typesupport_fastrtps_c, g1_interfaces, msg, TrajComp)() {
  return &_TrajComp__type_support;
}

#if defined(__cplusplus)
}
#endif
