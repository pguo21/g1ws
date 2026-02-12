// generated from rosidl_generator_c/resource/idl__functions.c.em
// with input from g1_interfaces:msg/TaskStatus.idl
// generated code does not contain a copyright notice
#include "g1_interfaces/msg/detail/task_status__functions.h"

#include <assert.h>
#include <stdbool.h>
#include <stdlib.h>
#include <string.h>

#include "rcutils/allocator.h"


// Include directives for member types
// Member `status_msg`
#include "rosidl_runtime_c/string_functions.h"

bool
g1_interfaces__msg__TaskStatus__init(g1_interfaces__msg__TaskStatus * msg)
{
  if (!msg) {
    return false;
  }
  // process_time
  // object_completed
  // objects_total
  // status_msg
  if (!rosidl_runtime_c__String__init(&msg->status_msg)) {
    g1_interfaces__msg__TaskStatus__fini(msg);
    return false;
  }
  return true;
}

void
g1_interfaces__msg__TaskStatus__fini(g1_interfaces__msg__TaskStatus * msg)
{
  if (!msg) {
    return;
  }
  // process_time
  // object_completed
  // objects_total
  // status_msg
  rosidl_runtime_c__String__fini(&msg->status_msg);
}

bool
g1_interfaces__msg__TaskStatus__are_equal(const g1_interfaces__msg__TaskStatus * lhs, const g1_interfaces__msg__TaskStatus * rhs)
{
  if (!lhs || !rhs) {
    return false;
  }
  // process_time
  if (lhs->process_time != rhs->process_time) {
    return false;
  }
  // object_completed
  if (lhs->object_completed != rhs->object_completed) {
    return false;
  }
  // objects_total
  if (lhs->objects_total != rhs->objects_total) {
    return false;
  }
  // status_msg
  if (!rosidl_runtime_c__String__are_equal(
      &(lhs->status_msg), &(rhs->status_msg)))
  {
    return false;
  }
  return true;
}

bool
g1_interfaces__msg__TaskStatus__copy(
  const g1_interfaces__msg__TaskStatus * input,
  g1_interfaces__msg__TaskStatus * output)
{
  if (!input || !output) {
    return false;
  }
  // process_time
  output->process_time = input->process_time;
  // object_completed
  output->object_completed = input->object_completed;
  // objects_total
  output->objects_total = input->objects_total;
  // status_msg
  if (!rosidl_runtime_c__String__copy(
      &(input->status_msg), &(output->status_msg)))
  {
    return false;
  }
  return true;
}

g1_interfaces__msg__TaskStatus *
g1_interfaces__msg__TaskStatus__create()
{
  rcutils_allocator_t allocator = rcutils_get_default_allocator();
  g1_interfaces__msg__TaskStatus * msg = (g1_interfaces__msg__TaskStatus *)allocator.allocate(sizeof(g1_interfaces__msg__TaskStatus), allocator.state);
  if (!msg) {
    return NULL;
  }
  memset(msg, 0, sizeof(g1_interfaces__msg__TaskStatus));
  bool success = g1_interfaces__msg__TaskStatus__init(msg);
  if (!success) {
    allocator.deallocate(msg, allocator.state);
    return NULL;
  }
  return msg;
}

void
g1_interfaces__msg__TaskStatus__destroy(g1_interfaces__msg__TaskStatus * msg)
{
  rcutils_allocator_t allocator = rcutils_get_default_allocator();
  if (msg) {
    g1_interfaces__msg__TaskStatus__fini(msg);
  }
  allocator.deallocate(msg, allocator.state);
}


