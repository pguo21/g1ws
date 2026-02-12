// generated from rosidl_generator_c/resource/idl__functions.c.em
// with input from g1_interfaces:msg/GraspCOMP.idl
// generated code does not contain a copyright notice
#include "g1_interfaces/msg/detail/grasp_comp__functions.h"

#include <assert.h>
#include <stdbool.h>
#include <stdlib.h>
#include <string.h>

#include "rcutils/allocator.h"


bool
g1_interfaces__msg__GraspCOMP__init(g1_interfaces__msg__GraspCOMP * msg)
{
  if (!msg) {
    return false;
  }
  // confidence
  return true;
}

void
g1_interfaces__msg__GraspCOMP__fini(g1_interfaces__msg__GraspCOMP * msg)
{
  if (!msg) {
    return;
  }
  // confidence
}

bool
g1_interfaces__msg__GraspCOMP__are_equal(const g1_interfaces__msg__GraspCOMP * lhs, const g1_interfaces__msg__GraspCOMP * rhs)
{
  if (!lhs || !rhs) {
    return false;
  }
  // confidence
  if (lhs->confidence != rhs->confidence) {
    return false;
  }
  return true;
}

bool
g1_interfaces__msg__GraspCOMP__copy(
  const g1_interfaces__msg__GraspCOMP * input,
  g1_interfaces__msg__GraspCOMP * output)
{
  if (!input || !output) {
    return false;
  }
  // confidence
  output->confidence = input->confidence;
  return true;
}

g1_interfaces__msg__GraspCOMP *
g1_interfaces__msg__GraspCOMP__create()
{
  rcutils_allocator_t allocator = rcutils_get_default_allocator();
  g1_interfaces__msg__GraspCOMP * msg = (g1_interfaces__msg__GraspCOMP *)allocator.allocate(sizeof(g1_interfaces__msg__GraspCOMP), allocator.state);
  if (!msg) {
    return NULL;
  }
  memset(msg, 0, sizeof(g1_interfaces__msg__GraspCOMP));
  bool success = g1_interfaces__msg__GraspCOMP__init(msg);
  if (!success) {
    allocator.deallocate(msg, allocator.state);
    return NULL;
  }
  return msg;
}

void
g1_interfaces__msg__GraspCOMP__destroy(g1_interfaces__msg__GraspCOMP * msg)
{
  rcutils_allocator_t allocator = rcutils_get_default_allocator();
  if (msg) {
    g1_interfaces__msg__GraspCOMP__fini(msg);
  }
  allocator.deallocate(msg, allocator.state);
}


bool
g1_interfaces__msg__GraspCOMP__Sequence__init(g1_interfaces__msg__GraspCOMP__Sequence * array, size_t size)
{
  if (!array) {
    return false;
  }
  rcutils_allocator_t allocator = rcutils_get_default_allocator();
  g1_interfaces__msg__GraspCOMP * data = NULL;

  if (size) {
    data = (g1_interfaces__msg__GraspCOMP *)allocator.zero_allocate(size, sizeof(g1_interfaces__msg__GraspCOMP), allocator.state);
    if (!data) {
      return false;
    }
    // initialize all array elements
    size_t i;
    for (i = 0; i < size; ++i) {
      bool success = g1_interfaces__msg__GraspCOMP__init(&data[i]);
      if (!success) {
        break;
      }
    }
    if (i < size) {
      // if initialization failed finalize the already initialized array elements
      for (; i > 0; --i) {
        g1_interfaces__msg__GraspCOMP__fini(&data[i - 1]);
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
g1_interfaces__msg__GraspCOMP__Sequence__fini(g1_interfaces__msg__GraspCOMP__Sequence * array)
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
      g1_interfaces__msg__GraspCOMP__fini(&array->data[i]);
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

g1_interfaces__msg__GraspCOMP__Sequence *
g1_interfaces__msg__GraspCOMP__Sequence__create(size_t size)
{
  rcutils_allocator_t allocator = rcutils_get_default_allocator();
  g1_interfaces__msg__GraspCOMP__Sequence * array = (g1_interfaces__msg__GraspCOMP__Sequence *)allocator.allocate(sizeof(g1_interfaces__msg__GraspCOMP__Sequence), allocator.state);
  if (!array) {
    return NULL;
  }
  bool success = g1_interfaces__msg__GraspCOMP__Sequence__init(array, size);
  if (!success) {
    allocator.deallocate(array, allocator.state);
    return NULL;
  }
  return array;
}

void
g1_interfaces__msg__GraspCOMP__Sequence__destroy(g1_interfaces__msg__GraspCOMP__Sequence * array)
{
  rcutils_allocator_t allocator = rcutils_get_default_allocator();
  if (array) {
    g1_interfaces__msg__GraspCOMP__Sequence__fini(array);
  }
  allocator.deallocate(array, allocator.state);
}

bool
g1_interfaces__msg__GraspCOMP__Sequence__are_equal(const g1_interfaces__msg__GraspCOMP__Sequence * lhs, const g1_interfaces__msg__GraspCOMP__Sequence * rhs)
{
  if (!lhs || !rhs) {
    return false;
  }
  if (lhs->size != rhs->size) {
    return false;
  }
  for (size_t i = 0; i < lhs->size; ++i) {
    if (!g1_interfaces__msg__GraspCOMP__are_equal(&(lhs->data[i]), &(rhs->data[i]))) {
      return false;
    }
  }
  return true;
}

bool
g1_interfaces__msg__GraspCOMP__Sequence__copy(
  const g1_interfaces__msg__GraspCOMP__Sequence * input,
  g1_interfaces__msg__GraspCOMP__Sequence * output)
{
  if (!input || !output) {
    return false;
  }
  if (output->capacity < input->size) {
    const size_t allocation_size =
      input->size * sizeof(g1_interfaces__msg__GraspCOMP);
    rcutils_allocator_t allocator = rcutils_get_default_allocator();
    g1_interfaces__msg__GraspCOMP * data =
      (g1_interfaces__msg__GraspCOMP *)allocator.reallocate(
      output->data, allocation_size, allocator.state);
    if (!data) {
      return false;
    }
    // If reallocation succeeded, memory may or may not have been moved
    // to fulfill the allocation request, invalidating output->data.
    output->data = data;
    for (size_t i = output->capacity; i < input->size; ++i) {
      if (!g1_interfaces__msg__GraspCOMP__init(&output->data[i])) {
        // If initialization of any new item fails, roll back
        // all previously initialized items. Existing items
        // in output are to be left unmodified.
        for (; i-- > output->capacity; ) {
          g1_interfaces__msg__GraspCOMP__fini(&output->data[i]);
        }
        return false;
      }
    }
    output->capacity = input->size;
  }
  output->size = input->size;
  for (size_t i = 0; i < input->size; ++i) {
    if (!g1_interfaces__msg__GraspCOMP__copy(
        &(input->data[i]), &(output->data[i])))
    {
      return false;
    }
  }
  return true;
}
