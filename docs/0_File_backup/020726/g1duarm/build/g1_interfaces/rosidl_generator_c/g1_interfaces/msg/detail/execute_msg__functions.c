// generated from rosidl_generator_c/resource/idl__functions.c.em
// with input from g1_interfaces:msg/ExecuteMsg.idl
// generated code does not contain a copyright notice
#include "g1_interfaces/msg/detail/execute_msg__functions.h"

#include <assert.h>
#include <stdbool.h>
#include <stdlib.h>
#include <string.h>

#include "rcutils/allocator.h"


// Include directives for member types
// Member `plan_info`
#include "g1_interfaces/msg/detail/plan_one_info__functions.h"

bool
g1_interfaces__msg__ExecuteMsg__init(g1_interfaces__msg__ExecuteMsg * msg)
{
  if (!msg) {
    return false;
  }
  // success
  // plan_info
  if (!g1_interfaces__msg__PlanOneInfo__init(&msg->plan_info)) {
    g1_interfaces__msg__ExecuteMsg__fini(msg);
    return false;
  }
  return true;
}

void
g1_interfaces__msg__ExecuteMsg__fini(g1_interfaces__msg__ExecuteMsg * msg)
{
  if (!msg) {
    return;
  }
  // success
  // plan_info
  g1_interfaces__msg__PlanOneInfo__fini(&msg->plan_info);
}

bool
g1_interfaces__msg__ExecuteMsg__are_equal(const g1_interfaces__msg__ExecuteMsg * lhs, const g1_interfaces__msg__ExecuteMsg * rhs)
{
  if (!lhs || !rhs) {
    return false;
  }
  // success
  if (lhs->success != rhs->success) {
    return false;
  }
  // plan_info
  if (!g1_interfaces__msg__PlanOneInfo__are_equal(
      &(lhs->plan_info), &(rhs->plan_info)))
  {
    return false;
  }
  return true;
}

bool
g1_interfaces__msg__ExecuteMsg__copy(
  const g1_interfaces__msg__ExecuteMsg * input,
  g1_interfaces__msg__ExecuteMsg * output)
{
  if (!input || !output) {
    return false;
  }
  // success
  output->success = input->success;
  // plan_info
  if (!g1_interfaces__msg__PlanOneInfo__copy(
      &(input->plan_info), &(output->plan_info)))
  {
    return false;
  }
  return true;
}

g1_interfaces__msg__ExecuteMsg *
g1_interfaces__msg__ExecuteMsg__create()
{
  rcutils_allocator_t allocator = rcutils_get_default_allocator();
  g1_interfaces__msg__ExecuteMsg * msg = (g1_interfaces__msg__ExecuteMsg *)allocator.allocate(sizeof(g1_interfaces__msg__ExecuteMsg), allocator.state);
  if (!msg) {
    return NULL;
  }
  memset(msg, 0, sizeof(g1_interfaces__msg__ExecuteMsg));
  bool success = g1_interfaces__msg__ExecuteMsg__init(msg);
  if (!success) {
    allocator.deallocate(msg, allocator.state);
    return NULL;
  }
  return msg;
}

void
g1_interfaces__msg__ExecuteMsg__destroy(g1_interfaces__msg__ExecuteMsg * msg)
{
  rcutils_allocator_t allocator = rcutils_get_default_allocator();
  if (msg) {
    g1_interfaces__msg__ExecuteMsg__fini(msg);
  }
  allocator.deallocate(msg, allocator.state);
}


