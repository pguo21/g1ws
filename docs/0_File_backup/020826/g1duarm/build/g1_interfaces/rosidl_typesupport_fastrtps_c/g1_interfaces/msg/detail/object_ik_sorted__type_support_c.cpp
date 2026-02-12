// generated from rosidl_typesupport_fastrtps_c/resource/idl__type_support_c.cpp.em
// with input from g1_interfaces:msg/ObjectIKSorted.idl
// generated code does not contain a copyright notice
#include "g1_interfaces/msg/detail/object_ik_sorted__rosidl_typesupport_fastrtps_c.h"


#include <cassert>
#include <limits>
#include <string>
#include "rosidl_typesupport_fastrtps_c/identifier.h"
#include "rosidl_typesupport_fastrtps_c/wstring_conversion.hpp"
#include "rosidl_typesupport_fastrtps_cpp/message_type_support.h"
#include "g1_interfaces/msg/rosidl_typesupport_fastrtps_c__visibility_control.h"
#include "g1_interfaces/msg/detail/object_ik_sorted__struct.h"
#include "g1_interfaces/msg/detail/object_ik_sorted__functions.h"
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
#include "g1_interfaces/msg/detail/action_info__functions.h"  // action_info
#include "g1_interfaces/msg/detail/ik_joints_comp__functions.h"  // ik_grasp_offset_comp, ik_grasp_target_comp, ik_offset_comp, ik_place_offset_comp, ik_place_target_comp, ik_target_comp
#include "g1_interfaces/msg/detail/object_info__functions.h"  // object_info
#include "rosidl_runtime_c/primitives_sequence.h"  // q_grasp_offset, q_grasp_target, q_offset, q_place_offset, q_place_target, q_target
#include "rosidl_runtime_c/primitives_sequence_functions.h"  // q_grasp_offset, q_grasp_target, q_offset, q_place_offset, q_place_target, q_target
#include "rosidl_runtime_c/string.h"  // grasp_offset_variant, grasp_target_variant, place_offset_variant, place_target_variant
#include "rosidl_runtime_c/string_functions.h"  // grasp_offset_variant, grasp_target_variant, place_offset_variant, place_target_variant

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
size_t get_serialized_size_g1_interfaces__msg__ActionInfo(
  const void * untyped_ros_message,
  size_t current_alignment);

size_t max_serialized_size_g1_interfaces__msg__ActionInfo(
  bool & full_bounded,
  bool & is_plain,
  size_t current_alignment);

const rosidl_message_type_support_t *
  ROSIDL_TYPESUPPORT_INTERFACE__MESSAGE_SYMBOL_NAME(rosidl_typesupport_fastrtps_c, g1_interfaces, msg, ActionInfo)();
size_t get_serialized_size_g1_interfaces__msg__IKJointsComp(
  const void * untyped_ros_message,
  size_t current_alignment);

size_t max_serialized_size_g1_interfaces__msg__IKJointsComp(
  bool & full_bounded,
  bool & is_plain,
  size_t current_alignment);

const rosidl_message_type_support_t *
  ROSIDL_TYPESUPPORT_INTERFACE__MESSAGE_SYMBOL_NAME(rosidl_typesupport_fastrtps_c, g1_interfaces, msg, IKJointsComp)();
size_t get_serialized_size_g1_interfaces__msg__ObjectInfo(
  const void * untyped_ros_message,
  size_t current_alignment);

size_t max_serialized_size_g1_interfaces__msg__ObjectInfo(
  bool & full_bounded,
  bool & is_plain,
  size_t current_alignment);

const rosidl_message_type_support_t *
  ROSIDL_TYPESUPPORT_INTERFACE__MESSAGE_SYMBOL_NAME(rosidl_typesupport_fastrtps_c, g1_interfaces, msg, ObjectInfo)();


using _ObjectIKSorted__ros_msg_type = g1_interfaces__msg__ObjectIKSorted;

