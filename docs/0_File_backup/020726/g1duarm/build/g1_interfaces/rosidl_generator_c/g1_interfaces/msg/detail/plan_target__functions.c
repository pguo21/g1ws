// generated from rosidl_generator_c/resource/idl__functions.c.em
// with input from g1_interfaces:msg/PlanTarget.idl
// generated code does not contain a copyright notice
#include "g1_interfaces/msg/detail/plan_target__functions.h"

#include <assert.h>
#include <stdbool.h>
#include <stdlib.h>
#include <string.h>

#include "rcutils/allocator.h"


// Include directives for member types
// Member `object_info`
#include "g1_interfaces/msg/detail/object_info__functions.h"
// Member `object_pose`
#include "geometry_msgs/msg/detail/pose_stamped__functions.h"
// Member `pose_type`
// Member `action_type`
// Member `pose_variant`
// Member `arm`
#include "rosidl_runtime_c/string_functions.h"

bool
g1_interfaces__msg__PlanTarget__init(g1_interfaces__msg__PlanTarget * msg)
{
  if (!msg) {
    return false;
  }
  // object_info
  if (!g1_interfaces__msg__ObjectInfo__init(&msg->object_info)) {
    g1_interfaces__msg__PlanTarget__fini(msg);
    return false;
  }
  // object_pose
  if (!geometry_msgs__msg__PoseStamped__init(&msg->object_pose)) {
    g1_interfaces__msg__PlanTarget__fini(msg);
    return false;
  }
  // pose_type
  if (!rosidl_runtime_c__String__init(&msg->pose_type)) {
    g1_interfaces__msg__PlanTarget__fini(msg);
    return false;
  }
  // action_type
  if (!rosidl_runtime_c__String__init(&msg->action_type)) {
    g1_interfaces__msg__PlanTarget__fini(msg);
    return false;
  }
  // pose_variant
  if (!rosidl_runtime_c__String__init(&msg->pose_variant)) {
    g1_interfaces__msg__PlanTarget__fini(msg);
    return false;
  }
  // arm
  if (!rosidl_runtime_c__String__init(&msg->arm)) {
    g1_interfaces__msg__PlanTarget__fini(msg);
    return false;
  }
  // h_offset_enable
  // h_offset_distance
  return true;
}

void
g1_interfaces__msg__PlanTarget__fini(g1_interfaces__msg__PlanTarget * msg)
{
  if (!msg) {
    return;
  }
  // object_info
  g1_interfaces__msg__ObjectInfo__fini(&msg->object_info);
  // object_pose
  geometry_msgs__msg__PoseStamped__fini(&msg->object_pose);
  // pose_type
  rosidl_runtime_c__String__fini(&msg->pose_type);
  // action_type
  rosidl_runtime_c__String__fini(&msg->action_type);
  // pose_variant
  rosidl_runtime_c__String__fini(&msg->pose_variant);
  // arm
  rosidl_runtime_c__String__fini(&msg->arm);
  // h_offset_enable
  // h_offset_distance
}

bool
g1_interfaces__msg__PlanTarget__are_equal(const g1_interfaces__msg__PlanTarget * lhs, const g1_interfaces__msg__PlanTarget * rhs)
{
  if (!lhs || !rhs) {
    return false;
  }
  // object_info
  if (!g1_interfaces__msg__ObjectInfo__are_equal(
      &(lhs->object_info), &(rhs->object_info)))
  {
    return false;
  }
  // object_pose
  if (!geometry_msgs__msg__PoseStamped__are_equal(
      &(lhs->object_pose), &(rhs->object_pose)))
  {
    return false;
  }
  // pose_type
  if (!rosidl_runtime_c__String__are_equal(
      &(lhs->pose_type), &(rhs->pose_type)))
  {
    return false;
  }
  // action_type
  if (!rosidl_runtime_c__String__are_equal(
      &(lhs->action_type), &(rhs->action_type)))
  {
    return false;
  }
  // pose_variant
  if (!rosidl_runtime_c__String__are_equal(
      &(lhs->pose_variant), &(rhs->pose_variant)))
  {
    return false;
  }
  // arm
  if (!rosidl_runtime_c__String__are_equal(
      &(lhs->arm), &(rhs->arm)))
  {
    return false;
  }
  // h_offset_enable
  if (lhs->h_offset_enable != rhs->h_offset_enable) {
    return false;
  }
  // h_offset_distance
  if (lhs->h_offset_distance != rhs->h_offset_distance) {
    return false;
  }
  return true;
}