bool
g1_interfaces__msg__ExecuteMsg__Sequence__init(g1_interfaces__msg__ExecuteMsg__Sequence * array, size_t size)
{
  if (!array) {
    return false;
  }
  rcutils_allocator_t allocator = rcutils_get_default_allocator();
  g1_interfaces__msg__ExecuteMsg * data = NULL;

  if (size) {
    data = (g1_interfaces__msg__ExecuteMsg *)allocator.zero_allocate(size, sizeof(g1_interfaces__msg__ExecuteMsg), allocator.state);
    if (!data) {
      return false;
    }
    // initialize all array elements
    size_t i;
    for (i = 0; i < size; ++i) {
      bool success = g1_interfaces__msg__ExecuteMsg__init(&data[i]);
      if (!success) {
        break;
      }
    }
    if (i < size) {
      // if initialization failed finalize the already initialized array elements
      for (; i > 0; --i) {
        g1_interfaces__msg__ExecuteMsg__fini(&data[i - 1]);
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
g1_interfaces__msg__ExecuteMsg__Sequence__fini(g1_interfaces__msg__ExecuteMsg__Sequence * array)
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
      g1_interfaces__msg__ExecuteMsg__fini(&array->data[i]);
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

g1_interfaces__msg__ExecuteMsg__Sequence *
g1_interfaces__msg__ExecuteMsg__Sequence__create(size_t size)
{
  rcutils_allocator_t allocator = rcutils_get_default_allocator();
  g1_interfaces__msg__ExecuteMsg__Sequence * array = (g1_interfaces__msg__ExecuteMsg__Sequence *)allocator.allocate(sizeof(g1_interfaces__msg__ExecuteMsg__Sequence), allocator.state);
  if (!array) {
    return NULL;
  }
  bool success = g1_interfaces__msg__ExecuteMsg__Sequence__init(array, size);
  if (!success) {
    allocator.deallocate(array, allocator.state);
    return NULL;
  }
  return array;
}

void
g1_interfaces__msg__ExecuteMsg__Sequence__destroy(g1_interfaces__msg__ExecuteMsg__Sequence * array)
{
  rcutils_allocator_t allocator = rcutils_get_default_allocator();
  if (array) {
    g1_interfaces__msg__ExecuteMsg__Sequence__fini(array);
  }
  allocator.deallocate(array, allocator.state);
}

bool
g1_interfaces__msg__ExecuteMsg__Sequence__are_equal(const g1_interfaces__msg__ExecuteMsg__Sequence * lhs, const g1_interfaces__msg__ExecuteMsg__Sequence * rhs)
{
  if (!lhs || !rhs) {
    return false;
  }
  if (lhs->size != rhs->size) {
    return false;
  }
  for (size_t i = 0; i < lhs->size; ++i) {
    if (!g1_interfaces__msg__ExecuteMsg__are_equal(&(lhs->data[i]), &(rhs->data[i]))) {
      return false;
    }
  }
  return true;
}

bool
g1_interfaces__msg__ExecuteMsg__Sequence__copy(
  const g1_interfaces__msg__ExecuteMsg__Sequence * input,
  g1_interfaces__msg__ExecuteMsg__Sequence * output)
{
  if (!input || !output) {
    return false;
  }
  if (output->capacity < input->size) {
    const size_t allocation_size =
      input->size * sizeof(g1_interfaces__msg__ExecuteMsg);
    rcutils_allocator_t allocator = rcutils_get_default_allocator();
    g1_interfaces__msg__ExecuteMsg * data =
      (g1_interfaces__msg__ExecuteMsg *)allocator.reallocate(
      output->data, allocation_size, allocator.state);
    if (!data) {
      return false;
    }
    // If reallocation succeeded, memory may or may not have been moved
    // to fulfill the allocation request, invalidating output->data.
    output->data = data;
    for (size_t i = output->capacity; i < input->size; ++i) {
      if (!g1_interfaces__msg__ExecuteMsg__init(&output->data[i])) {
        // If initialization of any new item fails, roll back
        // all previously initialized items. Existing items
        // in output are to be left unmodified.
        for (; i-- > output->capacity; ) {
          g1_interfaces__msg__ExecuteMsg__fini(&output->data[i]);
        }
        return false;
      }
    }
    output->capacity = input->size;
  }
  output->size = input->size;
  for (size_t i = 0; i < input->size; ++i) {
    if (!g1_interfaces__msg__ExecuteMsg__copy(
        &(input->data[i]), &(output->data[i])))
    {
      return false;
    }
  }
  return true;
}
