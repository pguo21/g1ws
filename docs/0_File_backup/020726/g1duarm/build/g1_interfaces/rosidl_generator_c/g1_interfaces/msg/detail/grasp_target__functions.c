// generated from rosidl_generator_c/resource/idl__functions.c.em
// with input from g1_interfaces:msg/GraspTarget.idl
// generated code does not contain a copyright notice
#include "g1_interfaces/msg/detail/grasp_target__functions.h"

#include <assert.h>
#include <stdbool.h>
#include <stdlib.h>
#include <string.h>

#include "rcutils/allocator.h"


// Include directives for member types
// Member `header`
#include "std_msgs/msg/detail/header__functions.h"
// Member `object_info`
#include "g1_interfaces/msg/detail/object_info__functions.h"
// Member `grasp_pose`
#include "g1_interfaces/msg/detail/grasp_pose__functions.h"

bool
g1_interfaces__msg__GraspTarget__init(g1_interfaces__msg__GraspTarget * msg)
{
  if (!msg) {
    return false;
  }
  // header
  if (!std_msgs__msg__Header__init(&msg->header)) {
    g1_interfaces__msg__GraspTarget__fini(msg);
    return false;
  }
  // object_info
  if (!g1_interfaces__msg__ObjectInfo__init(&msg->object_info)) {
    g1_interfaces__msg__GraspTarget__fini(msg);
    return false;
  }
  // grasp_pose
  if (!g1_interfaces__msg__GraspPose__init(&msg->grasp_pose)) {
    g1_interfaces__msg__GraspTarget__fini(msg);
    return false;
  }
  return true;
}

void
g1_interfaces__msg__GraspTarget__fini(g1_interfaces__msg__GraspTarget * msg)
{
  if (!msg) {
    return;
  }
  // header
  std_msgs__msg__Header__fini(&msg->header);
  // object_info
  g1_interfaces__msg__ObjectInfo__fini(&msg->object_info);
  // grasp_pose
  g1_interfaces__msg__GraspPose__fini(&msg->grasp_pose);
}

bool
g1_interfaces__msg__GraspTarget__are_equal(const g1_interfaces__msg__GraspTarget * lhs, const g1_interfaces__msg__GraspTarget * rhs)
{
  if (!lhs || !rhs) {
    return false;
  }
  // header
  if (!std_msgs__msg__Header__are_equal(
      &(lhs->header), &(rhs->header)))
  {
    return false;
  }
  // object_info
  if (!g1_interfaces__msg__ObjectInfo__are_equal(
      &(lhs->object_info), &(rhs->object_info)))
  {
    return false;
  }
  // grasp_pose
  if (!g1_interfaces__msg__GraspPose__are_equal(
      &(lhs->grasp_pose), &(rhs->grasp_pose)))
  {
    return false;
  }
  return true;
}

bool
g1_interfaces__msg__GraspTarget__copy(
  const g1_interfaces__msg__GraspTarget * input,
  g1_interfaces__msg__GraspTarget * output)
{
  if (!input || !output) {
    return false;
  }
  // header
  if (!std_msgs__msg__Header__copy(
      &(input->header), &(output->header)))
  {
    return false;
  }
  // object_info
  if (!g1_interfaces__msg__ObjectInfo__copy(
      &(input->object_info), &(output->object_info)))
  {
    return false;
  }
  // grasp_pose
  if (!g1_interfaces__msg__GraspPose__copy(
      &(input->grasp_pose), &(output->grasp_pose)))
  {
    return false;
  }
  return true;
}

g1_interfaces__msg__GraspTarget *
g1_interfaces__msg__GraspTarget__create()
{
  rcutils_allocator_t allocator = rcutils_get_default_allocator();
  g1_interfaces__msg__GraspTarget * msg = (g1_interfaces__msg__GraspTarget *)allocator.allocate(sizeof(g1_interfaces__msg__GraspTarget), allocator.state);
  if (!msg) {
    return NULL;
  }
  memset(msg, 0, sizeof(g1_interfaces__msg__GraspTarget));
  bool success = g1_interfaces__msg__GraspTarget__init(msg);
  if (!success) {
    allocator.deallocate(msg, allocator.state);
    return NULL;
  }
  return msg;
}

void
g1_interfaces__msg__GraspTarget__destroy(g1_interfaces__msg__GraspTarget * msg)
{
  rcutils_allocator_t allocator = rcutils_get_default_allocator();
  if (msg) {
    g1_interfaces__msg__GraspTarget__fini(msg);
  }
  allocator.deallocate(msg, allocator.state);
}


