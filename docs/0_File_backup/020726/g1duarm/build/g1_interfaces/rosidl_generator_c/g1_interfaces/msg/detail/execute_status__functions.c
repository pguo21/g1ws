// generated from rosidl_generator_c/resource/idl__functions.c.em
// with input from g1_interfaces:msg/ExecuteStatus.idl
// generated code does not contain a copyright notice
#include "g1_interfaces/msg/detail/execute_status__functions.h"

#include <assert.h>
#include <stdbool.h>
#include <stdlib.h>
#include <string.h>

#include "rcutils/allocator.h"


// Include directives for member types
// Member `object_info`
#include "g1_interfaces/msg/detail/object_info__functions.h"
// Member `info`
// Member `retryable`
#include "rosidl_runtime_c/string_functions.h"
// Member `err`
#include "g1_interfaces/msg/detail/err_msg__functions.h"
// Member `arm_states`
#include "g1_interfaces/msg/detail/arm_states__functions.h"

bool
g1_interfaces__msg__ExecuteStatus__init(g1_interfaces__msg__ExecuteStatus * msg)
{
  if (!msg) {
    return false;
  }
  // object_info
  if (!g1_interfaces__msg__ObjectInfo__init(&msg->object_info)) {
    g1_interfaces__msg__ExecuteStatus__fini(msg);
    return false;
  }
  // time_use
  // info
  if (!rosidl_runtime_c__String__init(&msg->info)) {
    g1_interfaces__msg__ExecuteStatus__fini(msg);
    return false;
  }
  // current_phase
  // success
  // err
  if (!g1_interfaces__msg__ErrMsg__init(&msg->err)) {
    g1_interfaces__msg__ExecuteStatus__fini(msg);
    return false;
  }
  // arm_states
  if (!g1_interfaces__msg__ArmStates__init(&msg->arm_states)) {
    g1_interfaces__msg__ExecuteStatus__fini(msg);
    return false;
  }
  // retryable
  if (!rosidl_runtime_c__String__init(&msg->retryable)) {
    g1_interfaces__msg__ExecuteStatus__fini(msg);
    return false;
  }
  return true;
}

void
g1_interfaces__msg__ExecuteStatus__fini(g1_interfaces__msg__ExecuteStatus * msg)
{
  if (!msg) {
    return;
  }
  // object_info
  g1_interfaces__msg__ObjectInfo__fini(&msg->object_info);
  // time_use
  // info
  rosidl_runtime_c__String__fini(&msg->info);
  // current_phase
  // success
  // err
  g1_interfaces__msg__ErrMsg__fini(&msg->err);
  // arm_states
  g1_interfaces__msg__ArmStates__fini(&msg->arm_states);
  // retryable
  rosidl_runtime_c__String__fini(&msg->retryable);
}

bool
g1_interfaces__msg__ExecuteStatus__are_equal(const g1_interfaces__msg__ExecuteStatus * lhs, const g1_interfaces__msg__ExecuteStatus * rhs)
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
  // time_use
  if (lhs->time_use != rhs->time_use) {
    return false;
  }
  // info
  if (!rosidl_runtime_c__String__are_equal(
      &(lhs->info), &(rhs->info)))
  {
    return false;
  }
  // current_phase
  if (lhs->current_phase != rhs->current_phase) {
    return false;
  }
  // success
  if (lhs->success != rhs->success) {
    return false;
  }
  // err
  if (!g1_interfaces__msg__ErrMsg__are_equal(
      &(lhs->err), &(rhs->err)))
  {
    return false;
  }
  // arm_states
  if (!g1_interfaces__msg__ArmStates__are_equal(
      &(lhs->arm_states), &(rhs->arm_states)))
  {
    return false;
  }
  // retryable
  if (!rosidl_runtime_c__String__are_equal(
      &(lhs->retryable), &(rhs->retryable)))
  {
    return false;
  }
  return true;
}

bool
g1_interfaces__msg__ExecuteStatus__copy(
  const g1_interfaces__msg__ExecuteStatus * input,
  g1_interfaces__msg__ExecuteStatus * output)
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
  // time_use
  output->time_use = input->time_use;
  // info
  if (!rosidl_runtime_c__String__copy(
      &(input->info), &(output->info)))
  {
    return false;
  }
  // current_phase
  output->current_phase = input->current_phase;
  // success
  output->success = input->success;
  // err
  if (!g1_interfaces__msg__ErrMsg__copy(
      &(input->err), &(output->err)))
  {
    return false;
  }
  // arm_states
  if (!g1_interfaces__msg__ArmStates__copy(
      &(input->arm_states), &(output->arm_states)))
  {
    return false;
  }
  // retryable
  if (!rosidl_runtime_c__String__copy(
      &(input->retryable), &(output->retryable)))
  {
    return false;
  }
  return true;
}

g1_interfaces__msg__ExecuteStatus *
g1_interfaces__msg__ExecuteStatus__create()
{
  rcutils_allocator_t allocator = rcutils_get_default_allocator();
  g1_interfaces__msg__ExecuteStatus * msg = (g1_interfaces__msg__ExecuteStatus *)allocator.allocate(sizeof(g1_interfaces__msg__ExecuteStatus), allocator.state);
  if (!msg) {
    return NULL;
  }
  memset(msg, 0, sizeof(g1_interfaces__msg__ExecuteStatus));
  bool success = g1_interfaces__msg__ExecuteStatus__init(msg);
  if (!success) {
    allocator.deallocate(msg, allocator.state);
    return NULL;
  }
  return msg;
}

