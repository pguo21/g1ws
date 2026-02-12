// generated from rosidl_generator_c/resource/idl__functions.c.em
// with input from g1_interfaces:msg/IKJointsComp.idl
// generated code does not contain a copyright notice
#include "g1_interfaces/msg/detail/ik_joints_comp__functions.h"

#include <assert.h>
#include <stdbool.h>
#include <stdlib.h>
#include <string.h>

#include "rcutils/allocator.h"


// Include directives for member types
// Member `action_comp`
#include "g1_interfaces/msg/detail/action_comp__functions.h"

bool
g1_interfaces__msg__IKJointsComp__init(g1_interfaces__msg__IKJointsComp * msg)
{
  if (!msg) {
    return false;
  }
  // cost_displ
  // cost_limit
  // cost_manip
  // cost_flip
  // cost_total
  // action_comp
  if (!g1_interfaces__msg__ActionComp__init(&msg->action_comp)) {
    g1_interfaces__msg__IKJointsComp__fini(msg);
    return false;
  }
  return true;
}

void
g1_interfaces__msg__IKJointsComp__fini(g1_interfaces__msg__IKJointsComp * msg)
{
  if (!msg) {
    return;
  }
  // cost_displ
  // cost_limit
  // cost_manip
  // cost_flip
  // cost_total
  // action_comp
  g1_interfaces__msg__ActionComp__fini(&msg->action_comp);
}

bool
g1_interfaces__msg__IKJointsComp__are_equal(const g1_interfaces__msg__IKJointsComp * lhs, const g1_interfaces__msg__IKJointsComp * rhs)
{
  if (!lhs || !rhs) {
    return false;
  }
  // cost_displ
  if (lhs->cost_displ != rhs->cost_displ) {
    return false;
  }
  // cost_limit
  if (lhs->cost_limit != rhs->cost_limit) {
    return false;
  }
  // cost_manip
  if (lhs->cost_manip != rhs->cost_manip) {
    return false;
  }
  // cost_flip
  if (lhs->cost_flip != rhs->cost_flip) {
    return false;
  }
  // cost_total
  if (lhs->cost_total != rhs->cost_total) {
    return false;
  }
  // action_comp
  if (!g1_interfaces__msg__ActionComp__are_equal(
      &(lhs->action_comp), &(rhs->action_comp)))
  {
    return false;
  }
  return true;
}

bool
g1_interfaces__msg__IKJointsComp__copy(
  const g1_interfaces__msg__IKJointsComp * input,
  g1_interfaces__msg__IKJointsComp * output)
{
  if (!input || !output) {
    return false;
  }
  // cost_displ
  output->cost_displ = input->cost_displ;
  // cost_limit
  output->cost_limit = input->cost_limit;
  // cost_manip
  output->cost_manip = input->cost_manip;
  // cost_flip
  output->cost_flip = input->cost_flip;
  // cost_total
  output->cost_total = input->cost_total;
  // action_comp
  if (!g1_interfaces__msg__ActionComp__copy(
      &(input->action_comp), &(output->action_comp)))
  {
    return false;
  }
  return true;
}

g1_interfaces__msg__IKJointsComp *
g1_interfaces__msg__IKJointsComp__create()
{
  rcutils_allocator_t allocator = rcutils_get_default_allocator();
  g1_interfaces__msg__IKJointsComp * msg = (g1_interfaces__msg__IKJointsComp *)allocator.allocate(sizeof(g1_interfaces__msg__IKJointsComp), allocator.state);
  if (!msg) {
    return NULL;
  }
  memset(msg, 0, sizeof(g1_interfaces__msg__IKJointsComp));
  bool success = g1_interfaces__msg__IKJointsComp__init(msg);
  if (!success) {
    allocator.deallocate(msg, allocator.state);
    return NULL;
  }
  return msg;
}

void
g1_interfaces__msg__IKJointsComp__destroy(g1_interfaces__msg__IKJointsComp * msg)
{
  rcutils_allocator_t allocator = rcutils_get_default_allocator();
  if (msg) {
    g1_interfaces__msg__IKJointsComp__fini(msg);
  }
  allocator.deallocate(msg, allocator.state);
}