bool
g1_interfaces__msg__TaskStatus__Sequence__init(g1_interfaces__msg__TaskStatus__Sequence * array, size_t size)
{
  if (!array) {
    return false;
  }
  rcutils_allocator_t allocator = rcutils_get_default_allocator();
  g1_interfaces__msg__TaskStatus * data = NULL;

  if (size) {
    data = (g1_interfaces__msg__TaskStatus *)allocator.zero_allocate(size, sizeof(g1_interfaces__msg__TaskStatus), allocator.state);
    if (!data) {
      return false;
    }
    // initialize all array elements
    size_t i;
    for (i = 0; i < size; ++i) {
      bool success = g1_interfaces__msg__TaskStatus__init(&data[i]);
      if (!success) {
        break;
      }
    }
    if (i < size) {
      // if initialization failed finalize the already initialized array elements
      for (; i > 0; --i) {
        g1_interfaces__msg__TaskStatus__fini(&data[i - 1]);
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
g1_interfaces__msg__TaskStatus__Sequence__fini(g1_interfaces__msg__TaskStatus__Sequence * array)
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
      g1_interfaces__msg__TaskStatus__fini(&array->data[i]);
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

g1_interfaces__msg__TaskStatus__Sequence *
g1_interfaces__msg__TaskStatus__Sequence__create(size_t size)
{
  rcutils_allocator_t allocator = rcutils_get_default_allocator();
  g1_interfaces__msg__TaskStatus__Sequence * array = (g1_interfaces__msg__TaskStatus__Sequence *)allocator.allocate(sizeof(g1_interfaces__msg__TaskStatus__Sequence), allocator.state);
  if (!array) {
    return NULL;
  }
  bool success = g1_interfaces__msg__TaskStatus__Sequence__init(array, size);
  if (!success) {
    allocator.deallocate(array, allocator.state);
    return NULL;
  }
  return array;
}

void
g1_interfaces__msg__TaskStatus__Sequence__destroy(g1_interfaces__msg__TaskStatus__Sequence * array)
{
  rcutils_allocator_t allocator = rcutils_get_default_allocator();
  if (array) {
    g1_interfaces__msg__TaskStatus__Sequence__fini(array);
  }
  allocator.deallocate(array, allocator.state);
}

bool
g1_interfaces__msg__TaskStatus__Sequence__are_equal(const g1_interfaces__msg__TaskStatus__Sequence * lhs, const g1_interfaces__msg__TaskStatus__Sequence * rhs)
{
  if (!lhs || !rhs) {
    return false;
  }
  if (lhs->size != rhs->size) {
    return false;
  }
  for (size_t i = 0; i < lhs->size; ++i) {
    if (!g1_interfaces__msg__TaskStatus__are_equal(&(lhs->data[i]), &(rhs->data[i]))) {
      return false;
    }
  }
  return true;
}

bool
g1_interfaces__msg__TaskStatus__Sequence__copy(
  const g1_interfaces__msg__TaskStatus__Sequence * input,
  g1_interfaces__msg__TaskStatus__Sequence * output)
{
  if (!input || !output) {
    return false;
  }
  if (output->capacity < input->size) {
    const size_t allocation_size =
      input->size * sizeof(g1_interfaces__msg__TaskStatus);
    rcutils_allocator_t allocator = rcutils_get_default_allocator();
    g1_interfaces__msg__TaskStatus * data =
      (g1_interfaces__msg__TaskStatus *)allocator.reallocate(
      output->data, allocation_size, allocator.state);
    if (!data) {
      return false;
    }
    // If reallocation succeeded, memory may or may not have been moved
    // to fulfill the allocation request, invalidating output->data.
    output->data = data;
    for (size_t i = output->capacity; i < input->size; ++i) {
      if (!g1_interfaces__msg__TaskStatus__init(&output->data[i])) {
        // If initialization of any new item fails, roll back
        // all previously initialized items. Existing items
        // in output are to be left unmodified.
        for (; i-- > output->capacity; ) {
          g1_interfaces__msg__TaskStatus__fini(&output->data[i]);
        }
        return false;
      }
    }
    output->capacity = input->size;
  }
  output->size = input->size;
  for (size_t i = 0; i < input->size; ++i) {
    if (!g1_interfaces__msg__TaskStatus__copy(
        &(input->data[i]), &(output->data[i])))
    {
      return false;
    }
  }
  return true;
}
