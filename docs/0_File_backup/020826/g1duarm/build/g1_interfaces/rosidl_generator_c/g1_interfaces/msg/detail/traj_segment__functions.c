// generated from rosidl_generator_c/resource/idl__functions.c.em
// with input from g1_interfaces:msg/TrajSegment.idl
// generated code does not contain a copyright notice
#include "g1_interfaces/msg/detail/traj_segment__functions.h"

#include <assert.h>
#include <stdbool.h>
#include <stdlib.h>
#include <string.h>

#include "rcutils/allocator.h"


bool
g1_interfaces__msg__TrajSegment__init(g1_interfaces__msg__TrajSegment * msg)
{
  if (!msg) {
    return false;
  }
  // segment_type
  // boundary_index
  return true;
}

void
g1_interfaces__msg__TrajSegment__fini(g1_interfaces__msg__TrajSegment * msg)
{
  if (!msg) {
    return;
  }
  // segment_type
  // boundary_index
}

bool
g1_interfaces__msg__TrajSegment__are_equal(const g1_interfaces__msg__TrajSegment * lhs, const g1_interfaces__msg__TrajSegment * rhs)
{
  if (!lhs || !rhs) {
    return false;
  }
  // segment_type
  if (lhs->segment_type != rhs->segment_type) {
    return false;
  }
  // boundary_index
  if (lhs->boundary_index != rhs->boundary_index) {
    return false;
  }
  return true;
}

bool
g1_interfaces__msg__TrajSegment__copy(
  const g1_interfaces__msg__TrajSegment * input,
  g1_interfaces__msg__TrajSegment * output)
{
  if (!input || !output) {
    return false;
  }
  // segment_type
  output->segment_type = input->segment_type;
  // boundary_index
  output->boundary_index = input->boundary_index;
  return true;
}

g1_interfaces__msg__TrajSegment *
g1_interfaces__msg__TrajSegment__create()
{
  rcutils_allocator_t allocator = rcutils_get_default_allocator();
  g1_interfaces__msg__TrajSegment * msg = (g1_interfaces__msg__TrajSegment *)allocator.allocate(sizeof(g1_interfaces__msg__TrajSegment), allocator.state);
  if (!msg) {
    return NULL;
  }
  memset(msg, 0, sizeof(g1_interfaces__msg__TrajSegment));
  bool success = g1_interfaces__msg__TrajSegment__init(msg);
  if (!success) {
    allocator.deallocate(msg, allocator.state);
    return NULL;
  }
  return msg;
}

void
g1_interfaces__msg__TrajSegment__destroy(g1_interfaces__msg__TrajSegment * msg)
{
  rcutils_allocator_t allocator = rcutils_get_default_allocator();
  if (msg) {
    g1_interfaces__msg__TrajSegment__fini(msg);
  }
  allocator.deallocate(msg, allocator.state);
}


bool
g1_interfaces__msg__TrajSegment__Sequence__init(g1_interfaces__msg__TrajSegment__Sequence * array, size_t size)
{
  if (!array) {
    return false;
  }
  rcutils_allocator_t allocator = rcutils_get_default_allocator();
  g1_interfaces__msg__TrajSegment * data = NULL;

  if (size) {
    data = (g1_interfaces__msg__TrajSegment *)allocator.zero_allocate(size, sizeof(g1_interfaces__msg__TrajSegment), allocator.state);
    if (!data) {
      return false;
    }
    // initialize all array elements
    size_t i;
    for (i = 0; i < size; ++i) {
      bool success = g1_interfaces__msg__TrajSegment__init(&data[i]);
      if (!success) {
        break;
      }
    }
    if (i < size) {
      // if initialization failed finalize the already initialized array elements
      for (; i > 0; --i) {
        g1_interfaces__msg__TrajSegment__fini(&data[i - 1]);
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
g1_interfaces__msg__TrajSegment__Sequence__fini(g1_interfaces__msg__TrajSegment__Sequence * array)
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
      g1_interfaces__msg__TrajSegment__fini(&array->data[i]);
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

g1_interfaces__msg__TrajSegment__Sequence *
g1_interfaces__msg__TrajSegment__Sequence__create(size_t size)
{
  rcutils_allocator_t allocator = rcutils_get_default_allocator();
  g1_interfaces__msg__TrajSegment__Sequence * array = (g1_interfaces__msg__TrajSegment__Sequence *)allocator.allocate(sizeof(g1_interfaces__msg__TrajSegment__Sequence), allocator.state);
  if (!array) {
    return NULL;
  }
  bool success = g1_interfaces__msg__TrajSegment__Sequence__init(array, size);
  if (!success) {
    allocator.deallocate(array, allocator.state);
    return NULL;
  }
  return array;
}

void
g1_interfaces__msg__TrajSegment__Sequence__destroy(g1_interfaces__msg__TrajSegment__Sequence * array)
{
  rcutils_allocator_t allocator = rcutils_get_default_allocator();
  if (array) {
    g1_interfaces__msg__TrajSegment__Sequence__fini(array);
  }
  allocator.deallocate(array, allocator.state);
}

bool
g1_interfaces__msg__TrajSegment__Sequence__are_equal(const g1_interfaces__msg__TrajSegment__Sequence * lhs, const g1_interfaces__msg__TrajSegment__Sequence * rhs)
{
  if (!lhs || !rhs) {
    return false;
  }
  if (lhs->size != rhs->size) {
    return false;
  }
  for (size_t i = 0; i < lhs->size; ++i) {
    if (!g1_interfaces__msg__TrajSegment__are_equal(&(lhs->data[i]), &(rhs->data[i]))) {
      return false;
    }
  }
  return true;
}

bool
g1_interfaces__msg__TrajSegment__Sequence__copy(
  const g1_interfaces__msg__TrajSegment__Sequence * input,
  g1_interfaces__msg__TrajSegment__Sequence * output)
{
  if (!input || !output) {
    return false;
  }
  if (output->capacity < input->size) {
    const size_t allocation_size =
      input->size * sizeof(g1_interfaces__msg__TrajSegment);
    rcutils_allocator_t allocator = rcutils_get_default_allocator();
    g1_interfaces__msg__TrajSegment * data =
      (g1_interfaces__msg__TrajSegment *)allocator.reallocate(
      output->data, allocation_size, allocator.state);
    if (!data) {
      return false;
    }
    // If reallocation succeeded, memory may or may not have been moved
    // to fulfill the allocation request, invalidating output->data.
    output->data = data;
    for (size_t i = output->capacity; i < input->size; ++i) {
      if (!g1_interfaces__msg__TrajSegment__init(&output->data[i])) {
        // If initialization of any new item fails, roll back
        // all previously initialized items. Existing items
        // in output are to be left unmodified.
        for (; i-- > output->capacity; ) {
          g1_interfaces__msg__TrajSegment__fini(&output->data[i]);
        }
        return false;
      }
    }
    output->capacity = input->size;
  }
  output->size = input->size;
  for (size_t i = 0; i < input->size; ++i) {
    if (!g1_interfaces__msg__TrajSegment__copy(
        &(input->data[i]), &(output->data[i])))
    {
      return false;
    }
  }
  return true;
}