bool
g1_interfaces__msg__IKJointsComp__Sequence__init(g1_interfaces__msg__IKJointsComp__Sequence * array, size_t size)
{
  if (!array) {
    return false;
  }
  rcutils_allocator_t allocator = rcutils_get_default_allocator();
  g1_interfaces__msg__IKJointsComp * data = NULL;

  if (size) {
    data = (g1_interfaces__msg__IKJointsComp *)allocator.zero_allocate(size, sizeof(g1_interfaces__msg__IKJointsComp), allocator.state);
    if (!data) {
      return false;
    }
    // initialize all array elements
    size_t i;
    for (i = 0; i < size; ++i) {
      bool success = g1_interfaces__msg__IKJointsComp__init(&data[i]);
      if (!success) {
        break;
      }
    }
    if (i < size) {
      // if initialization failed finalize the already initialized array elements
      for (; i > 0; --i) {
        g1_interfaces__msg__IKJointsComp__fini(&data[i - 1]);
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
g1_interfaces__msg__IKJointsComp__Sequence__fini(g1_interfaces__msg__IKJointsComp__Sequence * array)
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
      g1_interfaces__msg__IKJointsComp__fini(&array->data[i]);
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

g1_interfaces__msg__IKJointsComp__Sequence *
g1_interfaces__msg__IKJointsComp__Sequence__create(size_t size)
{
  rcutils_allocator_t allocator = rcutils_get_default_allocator();
  g1_interfaces__msg__IKJointsComp__Sequence * array = (g1_interfaces__msg__IKJointsComp__Sequence *)allocator.allocate(sizeof(g1_interfaces__msg__IKJointsComp__Sequence), allocator.state);
  if (!array) {
    return NULL;
  }
  bool success = g1_interfaces__msg__IKJointsComp__Sequence__init(array, size);
  if (!success) {
    allocator.deallocate(array, allocator.state);
    return NULL;
  }
  return array;
}

void
g1_interfaces__msg__IKJointsComp__Sequence__destroy(g1_interfaces__msg__IKJointsComp__Sequence * array)
{
  rcutils_allocator_t allocator = rcutils_get_default_allocator();
  if (array) {
    g1_interfaces__msg__IKJointsComp__Sequence__fini(array);
  }
  allocator.deallocate(array, allocator.state);
}

bool
g1_interfaces__msg__IKJointsComp__Sequence__are_equal(const g1_interfaces__msg__IKJointsComp__Sequence * lhs, const g1_interfaces__msg__IKJointsComp__Sequence * rhs)
{
  if (!lhs || !rhs) {
    return false;
  }
  if (lhs->size != rhs->size) {
    return false;
  }
  for (size_t i = 0; i < lhs->size; ++i) {
    if (!g1_interfaces__msg__IKJointsComp__are_equal(&(lhs->data[i]), &(rhs->data[i]))) {
      return false;
    }
  }
  return true;
}

bool
g1_interfaces__msg__IKJointsComp__Sequence__copy(
  const g1_interfaces__msg__IKJointsComp__Sequence * input,
  g1_interfaces__msg__IKJointsComp__Sequence * output)
{
  if (!input || !output) {
    return false;
  }
  if (output->capacity < input->size) {
    const size_t allocation_size =
      input->size * sizeof(g1_interfaces__msg__IKJointsComp);
    rcutils_allocator_t allocator = rcutils_get_default_allocator();
    g1_interfaces__msg__IKJointsComp * data =
      (g1_interfaces__msg__IKJointsComp *)allocator.reallocate(
      output->data, allocation_size, allocator.state);
    if (!data) {
      return false;
    }
    // If reallocation succeeded, memory may or may not have been moved
    // to fulfill the allocation request, invalidating output->data.
    output->data = data;
    for (size_t i = output->capacity; i < input->size; ++i) {
      if (!g1_interfaces__msg__IKJointsComp__init(&output->data[i])) {
        // If initialization of any new item fails, roll back
        // all previously initialized items. Existing items
        // in output are to be left unmodified.
        for (; i-- > output->capacity; ) {
          g1_interfaces__msg__IKJointsComp__fini(&output->data[i]);
        }
        return false;
      }
    }
    output->capacity = input->size;
  }
  output->size = input->size;
  for (size_t i = 0; i < input->size; ++i) {
    if (!g1_interfaces__msg__IKJointsComp__copy(
        &(input->data[i]), &(output->data[i])))
    {
      return false;
    }
  }
  return true;
}
