// generated from rosidl_generator_c/resource/idl__functions.c.em
// with input from g1_interfaces:msg/TrajStatus.idl
// generated code does not contain a copyright notice
#include "g1_interfaces/msg/detail/traj_status__functions.h"

#include <assert.h>
#include <stdbool.h>
#include <stdlib.h>
#include <string.h>

#include "rcutils/allocator.h"


// Include directives for member types
// Member `time_use`
#include "builtin_interfaces/msg/detail/duration__functions.h"
// Member `joint_names`
#include "rosidl_runtime_c/string_functions.h"
// Member `joint_actual`
// Member `joint_desired`
// Member `joint_error`
#include "g1_interfaces/msg/detail/joint_quantity__functions.h"

bool
g1_interfaces__msg__TrajStatus__init(g1_interfaces__msg__TrajStatus * msg)
{
  if (!msg) {
    return false;
  }
  // time_use
  if (!builtin_interfaces__msg__Duration__init(&msg->time_use)) {
    g1_interfaces__msg__TrajStatus__fini(msg);
    return false;
  }
  // joint_names
  if (!rosidl_runtime_c__String__Sequence__init(&msg->joint_names, 0)) {
    g1_interfaces__msg__TrajStatus__fini(msg);
    return false;
  }
  // joint_actual
  if (!g1_interfaces__msg__JointQuantity__Sequence__init(&msg->joint_actual, 0)) {
    g1_interfaces__msg__TrajStatus__fini(msg);
    return false;
  }
  // joint_desired
  if (!g1_interfaces__msg__JointQuantity__Sequence__init(&msg->joint_desired, 0)) {
    g1_interfaces__msg__TrajStatus__fini(msg);
    return false;
  }
  // joint_error
  if (!g1_interfaces__msg__JointQuantity__Sequence__init(&msg->joint_error, 0)) {
    g1_interfaces__msg__TrajStatus__fini(msg);
    return false;
  }
  return true;
}

void
g1_interfaces__msg__TrajStatus__fini(g1_interfaces__msg__TrajStatus * msg)
{
  if (!msg) {
    return;
  }
  // time_use
  builtin_interfaces__msg__Duration__fini(&msg->time_use);
  // joint_names
  rosidl_runtime_c__String__Sequence__fini(&msg->joint_names);
  // joint_actual
  g1_interfaces__msg__JointQuantity__Sequence__fini(&msg->joint_actual);
  // joint_desired
  g1_interfaces__msg__JointQuantity__Sequence__fini(&msg->joint_desired);
  // joint_error
  g1_interfaces__msg__JointQuantity__Sequence__fini(&msg->joint_error);
}

bool
g1_interfaces__msg__TrajStatus__are_equal(const g1_interfaces__msg__TrajStatus * lhs, const g1_interfaces__msg__TrajStatus * rhs)
{
  if (!lhs || !rhs) {
    return false;
  }
  // time_use
  if (!builtin_interfaces__msg__Duration__are_equal(
      &(lhs->time_use), &(rhs->time_use)))
  {
    return false;
  }
  // joint_names
  if (!rosidl_runtime_c__String__Sequence__are_equal(
      &(lhs->joint_names), &(rhs->joint_names)))
  {
    return false;
  }
  // joint_actual
  if (!g1_interfaces__msg__JointQuantity__Sequence__are_equal(
      &(lhs->joint_actual), &(rhs->joint_actual)))
  {
    return false;
  }
  // joint_desired
  if (!g1_interfaces__msg__JointQuantity__Sequence__are_equal(
      &(lhs->joint_desired), &(rhs->joint_desired)))
  {
    return false;
  }
  // joint_error
  if (!g1_interfaces__msg__JointQuantity__Sequence__are_equal(
      &(lhs->joint_error), &(rhs->joint_error)))
  {
    return false;
  }
  return true;
}

bool
g1_interfaces__msg__TrajStatus__copy(
  const g1_interfaces__msg__TrajStatus * input,
  g1_interfaces__msg__TrajStatus * output)
{
  if (!input || !output) {
    return false;
  }
  // time_use
  if (!builtin_interfaces__msg__Duration__copy(
      &(input->time_use), &(output->time_use)))
  {
    return false;
  }
  // joint_names
  if (!rosidl_runtime_c__String__Sequence__copy(
      &(input->joint_names), &(output->joint_names)))
  {
    return false;
  }
  // joint_actual
  if (!g1_interfaces__msg__JointQuantity__Sequence__copy(
      &(input->joint_actual), &(output->joint_actual)))
  {
    return false;
  }
  // joint_desired
  if (!g1_interfaces__msg__JointQuantity__Sequence__copy(
      &(input->joint_desired), &(output->joint_desired)))
  {
    return false;
  }
  // joint_error
  if (!g1_interfaces__msg__JointQuantity__Sequence__copy(
      &(input->joint_error), &(output->joint_error)))
  {
    return false;
  }
  return true;
}