void
g1_interfaces__msg__ExecuteStatus__destroy(g1_interfaces__msg__ExecuteStatus * msg)
{
  rcutils_allocator_t allocator = rcutils_get_default_allocator();
  if (msg) {
    g1_interfaces__msg__ExecuteStatus__fini(msg);
  }
  allocator.deallocate(msg, allocator.state);
}


bool
g1_interfaces__msg__ExecuteStatus__Sequence__init(g1_interfaces__msg__ExecuteStatus__Sequence * array, size_t size)
{
  if (!array) {
    return false;
  }
  rcutils_allocator_t allocator = rcutils_get_default_allocator();
  g1_interfaces__msg__ExecuteStatus * data = NULL;

  if (size) {
    data = (g1_interfaces__msg__ExecuteStatus *)allocator.zero_allocate(size, sizeof(g1_interfaces__msg__ExecuteStatus), allocator.state);
    if (!data) {
      return false;
    }
    // initialize all array elements
    size_t i;
    for (i = 0; i < size; ++i) {
      bool success = g1_interfaces__msg__ExecuteStatus__init(&data[i]);
      if (!success) {
        break;
      }
    }
    if (i < size) {
      // if initialization failed finalize the already initialized array elements
      for (; i > 0; --i) {
        g1_interfaces__msg__ExecuteStatus__fini(&data[i - 1]);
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
g1_interfaces__msg__ExecuteStatus__Sequence__fini(g1_interfaces__msg__ExecuteStatus__Sequence * array)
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
      g1_interfaces__msg__ExecuteStatus__fini(&array->data[i]);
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

g1_interfaces__msg__ExecuteStatus__Sequence *
g1_interfaces__msg__ExecuteStatus__Sequence__create(size_t size)
{
  rcutils_allocator_t allocator = rcutils_get_default_allocator();
  g1_interfaces__msg__ExecuteStatus__Sequence * array = (g1_interfaces__msg__ExecuteStatus__Sequence *)allocator.allocate(sizeof(g1_interfaces__msg__ExecuteStatus__Sequence), allocator.state);
  if (!array) {
    return NULL;
  }
  bool success = g1_interfaces__msg__ExecuteStatus__Sequence__init(array, size);
  if (!success) {
    allocator.deallocate(array, allocator.state);
    return NULL;
  }
  return array;
}

void
g1_interfaces__msg__ExecuteStatus__Sequence__destroy(g1_interfaces__msg__ExecuteStatus__Sequence * array)
{
  rcutils_allocator_t allocator = rcutils_get_default_allocator();
  if (array) {
    g1_interfaces__msg__ExecuteStatus__Sequence__fini(array);
  }
  allocator.deallocate(array, allocator.state);
}

bool
g1_interfaces__msg__ExecuteStatus__Sequence__are_equal(const g1_interfaces__msg__ExecuteStatus__Sequence * lhs, const g1_interfaces__msg__ExecuteStatus__Sequence * rhs)
{
  if (!lhs || !rhs) {
    return false;
  }
  if (lhs->size != rhs->size) {
    return false;
  }
  for (size_t i = 0; i < lhs->size; ++i) {
    if (!g1_interfaces__msg__ExecuteStatus__are_equal(&(lhs->data[i]), &(rhs->data[i]))) {
      return false;
    }
  }
  return true;
}

bool
g1_interfaces__msg__ExecuteStatus__Sequence__copy(
  const g1_interfaces__msg__ExecuteStatus__Sequence * input,
  g1_interfaces__msg__ExecuteStatus__Sequence * output)
{
  if (!input || !output) {
    return false;
  }
  if (output->capacity < input->size) {
    const size_t allocation_size =
      input->size * sizeof(g1_interfaces__msg__ExecuteStatus);
    rcutils_allocator_t allocator = rcutils_get_default_allocator();
    g1_interfaces__msg__ExecuteStatus * data =
      (g1_interfaces__msg__ExecuteStatus *)allocator.reallocate(
      output->data, allocation_size, allocator.state);
    if (!data) {
      return false;
    }
    // If reallocation succeeded, memory may or may not have been moved
    // to fulfill the allocation request, invalidating output->data.
    output->data = data;
    for (size_t i = output->capacity; i < input->size; ++i) {
      if (!g1_interfaces__msg__ExecuteStatus__init(&output->data[i])) {
        // If initialization of any new item fails, roll back
        // all previously initialized items. Existing items
        // in output are to be left unmodified.
        for (; i-- > output->capacity; ) {
          g1_interfaces__msg__ExecuteStatus__fini(&output->data[i]);
        }
        return false;
      }
    }
    output->capacity = input->size;
  }
  output->size = input->size;
  for (size_t i = 0; i < input->size; ++i) {
    if (!g1_interfaces__msg__ExecuteStatus__copy(
        &(input->data[i]), &(output->data[i])))
    {
      return false;
    }
  }
  return true;
}