static bool _ObjectIKSorted__cdr_serialize(
  const void * untyped_ros_message,
  eprosima::fastcdr::Cdr & cdr)
{
  if (!untyped_ros_message) {
    fprintf(stderr, "ros message handle is null\n");
    return false;
  }
  const _ObjectIKSorted__ros_msg_type * ros_message = static_cast<const _ObjectIKSorted__ros_msg_type *>(untyped_ros_message);
  // Field name: ik_success
  {
    cdr << (ros_message->ik_success ? true : false);
  }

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

  // Field name: action_info
  {
    const message_type_support_callbacks_t * callbacks =
      static_cast<const message_type_support_callbacks_t *>(
      ROSIDL_TYPESUPPORT_INTERFACE__MESSAGE_SYMBOL_NAME(
        rosidl_typesupport_fastrtps_c, g1_interfaces, msg, ActionInfo
      )()->data);
    if (!callbacks->cdr_serialize(
        &ros_message->action_info, cdr))
    {
      return false;
    }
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

  // Field name: q_sol_id
  {
    cdr << ros_message->q_sol_id;
  }

  // Field name: grasp_target_variant
  {
    const rosidl_runtime_c__String * str = &ros_message->grasp_target_variant;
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

  // Field name: grasp_offset_variant
  {
    const rosidl_runtime_c__String * str = &ros_message->grasp_offset_variant;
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

  // Field name: q_grasp_target
  {
    size_t size = ros_message->q_grasp_target.size;
    auto array_ptr = ros_message->q_grasp_target.data;
    cdr << static_cast<uint32_t>(size);
    cdr.serializeArray(array_ptr, size);
  }

  // Field name: q_grasp_offset
  {
    size_t size = ros_message->q_grasp_offset.size;
    auto array_ptr = ros_message->q_grasp_offset.data;
    cdr << static_cast<uint32_t>(size);
    cdr.serializeArray(array_ptr, size);
  }

  // Field name: ik_grasp_target_comp
  {
    const message_type_support_callbacks_t * callbacks =
      static_cast<const message_type_support_callbacks_t *>(
      ROSIDL_TYPESUPPORT_INTERFACE__MESSAGE_SYMBOL_NAME(
        rosidl_typesupport_fastrtps_c, g1_interfaces, msg, IKJointsComp
      )()->data);
    if (!callbacks->cdr_serialize(
        &ros_message->ik_grasp_target_comp, cdr))
    {
      return false;
    }
  }

  // Field name: ik_grasp_offset_comp
  {
    const message_type_support_callbacks_t * callbacks =
      static_cast<const message_type_support_callbacks_t *>(
      ROSIDL_TYPESUPPORT_INTERFACE__MESSAGE_SYMBOL_NAME(
        rosidl_typesupport_fastrtps_c, g1_interfaces, msg, IKJointsComp
      )()->data);
    if (!callbacks->cdr_serialize(
        &ros_message->ik_grasp_offset_comp, cdr))
    {
      return false;
    }
  }

  // Field name: grasp_total_cost
  {
    cdr << ros_message->grasp_total_cost;
  }

  // Field name: place_target_variant
  {
    const rosidl_runtime_c__String * str = &ros_message->place_target_variant;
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

  // Field name: place_offset_variant
  {
    const rosidl_runtime_c__String * str = &ros_message->place_offset_variant;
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

  // Field name: q_place_target
  {
    size_t size = ros_message->q_place_target.size;
    auto array_ptr = ros_message->q_place_target.data;
    cdr << static_cast<uint32_t>(size);
    cdr.serializeArray(array_ptr, size);
  }

  // Field name: q_place_offset
  {
    size_t size = ros_message->q_place_offset.size;
    auto array_ptr = ros_message->q_place_offset.data;
    cdr << static_cast<uint32_t>(size);
    cdr.serializeArray(array_ptr, size);
  }

  // Field name: ik_place_target_comp
  {
    const message_type_support_callbacks_t * callbacks =
      static_cast<const message_type_support_callbacks_t *>(
      ROSIDL_TYPESUPPORT_INTERFACE__MESSAGE_SYMBOL_NAME(
        rosidl_typesupport_fastrtps_c, g1_interfaces, msg, IKJointsComp
      )()->data);
    if (!callbacks->cdr_serialize(
        &ros_message->ik_place_target_comp, cdr))
    {
      return false;
    }
  }

  // Field name: ik_place_offset_comp
  {
    const message_type_support_callbacks_t * callbacks =
      static_cast<const message_type_support_callbacks_t *>(
      ROSIDL_TYPESUPPORT_INTERFACE__MESSAGE_SYMBOL_NAME(
        rosidl_typesupport_fastrtps_c, g1_interfaces, msg, IKJointsComp
      )()->data);
    if (!callbacks->cdr_serialize(
        &ros_message->ik_place_offset_comp, cdr))
    {
      return false;
    }
  }

  // Field name: place_total_cost
  {
    cdr << ros_message->place_total_cost;
  }

  // Field name: q_offset
  {
    size_t size = ros_message->q_offset.size;
    auto array_ptr = ros_message->q_offset.data;
    cdr << static_cast<uint32_t>(size);
    cdr.serializeArray(array_ptr, size);
  }

  // Field name: q_target
  {
    size_t size = ros_message->q_target.size;
    auto array_ptr = ros_message->q_target.data;
    cdr << static_cast<uint32_t>(size);
    cdr.serializeArray(array_ptr, size);
  }

  // Field name: ik_offset_comp
  {
    const message_type_support_callbacks_t * callbacks =
      static_cast<const message_type_support_callbacks_t *>(
      ROSIDL_TYPESUPPORT_INTERFACE__MESSAGE_SYMBOL_NAME(
        rosidl_typesupport_fastrtps_c, g1_interfaces, msg, IKJointsComp
      )()->data);
    if (!callbacks->cdr_serialize(
        &ros_message->ik_offset_comp, cdr))
    {
      return false;
    }
  }

  // Field name: ik_target_comp
  {
    const message_type_support_callbacks_t * callbacks =
      static_cast<const message_type_support_callbacks_t *>(
      ROSIDL_TYPESUPPORT_INTERFACE__MESSAGE_SYMBOL_NAME(
        rosidl_typesupport_fastrtps_c, g1_interfaces, msg, IKJointsComp
      )()->data);
    if (!callbacks->cdr_serialize(
        &ros_message->ik_target_comp, cdr))
    {
      return false;
    }
  }

  // Field name: sort_cost
  {
    cdr << ros_message->sort_cost;
  }

  return true;
}

static bool _ObjectIKSorted__cdr_deserialize(
  eprosima::fastcdr::Cdr & cdr,
  void * untyped_ros_message)
{
  if (!untyped_ros_message) {
    fprintf(stderr, "ros message handle is null\n");
    return false;
  }
  _ObjectIKSorted__ros_msg_type * ros_message = static_cast<_ObjectIKSorted__ros_msg_type *>(untyped_ros_message);
  // Field name: ik_success
  {
    uint8_t tmp;
    cdr >> tmp;
    ros_message->ik_success = tmp ? true : false;
  }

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

  // Field name: action_info
  {
    const message_type_support_callbacks_t * callbacks =
      static_cast<const message_type_support_callbacks_t *>(
      ROSIDL_TYPESUPPORT_INTERFACE__MESSAGE_SYMBOL_NAME(
        rosidl_typesupport_fastrtps_c, g1_interfaces, msg, ActionInfo
      )()->data);
    if (!callbacks->cdr_deserialize(
        cdr, &ros_message->action_info))
    {
      return false;
    }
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

  // Field name: q_sol_id
  {
    cdr >> ros_message->q_sol_id;
  }

  // Field name: grasp_target_variant
  {
    std::string tmp;
    cdr >> tmp;
    if (!ros_message->grasp_target_variant.data) {
      rosidl_runtime_c__String__init(&ros_message->grasp_target_variant);
    }
    bool succeeded = rosidl_runtime_c__String__assign(
      &ros_message->grasp_target_variant,
      tmp.c_str());
    if (!succeeded) {
      fprintf(stderr, "failed to assign string into field 'grasp_target_variant'\n");
      return false;
    }
  }

  // Field name: grasp_offset_variant
  {
    std::string tmp;
    cdr >> tmp;
    if (!ros_message->grasp_offset_variant.data) {
      rosidl_runtime_c__String__init(&ros_message->grasp_offset_variant);
    }
    bool succeeded = rosidl_runtime_c__String__assign(
      &ros_message->grasp_offset_variant,
      tmp.c_str());
    if (!succeeded) {
      fprintf(stderr, "failed to assign string into field 'grasp_offset_variant'\n");
      return false;
    }
  }

  // Field name: q_grasp_target
  {
    uint32_t cdrSize;
    cdr >> cdrSize;
    size_t size = static_cast<size_t>(cdrSize);

    // Check there are at least 'size' remaining bytes in the CDR stream before resizing
    auto old_state = cdr.getState();
    bool correct_size = cdr.jump(size);
    cdr.setState(old_state);
    if (!correct_size) {
      fprintf(stderr, "sequence size exceeds remaining buffer\n");
      return false;
    }

    if (ros_message->q_grasp_target.data) {
      rosidl_runtime_c__double__Sequence__fini(&ros_message->q_grasp_target);
    }
    if (!rosidl_runtime_c__double__Sequence__init(&ros_message->q_grasp_target, size)) {
      fprintf(stderr, "failed to create array for field 'q_grasp_target'");
      return false;
    }
    auto array_ptr = ros_message->q_grasp_target.data;
    cdr.deserializeArray(array_ptr, size);
  }

  // Field name: q_grasp_offset
  {
    uint32_t cdrSize;
    cdr >> cdrSize;
    size_t size = static_cast<size_t>(cdrSize);

    // Check there are at least 'size' remaining bytes in the CDR stream before resizing
    auto old_state = cdr.getState();
    bool correct_size = cdr.jump(size);
    cdr.setState(old_state);
    if (!correct_size) {
      fprintf(stderr, "sequence size exceeds remaining buffer\n");
      return false;
    }

    if (ros_message->q_grasp_offset.data) {
      rosidl_runtime_c__double__Sequence__fini(&ros_message->q_grasp_offset);
    }
    if (!rosidl_runtime_c__double__Sequence__init(&ros_message->q_grasp_offset, size)) {
      fprintf(stderr, "failed to create array for field 'q_grasp_offset'");
      return false;
    }
    auto array_ptr = ros_message->q_grasp_offset.data;
    cdr.deserializeArray(array_ptr, size);
  }

  // Field name: ik_grasp_target_comp
  {
    const message_type_support_callbacks_t * callbacks =
      static_cast<const message_type_support_callbacks_t *>(
      ROSIDL_TYPESUPPORT_INTERFACE__MESSAGE_SYMBOL_NAME(
        rosidl_typesupport_fastrtps_c, g1_interfaces, msg, IKJointsComp
      )()->data);
    if (!callbacks->cdr_deserialize(
        cdr, &ros_message->ik_grasp_target_comp))
    {
      return false;
    }
  }

  // Field name: ik_grasp_offset_comp
  {
    const message_type_support_callbacks_t * callbacks =
      static_cast<const message_type_support_callbacks_t *>(
      ROSIDL_TYPESUPPORT_INTERFACE__MESSAGE_SYMBOL_NAME(
        rosidl_typesupport_fastrtps_c, g1_interfaces, msg, IKJointsComp
      )()->data);
    if (!callbacks->cdr_deserialize(
        cdr, &ros_message->ik_grasp_offset_comp))
    {
      return false;
    }
  }

  // Field name: grasp_total_cost
  {
    cdr >> ros_message->grasp_total_cost;
  }

  // Field name: place_target_variant
  {
    std::string tmp;
    cdr >> tmp;
    if (!ros_message->place_target_variant.data) {
      rosidl_runtime_c__String__init(&ros_message->place_target_variant);
    }
    bool succeeded = rosidl_runtime_c__String__assign(
      &ros_message->place_target_variant,
      tmp.c_str());
    if (!succeeded) {
      fprintf(stderr, "failed to assign string into field 'place_target_variant'\n");
      return false;
    }
  }

  // Field name: place_offset_variant
  {
    std::string tmp;
    cdr >> tmp;
    if (!ros_message->place_offset_variant.data) {
      rosidl_runtime_c__String__init(&ros_message->place_offset_variant);
    }
    bool succeeded = rosidl_runtime_c__String__assign(
      &ros_message->place_offset_variant,
      tmp.c_str());
    if (!succeeded) {
      fprintf(stderr, "failed to assign string into field 'place_offset_variant'\n");
      return false;
    }
  }

  // Field name: q_place_target
  {
    uint32_t cdrSize;
    cdr >> cdrSize;
    size_t size = static_cast<size_t>(cdrSize);

    // Check there are at least 'size' remaining bytes in the CDR stream before resizing
    auto old_state = cdr.getState();
    bool correct_size = cdr.jump(size);
    cdr.setState(old_state);
    if (!correct_size) {
      fprintf(stderr, "sequence size exceeds remaining buffer\n");
      return false;
    }

    if (ros_message->q_place_target.data) {
      rosidl_runtime_c__double__Sequence__fini(&ros_message->q_place_target);
    }
    if (!rosidl_runtime_c__double__Sequence__init(&ros_message->q_place_target, size)) {
      fprintf(stderr, "failed to create array for field 'q_place_target'");
      return false;
    }
    auto array_ptr = ros_message->q_place_target.data;
    cdr.deserializeArray(array_ptr, size);
  }

  // Field name: q_place_offset
  {
    uint32_t cdrSize;
    cdr >> cdrSize;
    size_t size = static_cast<size_t>(cdrSize);

    // Check there are at least 'size' remaining bytes in the CDR stream before resizing
    auto old_state = cdr.getState();
    bool correct_size = cdr.jump(size);
    cdr.setState(old_state);
    if (!correct_size) {
      fprintf(stderr, "sequence size exceeds remaining buffer\n");
      return false;
    }

    if (ros_message->q_place_offset.data) {
      rosidl_runtime_c__double__Sequence__fini(&ros_message->q_place_offset);
    }
    if (!rosidl_runtime_c__double__Sequence__init(&ros_message->q_place_offset, size)) {
      fprintf(stderr, "failed to create array for field 'q_place_offset'");
      return false;
    }
    auto array_ptr = ros_message->q_place_offset.data;
    cdr.deserializeArray(array_ptr, size);
  }

  // Field name: ik_place_target_comp
  {
    const message_type_support_callbacks_t * callbacks =
      static_cast<const message_type_support_callbacks_t *>(
      ROSIDL_TYPESUPPORT_INTERFACE__MESSAGE_SYMBOL_NAME(
        rosidl_typesupport_fastrtps_c, g1_interfaces, msg, IKJointsComp
      )()->data);
    if (!callbacks->cdr_deserialize(
        cdr, &ros_message->ik_place_target_comp))
    {
      return false;
    }
  }

  // Field name: ik_place_offset_comp
  {
    const message_type_support_callbacks_t * callbacks =
      static_cast<const message_type_support_callbacks_t *>(
      ROSIDL_TYPESUPPORT_INTERFACE__MESSAGE_SYMBOL_NAME(
        rosidl_typesupport_fastrtps_c, g1_interfaces, msg, IKJointsComp
      )()->data);
    if (!callbacks->cdr_deserialize(
        cdr, &ros_message->ik_place_offset_comp))
    {
      return false;
    }
  }

  // Field name: place_total_cost
  {
    cdr >> ros_message->place_total_cost;
  }

  // Field name: q_offset
  {
    uint32_t cdrSize;
    cdr >> cdrSize;
    size_t size = static_cast<size_t>(cdrSize);

    // Check there are at least 'size' remaining bytes in the CDR stream before resizing
    auto old_state = cdr.getState();
    bool correct_size = cdr.jump(size);
    cdr.setState(old_state);
    if (!correct_size) {
      fprintf(stderr, "sequence size exceeds remaining buffer\n");
      return false;
    }

    if (ros_message->q_offset.data) {
      rosidl_runtime_c__double__Sequence__fini(&ros_message->q_offset);
    }
    if (!rosidl_runtime_c__double__Sequence__init(&ros_message->q_offset, size)) {
      fprintf(stderr, "failed to create array for field 'q_offset'");
      return false;
    }
    auto array_ptr = ros_message->q_offset.data;
    cdr.deserializeArray(array_ptr, size);
  }

  // Field name: q_target
  {
    uint32_t cdrSize;
    cdr >> cdrSize;
    size_t size = static_cast<size_t>(cdrSize);

    // Check there are at least 'size' remaining bytes in the CDR stream before resizing
    auto old_state = cdr.getState();
    bool correct_size = cdr.jump(size);
    cdr.setState(old_state);
    if (!correct_size) {
      fprintf(stderr, "sequence size exceeds remaining buffer\n");
      return false;
    }

    if (ros_message->q_target.data) {
      rosidl_runtime_c__double__Sequence__fini(&ros_message->q_target);
    }
    if (!rosidl_runtime_c__double__Sequence__init(&ros_message->q_target, size)) {
      fprintf(stderr, "failed to create array for field 'q_target'");
      return false;
    }
    auto array_ptr = ros_message->q_target.data;
    cdr.deserializeArray(array_ptr, size);
  }

  // Field name: ik_offset_comp
  {
    const message_type_support_callbacks_t * callbacks =
      static_cast<const message_type_support_callbacks_t *>(
      ROSIDL_TYPESUPPORT_INTERFACE__MESSAGE_SYMBOL_NAME(
        rosidl_typesupport_fastrtps_c, g1_interfaces, msg, IKJointsComp
      )()->data);
    if (!callbacks->cdr_deserialize(
        cdr, &ros_message->ik_offset_comp))
    {
      return false;
    }
  }

  // Field name: ik_target_comp
  {
    const message_type_support_callbacks_t * callbacks =
      static_cast<const message_type_support_callbacks_t *>(
      ROSIDL_TYPESUPPORT_INTERFACE__MESSAGE_SYMBOL_NAME(
        rosidl_typesupport_fastrtps_c, g1_interfaces, msg, IKJointsComp
      )()->data);
    if (!callbacks->cdr_deserialize(
        cdr, &ros_message->ik_target_comp))
    {
      return false;
    }
  }

  // Field name: sort_cost
  {
    cdr >> ros_message->sort_cost;
  }

  return true;
}  // NOLINT(readability/fn_size)

ROSIDL_TYPESUPPORT_FASTRTPS_C_PUBLIC_g1_interfaces
size_t get_serialized_size_g1_interfaces__msg__ObjectIKSorted(
  const void * untyped_ros_message,
  size_t current_alignment)
{
  const _ObjectIKSorted__ros_msg_type * ros_message = static_cast<const _ObjectIKSorted__ros_msg_type *>(untyped_ros_message);
  (void)ros_message;
  size_t initial_alignment = current_alignment;

  const size_t padding = 4;
  const size_t wchar_size = 4;
  (void)padding;
  (void)wchar_size;

  // field.name ik_success
  {
    size_t item_size = sizeof(ros_message->ik_success);
    current_alignment += item_size +
      eprosima::fastcdr::Cdr::alignment(current_alignment, item_size);
  }
  // field.name object_info

  current_alignment += get_serialized_size_g1_interfaces__msg__ObjectInfo(
    &(ros_message->object_info), current_alignment);
  // field.name action_info

  current_alignment += get_serialized_size_g1_interfaces__msg__ActionInfo(
    &(ros_message->action_info), current_alignment);
  // field.name action_comp

  current_alignment += get_serialized_size_g1_interfaces__msg__ActionComp(
    &(ros_message->action_comp), current_alignment);
  // field.name q_sol_id
  {
    size_t item_size = sizeof(ros_message->q_sol_id);
    current_alignment += item_size +
      eprosima::fastcdr::Cdr::alignment(current_alignment, item_size);
  }
  // field.name grasp_target_variant
  current_alignment += padding +
    eprosima::fastcdr::Cdr::alignment(current_alignment, padding) +
    (ros_message->grasp_target_variant.size + 1);
  // field.name grasp_offset_variant
  current_alignment += padding +
    eprosima::fastcdr::Cdr::alignment(current_alignment, padding) +
    (ros_message->grasp_offset_variant.size + 1);
  // field.name q_grasp_target
  {
    size_t array_size = ros_message->q_grasp_target.size;
    auto array_ptr = ros_message->q_grasp_target.data;
    current_alignment += padding +
      eprosima::fastcdr::Cdr::alignment(current_alignment, padding);
    (void)array_ptr;
    size_t item_size = sizeof(array_ptr[0]);
    current_alignment += array_size * item_size +
      eprosima::fastcdr::Cdr::alignment(current_alignment, item_size);
  }
  // field.name q_grasp_offset
  {
    size_t array_size = ros_message->q_grasp_offset.size;
    auto array_ptr = ros_message->q_grasp_offset.data;
    current_alignment += padding +
      eprosima::fastcdr::Cdr::alignment(current_alignment, padding);
    (void)array_ptr;
    size_t item_size = sizeof(array_ptr[0]);
    current_alignment += array_size * item_size +
      eprosima::fastcdr::Cdr::alignment(current_alignment, item_size);
  }
  // field.name ik_grasp_target_comp

  current_alignment += get_serialized_size_g1_interfaces__msg__IKJointsComp(
    &(ros_message->ik_grasp_target_comp), current_alignment);
  // field.name ik_grasp_offset_comp

  current_alignment += get_serialized_size_g1_interfaces__msg__IKJointsComp(
    &(ros_message->ik_grasp_offset_comp), current_alignment);
  // field.name grasp_total_cost
  {
    size_t item_size = sizeof(ros_message->grasp_total_cost);
    current_alignment += item_size +
      eprosima::fastcdr::Cdr::alignment(current_alignment, item_size);
  }
  // field.name place_target_variant
  current_alignment += padding +
    eprosima::fastcdr::Cdr::alignment(current_alignment, padding) +
    (ros_message->place_target_variant.size + 1);
  // field.name place_offset_variant
  current_alignment += padding +
    eprosima::fastcdr::Cdr::alignment(current_alignment, padding) +
    (ros_message->place_offset_variant.size + 1);
  // field.name q_place_target
  {
    size_t array_size = ros_message->q_place_target.size;
    auto array_ptr = ros_message->q_place_target.data;
    current_alignment += padding +
      eprosima::fastcdr::Cdr::alignment(current_alignment, padding);
    (void)array_ptr;
    size_t item_size = sizeof(array_ptr[0]);
    current_alignment += array_size * item_size +
      eprosima::fastcdr::Cdr::alignment(current_alignment, item_size);
  }
  // field.name q_place_offset
  {
    size_t array_size = ros_message->q_place_offset.size;
    auto array_ptr = ros_message->q_place_offset.data;
    current_alignment += padding +
      eprosima::fastcdr::Cdr::alignment(current_alignment, padding);
    (void)array_ptr;
    size_t item_size = sizeof(array_ptr[0]);
    current_alignment += array_size * item_size +
      eprosima::fastcdr::Cdr::alignment(current_alignment, item_size);
  }
  // field.name ik_place_target_comp

  current_alignment += get_serialized_size_g1_interfaces__msg__IKJointsComp(
    &(ros_message->ik_place_target_comp), current_alignment);
  // field.name ik_place_offset_comp

  current_alignment += get_serialized_size_g1_interfaces__msg__IKJointsComp(
    &(ros_message->ik_place_offset_comp), current_alignment);
  // field.name place_total_cost
  {
    size_t item_size = sizeof(ros_message->place_total_cost);
    current_alignment += item_size +
      eprosima::fastcdr::Cdr::alignment(current_alignment, item_size);
  }
  // field.name q_offset
  {
    size_t array_size = ros_message->q_offset.size;
    auto array_ptr = ros_message->q_offset.data;
    current_alignment += padding +
      eprosima::fastcdr::Cdr::alignment(current_alignment, padding);
    (void)array_ptr;
    size_t item_size = sizeof(array_ptr[0]);
    current_alignment += array_size * item_size +
      eprosima::fastcdr::Cdr::alignment(current_alignment, item_size);
  }
  // field.name q_target
  {
    size_t array_size = ros_message->q_target.size;
    auto array_ptr = ros_message->q_target.data;
    current_alignment += padding +
      eprosima::fastcdr::Cdr::alignment(current_alignment, padding);
    (void)array_ptr;
    size_t item_size = sizeof(array_ptr[0]);
    current_alignment += array_size * item_size +
      eprosima::fastcdr::Cdr::alignment(current_alignment, item_size);
  }
  // field.name ik_offset_comp

  current_alignment += get_serialized_size_g1_interfaces__msg__IKJointsComp(
    &(ros_message->ik_offset_comp), current_alignment);
  // field.name ik_target_comp

  current_alignment += get_serialized_size_g1_interfaces__msg__IKJointsComp(
    &(ros_message->ik_target_comp), current_alignment);
  // field.name sort_cost
  {
    size_t item_size = sizeof(ros_message->sort_cost);
    current_alignment += item_size +
      eprosima::fastcdr::Cdr::alignment(current_alignment, item_size);
  }

  return current_alignment - initial_alignment;
}

static uint32_t _ObjectIKSorted__get_serialized_size(const void * untyped_ros_message)
{
  return static_cast<uint32_t>(
    get_serialized_size_g1_interfaces__msg__ObjectIKSorted(
      untyped_ros_message, 0));
}

ROSIDL_TYPESUPPORT_FASTRTPS_C_PUBLIC_g1_interfaces
size_t max_serialized_size_g1_interfaces__msg__ObjectIKSorted(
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

  // member: ik_success
  {
    size_t array_size = 1;

    last_member_size = array_size * sizeof(uint8_t);
    current_alignment += array_size * sizeof(uint8_t);
  }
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
  // member: action_info
  {
    size_t array_size = 1;


    last_member_size = 0;
    for (size_t index = 0; index < array_size; ++index) {
      bool inner_full_bounded;
      bool inner_is_plain;
      size_t inner_size;
      inner_size =
        max_serialized_size_g1_interfaces__msg__ActionInfo(
        inner_full_bounded, inner_is_plain, current_alignment);
      last_member_size += inner_size;
      current_alignment += inner_size;
      full_bounded &= inner_full_bounded;
      is_plain &= inner_is_plain;
    }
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
  // member: q_sol_id
  {
    size_t array_size = 1;

    last_member_size = array_size * sizeof(uint32_t);
    current_alignment += array_size * sizeof(uint32_t) +
      eprosima::fastcdr::Cdr::alignment(current_alignment, sizeof(uint32_t));
  }
  // member: grasp_target_variant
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
  // member: grasp_offset_variant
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
  // member: q_grasp_target
  {
    size_t array_size = 0;
    full_bounded = false;
    is_plain = false;
    current_alignment += padding +
      eprosima::fastcdr::Cdr::alignment(current_alignment, padding);

    last_member_size = array_size * sizeof(uint64_t);
    current_alignment += array_size * sizeof(uint64_t) +
      eprosima::fastcdr::Cdr::alignment(current_alignment, sizeof(uint64_t));
  }
  // member: q_grasp_offset
  {
    size_t array_size = 0;
    full_bounded = false;
    is_plain = false;
    current_alignment += padding +
      eprosima::fastcdr::Cdr::alignment(current_alignment, padding);

    last_member_size = array_size * sizeof(uint64_t);
    current_alignment += array_size * sizeof(uint64_t) +
      eprosima::fastcdr::Cdr::alignment(current_alignment, sizeof(uint64_t));
  }
  // member: ik_grasp_target_comp
  {
    size_t array_size = 1;


    last_member_size = 0;
    for (size_t index = 0; index < array_size; ++index) {
      bool inner_full_bounded;
      bool inner_is_plain;
      size_t inner_size;
      inner_size =
        max_serialized_size_g1_interfaces__msg__IKJointsComp(
        inner_full_bounded, inner_is_plain, current_alignment);
      last_member_size += inner_size;
      current_alignment += inner_size;
      full_bounded &= inner_full_bounded;
      is_plain &= inner_is_plain;
    }
  }
  // member: ik_grasp_offset_comp
  {
    size_t array_size = 1;


    last_member_size = 0;
    for (size_t index = 0; index < array_size; ++index) {
      bool inner_full_bounded;
      bool inner_is_plain;
      size_t inner_size;
      inner_size =
        max_serialized_size_g1_interfaces__msg__IKJointsComp(
        inner_full_bounded, inner_is_plain, current_alignment);
      last_member_size += inner_size;
      current_alignment += inner_size;
      full_bounded &= inner_full_bounded;
      is_plain &= inner_is_plain;
    }
  }
  // member: grasp_total_cost
  {
    size_t array_size = 1;

    last_member_size = array_size * sizeof(uint64_t);
    current_alignment += array_size * sizeof(uint64_t) +
      eprosima::fastcdr::Cdr::alignment(current_alignment, sizeof(uint64_t));
  }
  // member: place_target_variant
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
  // member: place_offset_variant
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
  // member: q_place_target
  {
    size_t array_size = 0;
    full_bounded = false;
    is_plain = false;
    current_alignment += padding +
      eprosima::fastcdr::Cdr::alignment(current_alignment, padding);

    last_member_size = array_size * sizeof(uint64_t);
    current_alignment += array_size * sizeof(uint64_t) +
      eprosima::fastcdr::Cdr::alignment(current_alignment, sizeof(uint64_t));
  }
  // member: q_place_offset
  {
    size_t array_size = 0;
    full_bounded = false;
    is_plain = false;
    current_alignment += padding +
      eprosima::fastcdr::Cdr::alignment(current_alignment, padding);

    last_member_size = array_size * sizeof(uint64_t);
    current_alignment += array_size * sizeof(uint64_t) +
      eprosima::fastcdr::Cdr::alignment(current_alignment, sizeof(uint64_t));
  }
  // member: ik_place_target_comp
  {
    size_t array_size = 1;


    last_member_size = 0;
    for (size_t index = 0; index < array_size; ++index) {
      bool inner_full_bounded;
      bool inner_is_plain;
      size_t inner_size;
      inner_size =
        max_serialized_size_g1_interfaces__msg__IKJointsComp(
        inner_full_bounded, inner_is_plain, current_alignment);
      last_member_size += inner_size;
      current_alignment += inner_size;
      full_bounded &= inner_full_bounded;
      is_plain &= inner_is_plain;
    }
  }
  // member: ik_place_offset_comp
  {
    size_t array_size = 1;


    last_member_size = 0;
    for (size_t index = 0; index < array_size; ++index) {
      bool inner_full_bounded;
      bool inner_is_plain;
      size_t inner_size;
      inner_size =
        max_serialized_size_g1_interfaces__msg__IKJointsComp(
        inner_full_bounded, inner_is_plain, current_alignment);
      last_member_size += inner_size;
      current_alignment += inner_size;
      full_bounded &= inner_full_bounded;
      is_plain &= inner_is_plain;
    }
  }
  // member: place_total_cost
  {
    size_t array_size = 1;

    last_member_size = array_size * sizeof(uint64_t);
    current_alignment += array_size * sizeof(uint64_t) +
      eprosima::fastcdr::Cdr::alignment(current_alignment, sizeof(uint64_t));
  }
  // member: q_offset
  {
    size_t array_size = 0;
    full_bounded = false;
    is_plain = false;
    current_alignment += padding +
      eprosima::fastcdr::Cdr::alignment(current_alignment, padding);

    last_member_size = array_size * sizeof(uint64_t);
    current_alignment += array_size * sizeof(uint64_t) +
      eprosima::fastcdr::Cdr::alignment(current_alignment, sizeof(uint64_t));
  }
  // member: q_target
  {
    size_t array_size = 0;
    full_bounded = false;
    is_plain = false;
    current_alignment += padding +
      eprosima::fastcdr::Cdr::alignment(current_alignment, padding);

    last_member_size = array_size * sizeof(uint64_t);
    current_alignment += array_size * sizeof(uint64_t) +
      eprosima::fastcdr::Cdr::alignment(current_alignment, sizeof(uint64_t));
  }
  // member: ik_offset_comp
  {
    size_t array_size = 1;


    last_member_size = 0;
    for (size_t index = 0; index < array_size; ++index) {
      bool inner_full_bounded;
      bool inner_is_plain;
      size_t inner_size;
      inner_size =
        max_serialized_size_g1_interfaces__msg__IKJointsComp(
        inner_full_bounded, inner_is_plain, current_alignment);
      last_member_size += inner_size;
      current_alignment += inner_size;
      full_bounded &= inner_full_bounded;
      is_plain &= inner_is_plain;
    }
  }
  // member: ik_target_comp
  {
    size_t array_size = 1;


    last_member_size = 0;
    for (size_t index = 0; index < array_size; ++index) {
      bool inner_full_bounded;
      bool inner_is_plain;
      size_t inner_size;
      inner_size =
        max_serialized_size_g1_interfaces__msg__IKJointsComp(
        inner_full_bounded, inner_is_plain, current_alignment);
      last_member_size += inner_size;
      current_alignment += inner_size;
      full_bounded &= inner_full_bounded;
      is_plain &= inner_is_plain;
    }
  }
  // member: sort_cost
  {
    size_t array_size = 1;

    last_member_size = array_size * sizeof(uint64_t);
    current_alignment += array_size * sizeof(uint64_t) +
      eprosima::fastcdr::Cdr::alignment(current_alignment, sizeof(uint64_t));
  }

  size_t ret_val = current_alignment - initial_alignment;
  if (is_plain) {
    // All members are plain, and type is not empty.
    // We still need to check that the in-memory alignment
    // is the same as the CDR mandated alignment.
    using DataType = g1_interfaces__msg__ObjectIKSorted;
    is_plain =
      (
      offsetof(DataType, sort_cost) +
      last_member_size
      ) == ret_val;
  }

  return ret_val;
}

static size_t _ObjectIKSorted__max_serialized_size(char & bounds_info)
{
  bool full_bounded;
  bool is_plain;
  size_t ret_val;

  ret_val = max_serialized_size_g1_interfaces__msg__ObjectIKSorted(
    full_bounded, is_plain, 0);

  bounds_info =
    is_plain ? ROSIDL_TYPESUPPORT_FASTRTPS_PLAIN_TYPE :
    full_bounded ? ROSIDL_TYPESUPPORT_FASTRTPS_BOUNDED_TYPE : ROSIDL_TYPESUPPORT_FASTRTPS_UNBOUNDED_TYPE;
  return ret_val;
}


static message_type_support_callbacks_t __callbacks_ObjectIKSorted = {
  "g1_interfaces::msg",
  "ObjectIKSorted",
  _ObjectIKSorted__cdr_serialize,
  _ObjectIKSorted__cdr_deserialize,
  _ObjectIKSorted__get_serialized_size,
  _ObjectIKSorted__max_serialized_size
};

static rosidl_message_type_support_t _ObjectIKSorted__type_support = {
  rosidl_typesupport_fastrtps_c__identifier,
  &__callbacks_ObjectIKSorted,
  get_message_typesupport_handle_function,
};

const rosidl_message_type_support_t *
ROSIDL_TYPESUPPORT_INTERFACE__MESSAGE_SYMBOL_NAME(rosidl_typesupport_fastrtps_c, g1_interfaces, msg, ObjectIKSorted)() {
  return &_ObjectIKSorted__type_support;
}

#if defined(__cplusplus)
}
#endif