g1_interfaces__msg__TrajStatus *
g1_interfaces__msg__TrajStatus__create()
{
  rcutils_allocator_t allocator = rcutils_get_default_allocator();
  g1_interfaces__msg__TrajStatus * msg = (g1_interfaces__msg__TrajStatus *)allocator.allocate(sizeof(g1_interfaces__msg__TrajStatus), allocator.state);
  if (!msg) {
    return NULL;
  }
  memset(msg, 0, sizeof(g1_interfaces__msg__TrajStatus));
  bool success = g1_interfaces__msg__TrajStatus__init(msg);
  if (!success) {
    allocator.deallocate(msg, allocator.state);
    return NULL;
  }
  return msg;
}

void
g1_interfaces__msg__TrajStatus__destroy(g1_interfaces__msg__TrajStatus * msg)
{
  rcutils_allocator_t allocator = rcutils_get_default_allocator();
  if (msg) {
    g1_interfaces__msg__TrajStatus__fini(msg);
  }
  allocator.deallocate(msg, allocator.state);
}


bool
g1_interfaces__msg__TrajStatus__Sequence__init(g1_interfaces__msg__TrajStatus__Sequence * array, size_t size)
{
  if (!array) {
    return false;
  }
  rcutils_allocator_t allocator = rcutils_get_default_allocator();
  g1_interfaces__msg__TrajStatus * data = NULL;

  if (size) {
    data = (g1_interfaces__msg__TrajStatus *)allocator.zero_allocate(size, sizeof(g1_interfaces__msg__TrajStatus), allocator.state);
    if (!data) {
      return false;
    }
    // initialize all array elements
    size_t i;
    for (i = 0; i < size; ++i) {
      bool success = g1_interfaces__msg__TrajStatus__init(&data[i]);
      if (!success) {
        break;
      }
    }
    if (i < size) {
      // if initialization failed finalize the already initialized array elements
      for (; i > 0; --i) {
        g1_interfaces__msg__TrajStatus__fini(&data[i - 1]);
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
g1_interfaces__msg__TrajStatus__Sequence__fini(g1_interfaces__msg__TrajStatus__Sequence * array)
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
      g1_interfaces__msg__TrajStatus__fini(&array->data[i]);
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

g1_interfaces__msg__TrajStatus__Sequence *
g1_interfaces__msg__TrajStatus__Sequence__create(size_t size)
{
  rcutils_allocator_t allocator = rcutils_get_default_allocator();
  g1_interfaces__msg__TrajStatus__Sequence * array = (g1_interfaces__msg__TrajStatus__Sequence *)allocator.allocate(sizeof(g1_interfaces__msg__TrajStatus__Sequence), allocator.state);
  if (!array) {
    return NULL;
  }
  bool success = g1_interfaces__msg__TrajStatus__Sequence__init(array, size);
  if (!success) {
    allocator.deallocate(array, allocator.state);
    return NULL;
  }
  return array;
}

void
g1_interfaces__msg__TrajStatus__Sequence__destroy(g1_interfaces__msg__TrajStatus__Sequence * array)
{
  rcutils_allocator_t allocator = rcutils_get_default_allocator();
  if (array) {
    g1_interfaces__msg__TrajStatus__Sequence__fini(array);
  }
  allocator.deallocate(array, allocator.state);
}

bool
g1_interfaces__msg__TrajStatus__Sequence__are_equal(const g1_interfaces__msg__TrajStatus__Sequence * lhs, const g1_interfaces__msg__TrajStatus__Sequence * rhs)
{
  if (!lhs || !rhs) {
    return false;
  }
  if (lhs->size != rhs->size) {
    return false;
  }
  for (size_t i = 0; i < lhs->size; ++i) {
    if (!g1_interfaces__msg__TrajStatus__are_equal(&(lhs->data[i]), &(rhs->data[i]))) {
      return false;
    }
  }
  return true;
}

bool
g1_interfaces__msg__TrajStatus__Sequence__copy(
  const g1_interfaces__msg__TrajStatus__Sequence * input,
  g1_interfaces__msg__TrajStatus__Sequence * output)
{
  if (!input || !output) {
    return false;
  }
  if (output->capacity < input->size) {
    const size_t allocation_size =
      input->size * sizeof(g1_interfaces__msg__TrajStatus);
    rcutils_allocator_t allocator = rcutils_get_default_allocator();
    g1_interfaces__msg__TrajStatus * data =
      (g1_interfaces__msg__TrajStatus *)allocator.reallocate(
      output->data, allocation_size, allocator.state);
    if (!data) {
      return false;
    }
    // If reallocation succeeded, memory may or may not have been moved
    // to fulfill the allocation request, invalidating output->data.
    output->data = data;
    for (size_t i = output->capacity; i < input->size; ++i) {
      if (!g1_interfaces__msg__TrajStatus__init(&output->data[i])) {
        // If initialization of any new item fails, roll back
        // all previously initialized items. Existing items
        // in output are to be left unmodified.
        for (; i-- > output->capacity; ) {
          g1_interfaces__msg__TrajStatus__fini(&output->data[i]);
        }
        return false;
      }
    }
    output->capacity = input->size;
  }
  output->size = input->size;
  for (size_t i = 0; i < input->size; ++i) {
    if (!g1_interfaces__msg__TrajStatus__copy(
        &(input->data[i]), &(output->data[i])))
    {
      return false;
    }
  }
  return true;
}