bool
g1_interfaces__msg__PlanTarget__copy(
  const g1_interfaces__msg__PlanTarget * input,
  g1_interfaces__msg__PlanTarget * output)
{
  if (!input || !output) {
    return false;
  }
  // object_info
  if (!g1_interfaces__msg__ObjectInfo__copy(
      &(input->object_info), &(output->object_info)))
  {
    return false;
  }
  // object_pose
  if (!geometry_msgs__msg__PoseStamped__copy(
      &(input->object_pose), &(output->object_pose)))
  {
    return false;
  }
  // pose_type
  if (!rosidl_runtime_c__String__copy(
      &(input->pose_type), &(output->pose_type)))
  {
    return false;
  }
  // action_type
  if (!rosidl_runtime_c__String__copy(
      &(input->action_type), &(output->action_type)))
  {
    return false;
  }
  // pose_variant
  if (!rosidl_runtime_c__String__copy(
      &(input->pose_variant), &(output->pose_variant)))
  {
    return false;
  }
  // arm
  if (!rosidl_runtime_c__String__copy(
      &(input->arm), &(output->arm)))
  {
    return false;
  }
  // h_offset_enable
  output->h_offset_enable = input->h_offset_enable;
  // h_offset_distance
  output->h_offset_distance = input->h_offset_distance;
  return true;
}

g1_interfaces__msg__PlanTarget *
g1_interfaces__msg__PlanTarget__create()
{
  rcutils_allocator_t allocator = rcutils_get_default_allocator();
  g1_interfaces__msg__PlanTarget * msg = (g1_interfaces__msg__PlanTarget *)allocator.allocate(sizeof(g1_interfaces__msg__PlanTarget), allocator.state);
  if (!msg) {
    return NULL;
  }
  memset(msg, 0, sizeof(g1_interfaces__msg__PlanTarget));
  bool success = g1_interfaces__msg__PlanTarget__init(msg);
  if (!success) {
    allocator.deallocate(msg, allocator.state);
    return NULL;
  }
  return msg;
}

void
g1_interfaces__msg__PlanTarget__destroy(g1_interfaces__msg__PlanTarget * msg)
{
  rcutils_allocator_t allocator = rcutils_get_default_allocator();
  if (msg) {
    g1_interfaces__msg__PlanTarget__fini(msg);
  }
  allocator.deallocate(msg, allocator.state);
}


bool
g1_interfaces__msg__PlanTarget__Sequence__init(g1_interfaces__msg__PlanTarget__Sequence * array, size_t size)
{
  if (!array) {
    return false;
  }
  rcutils_allocator_t allocator = rcutils_get_default_allocator();
  g1_interfaces__msg__PlanTarget * data = NULL;

  if (size) {
    data = (g1_interfaces__msg__PlanTarget *)allocator.zero_allocate(size, sizeof(g1_interfaces__msg__PlanTarget), allocator.state);
    if (!data) {
      return false;
    }
    // initialize all array elements
    size_t i;
    for (i = 0; i < size; ++i) {
      bool success = g1_interfaces__msg__PlanTarget__init(&data[i]);
      if (!success) {
        break;
      }
    }
    if (i < size) {
      // if initialization failed finalize the already initialized array elements
      for (; i > 0; --i) {
        g1_interfaces__msg__PlanTarget__fini(&data[i - 1]);
      }
      allocator.deallocate(data, allocator.state);
      return false;
    }
  }
  array->data = data;
  array->size = size;
  array->capacity = size;
  return true;
}