bool
g1_interfaces__msg__GraspTarget__Sequence__init(g1_interfaces__msg__GraspTarget__Sequence * array, size_t size)
{
  if (!array) {
    return false;
  }
  rcutils_allocator_t allocator = rcutils_get_default_allocator();
  g1_interfaces__msg__GraspTarget * data = NULL;

  if (size) {
    data = (g1_interfaces__msg__GraspTarget *)allocator.zero_allocate(size, sizeof(g1_interfaces__msg__GraspTarget), allocator.state);
    if (!data) {
      return false;
    }
    // initialize all array elements
    size_t i;
    for (i = 0; i < size; ++i) {
      bool success = g1_interfaces__msg__GraspTarget__init(&data[i]);
      if (!success) {
        break;
      }
    }
    if (i < size) {
      // if initialization failed finalize the already initialized array elements
      for (; i > 0; --i) {
        g1_interfaces__msg__GraspTarget__fini(&data[i - 1]);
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
g1_interfaces__msg__GraspTarget__Sequence__fini(g1_interfaces__msg__GraspTarget__Sequence * array)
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
      g1_interfaces__msg__GraspTarget__fini(&array->data[i]);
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

g1_interfaces__msg__GraspTarget__Sequence *
g1_interfaces__msg__GraspTarget__Sequence__create(size_t size)
{
  rcutils_allocator_t allocator = rcutils_get_default_allocator();
  g1_interfaces__msg__GraspTarget__Sequence * array = (g1_interfaces__msg__GraspTarget__Sequence *)allocator.allocate(sizeof(g1_interfaces__msg__GraspTarget__Sequence), allocator.state);
  if (!array) {
    return NULL;
  }
  bool success = g1_interfaces__msg__GraspTarget__Sequence__init(array, size);
  if (!success) {
    allocator.deallocate(array, allocator.state);
    return NULL;
  }
  return array;
}

void
g1_interfaces__msg__GraspTarget__Sequence__destroy(g1_interfaces__msg__GraspTarget__Sequence * array)
{
  rcutils_allocator_t allocator = rcutils_get_default_allocator();
  if (array) {
    g1_interfaces__msg__GraspTarget__Sequence__fini(array);
  }
  allocator.deallocate(array, allocator.state);
}

bool
g1_interfaces__msg__GraspTarget__Sequence__are_equal(const g1_interfaces__msg__GraspTarget__Sequence * lhs, const g1_interfaces__msg__GraspTarget__Sequence * rhs)
{
  if (!lhs || !rhs) {
    return false;
  }
  if (lhs->size != rhs->size) {
    return false;
  }
  for (size_t i = 0; i < lhs->size; ++i) {
    if (!g1_interfaces__msg__GraspTarget__are_equal(&(lhs->data[i]), &(rhs->data[i]))) {
      return false;
    }
  }
  return true;
}

bool
g1_interfaces__msg__GraspTarget__Sequence__copy(
  const g1_interfaces__msg__GraspTarget__Sequence * input,
  g1_interfaces__msg__GraspTarget__Sequence * output)
{
  if (!input || !output) {
    return false;
  }
  if (output->capacity < input->size) {
    const size_t allocation_size =
      input->size * sizeof(g1_interfaces__msg__GraspTarget);
    rcutils_allocator_t allocator = rcutils_get_default_allocator();
    g1_interfaces__msg__GraspTarget * data =
      (g1_interfaces__msg__GraspTarget *)allocator.reallocate(
      output->data, allocation_size, allocator.state);
    if (!data) {
      return false;
    }
    // If reallocation succeeded, memory may or may not have been moved
    // to fulfill the allocation request, invalidating output->data.
    output->data = data;
    for (size_t i = output->capacity; i < input->size; ++i) {
      if (!g1_interfaces__msg__GraspTarget__init(&output->data[i])) {
        // If initialization of any new item fails, roll back
        // all previously initialized items. Existing items
        // in output are to be left unmodified.
        for (; i-- > output->capacity; ) {
          g1_interfaces__msg__GraspTarget__fini(&output->data[i]);
        }
        return false;
      }
    }
    output->capacity = input->size;
  }
  output->size = input->size;
  for (size_t i = 0; i < input->size; ++i) {
    if (!g1_interfaces__msg__GraspTarget__copy(
        &(input->data[i]), &(output->data[i])))
    {
      return false;
    }
  }
  return true;
}