void
g1_interfaces__msg__PlanTarget__Sequence__fini(g1_interfaces__msg__PlanTarget__Sequence * array)
{
  if (!array) {
    return;
  }
  rcutils_allocator_t allocator = rcutils_get_default_allocator();

  if (array->data) {
    // ensure that data and capacity values are consistent
    assert(array->capacity > 0);
    // finalize all array elements
    for (size_t i = 0; i < array->capacity; ++i) {
      g1_interfaces__msg__PlanTarget__fini(&array->data[i]);
    }
    allocator.deallocate(array->data, allocator.state);
    array->data = NULL;
    array->size = 0;
    array->capacity = 0;
  } else {
    // ensure that data, size, and capacity values are consistent
    assert(0 == array->size);
    assert(0 == array->capacity);
  }
}

g1_interfaces__msg__PlanTarget__Sequence *
g1_interfaces__msg__PlanTarget__Sequence__create(size_t size)
{
  rcutils_allocator_t allocator = rcutils_get_default_allocator();
  g1_interfaces__msg__PlanTarget__Sequence * array = (g1_interfaces__msg__PlanTarget__Sequence *)allocator.allocate(sizeof(g1_interfaces__msg__PlanTarget__Sequence), allocator.state);
  if (!array) {
    return NULL;
  }
  bool success = g1_interfaces__msg__PlanTarget__Sequence__init(array, size);
  if (!success) {
    allocator.deallocate(array, allocator.state);
    return NULL;
  }
  return array;
}

void
g1_interfaces__msg__PlanTarget__Sequence__destroy(g1_interfaces__msg__PlanTarget__Sequence * array)
{
  rcutils_allocator_t allocator = rcutils_get_default_allocator();
  if (array) {
    g1_interfaces__msg__PlanTarget__Sequence__fini(array);
  }
  allocator.deallocate(array, allocator.state);
}

bool
g1_interfaces__msg__PlanTarget__Sequence__are_equal(const g1_interfaces__msg__PlanTarget__Sequence * lhs, const g1_interfaces__msg__PlanTarget__Sequence * rhs)
{
  if (!lhs || !rhs) {
    return false;
  }
  if (lhs->size != rhs->size) {
    return false;
  }
  for (size_t i = 0; i < lhs->size; ++i) {
    if (!g1_interfaces__msg__PlanTarget__are_equal(&(lhs->data[i]), &(rhs->data[i]))) {
      return false;
    }
  }
  return true;
}

bool
g1_interfaces__msg__PlanTarget__Sequence__copy(
  const g1_interfaces__msg__PlanTarget__Sequence * input,
  g1_interfaces__msg__PlanTarget__Sequence * output)
{
  if (!input || !output) {
    return false;
  }
  if (output->capacity < input->size) {
    const size_t allocation_size =
      input->size * sizeof(g1_interfaces__msg__PlanTarget);
    rcutils_allocator_t allocator = rcutils_get_default_allocator();
    g1_interfaces__msg__PlanTarget * data =
      (g1_interfaces__msg__PlanTarget *)allocator.reallocate(
      output->data, allocation_size, allocator.state);
    if (!data) {
      return false;
    }
    // If reallocation succeeded, memory may or may not have been moved
    // to fulfill the allocation request, invalidating output->data.
    output->data = data;
    for (size_t i = output->capacity; i < input->size; ++i) {
      if (!g1_interfaces__msg__PlanTarget__init(&output->data[i])) {
        // If initialization of any new item fails, roll back
        // all previously initialized items. Existing items
        // in output are to be left unmodified.
        for (; i-- > output->capacity; ) {
          g1_interfaces__msg__PlanTarget__fini(&output->data[i]);
        }
        return false;
      }
    }
    output->capacity = input->size;
  }
  output->size = input->size;
  for (size_t i = 0; i < input->size; ++i) {
    if (!g1_interfaces__msg__PlanTarget__copy(
        &(input->data[i]), &(output->data[i])))
    {
      return false;
    }
  }
  return true;
}
