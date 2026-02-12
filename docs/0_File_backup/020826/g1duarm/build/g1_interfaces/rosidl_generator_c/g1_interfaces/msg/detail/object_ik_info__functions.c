// generated from rosidl_generator_c/resource/idl__functions.c.em
// with input from g1_interfaces:msg/ObjectIKInfo.idl
// generated code does not contain a copyright notice
#include "g1_interfaces/msg/detail/object_ik_info__functions.h"

#include <assert.h>
#include <stdbool.h>
#include <stdlib.h>
#include <string.h>

#include "rcutils/allocator.h"


// Include directives for member types
// Member `object_info`
#include "g1_interfaces/msg/detail/object_info__functions.h"
// Member `action_info`
#include "g1_interfaces/msg/detail/action_info__functions.h"
// Member `action_comp`
#include "g1_interfaces/msg/detail/action_comp__functions.h"

bool
g1_interfaces__msg__ObjectIKInfo__init(g1_interfaces__msg__ObjectIKInfo * msg)
{
  if (!msg) {
    return false;
  }
  // object_info
  if (!g1_interfaces__msg__ObjectInfo__init(&msg->object_info)) {
    g1_interfaces__msg__ObjectIKInfo__fini(msg);
    return false;
  }
  // action_info
  if (!g1_interfaces__msg__ActionInfo__init(&msg->action_info)) {
    g1_interfaces__msg__ObjectIKInfo__fini(msg);
    return false;
  }
  // action_comp
  if (!g1_interfaces__msg__ActionComp__init(&msg->action_comp)) {
    g1_interfaces__msg__ObjectIKInfo__fini(msg);
    return false;
  }
  // q_sol_id
  // cost_total
  return true;
}

void
g1_interfaces__msg__ObjectIKInfo__fini(g1_interfaces__msg__ObjectIKInfo * msg)
{
  if (!msg) {
    return;
  }
  // object_info
  g1_interfaces__msg__ObjectInfo__fini(&msg->object_info);
  // action_info
  g1_interfaces__msg__ActionInfo__fini(&msg->action_info);
  // action_comp
  g1_interfaces__msg__ActionComp__fini(&msg->action_comp);
  // q_sol_id
  // cost_total
}

bool
g1_interfaces__msg__ObjectIKInfo__are_equal(const g1_interfaces__msg__ObjectIKInfo * lhs, const g1_interfaces__msg__ObjectIKInfo * rhs)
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
  // action_info
  if (!g1_interfaces__msg__ActionInfo__are_equal(
      &(lhs->action_info), &(rhs->action_info)))
  {
    return false;
  }
  // action_comp
  if (!g1_interfaces__msg__ActionComp__are_equal(
      &(lhs->action_comp), &(rhs->action_comp)))
  {
    return false;
  }
  // q_sol_id
  if (lhs->q_sol_id != rhs->q_sol_id) {
    return false;
  }
  // cost_total
  if (lhs->cost_total != rhs->cost_total) {
    return false;
  }
  return true;
}

bool
g1_interfaces__msg__ObjectIKInfo__copy(
  const g1_interfaces__msg__ObjectIKInfo * input,
  g1_interfaces__msg__ObjectIKInfo * output)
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
  // action_info
  if (!g1_interfaces__msg__ActionInfo__copy(
      &(input->action_info), &(output->action_info)))
  {
    return false;
  }
  // action_comp
  if (!g1_interfaces__msg__ActionComp__copy(
      &(input->action_comp), &(output->action_comp)))
  {
    return false;
  }
  // q_sol_id
  output->q_sol_id = input->q_sol_id;
  // cost_total
  output->cost_total = input->cost_total;
  return true;
}

g1_interfaces__msg__ObjectIKInfo *
g1_interfaces__msg__ObjectIKInfo__create()
{
  rcutils_allocator_t allocator = rcutils_get_default_allocator();
  g1_interfaces__msg__ObjectIKInfo * msg = (g1_interfaces__msg__ObjectIKInfo *)allocator.allocate(sizeof(g1_interfaces__msg__ObjectIKInfo), allocator.state);
  if (!msg) {
    return NULL;
  }
  memset(msg, 0, sizeof(g1_interfaces__msg__ObjectIKInfo));
  bool success = g1_interfaces__msg__ObjectIKInfo__init(msg);
  if (!success) {
    allocator.deallocate(msg, allocator.state);
    return NULL;
  }
  return msg;
}

void
g1_interfaces__msg__ObjectIKInfo__destroy(g1_interfaces__msg__ObjectIKInfo * msg)
{
  rcutils_allocator_t allocator = rcutils_get_default_allocator();
  if (msg) {
    g1_interfaces__msg__ObjectIKInfo__fini(msg);
  }
  allocator.deallocate(msg, allocator.state);
}


bool
g1_interfaces__msg__ObjectIKInfo__Sequence__init(g1_interfaces__msg__ObjectIKInfo__Sequence * array, size_t size)
{
  if (!array) {
    return false;
  }
  rcutils_allocator_t allocator = rcutils_get_default_allocator();
  g1_interfaces__msg__ObjectIKInfo * data = NULL;

  if (size) {
    data = (g1_interfaces__msg__ObjectIKInfo *)allocator.zero_allocate(size, sizeof(g1_interfaces__msg__ObjectIKInfo), allocator.state);
    if (!data) {
      return false;
    }
    // initialize all array elements
    size_t i;
    for (i = 0; i < size; ++i) {
      bool success = g1_interfaces__msg__ObjectIKInfo__init(&data[i]);
      if (!success) {
        break;
      }
    }
    if (i < size) {
      // if initialization failed finalize the already initialized array elements
      for (; i > 0; --i) {
        g1_interfaces__msg__ObjectIKInfo__fini(&data[i - 1]);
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
g1_interfaces__msg__ObjectIKInfo__Sequence__fini(g1_interfaces__msg__ObjectIKInfo__Sequence * array)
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
      g1_interfaces__msg__ObjectIKInfo__fini(&array->data[i]);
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

g1_interfaces__msg__ObjectIKInfo__Sequence *
g1_interfaces__msg__ObjectIKInfo__Sequence__create(size_t size)
{
  rcutils_allocator_t allocator = rcutils_get_default_allocator();
  g1_interfaces__msg__ObjectIKInfo__Sequence * array = (g1_interfaces__msg__ObjectIKInfo__Sequence *)allocator.allocate(sizeof(g1_interfaces__msg__ObjectIKInfo__Sequence), allocator.state);
  if (!array) {
    return NULL;
  }
  bool success = g1_interfaces__msg__ObjectIKInfo__Sequence__init(array, size);
  if (!success) {
    allocator.deallocate(array, allocator.state);
    return NULL;
  }
  return array;
}

void
g1_interfaces__msg__ObjectIKInfo__Sequence__destroy(g1_interfaces__msg__ObjectIKInfo__Sequence * array)
{
  rcutils_allocator_t allocator = rcutils_get_default_allocator();
  if (array) {
    g1_interfaces__msg__ObjectIKInfo__Sequence__fini(array);
  }
  allocator.deallocate(array, allocator.state);
}

bool
g1_interfaces__msg__ObjectIKInfo__Sequence__are_equal(const g1_interfaces__msg__ObjectIKInfo__Sequence * lhs, const g1_interfaces__msg__ObjectIKInfo__Sequence * rhs)
{
  if (!lhs || !rhs) {
    return false;
  }
  if (lhs->size != rhs->size) {
    return false;
  }
  for (size_t i = 0; i < lhs->size; ++i) {
    if (!g1_interfaces__msg__ObjectIKInfo__are_equal(&(lhs->data[i]), &(rhs->data[i]))) {
      return false;
    }
  }
  return true;
}

bool
g1_interfaces__msg__ObjectIKInfo__Sequence__copy(
  const g1_interfaces__msg__ObjectIKInfo__Sequence * input,
  g1_interfaces__msg__ObjectIKInfo__Sequence * output)
{
  if (!input || !output) {
    return false;
  }
  if (output->capacity < input->size) {
    const size_t allocation_size =
      input->size * sizeof(g1_interfaces__msg__ObjectIKInfo);
    rcutils_allocator_t allocator = rcutils_get_default_allocator();
    g1_interfaces__msg__ObjectIKInfo * data =
      (g1_interfaces__msg__ObjectIKInfo *)allocator.reallocate(
      output->data, allocation_size, allocator.state);
    if (!data) {
      return false;
    }
    // If reallocation succeeded, memory may or may not have been moved
    // to fulfill the allocation request, invalidating output->data.
    output->data = data;
    for (size_t i = output->capacity; i < input->size; ++i) {
      if (!g1_interfaces__msg__ObjectIKInfo__init(&output->data[i])) {
        // If initialization of any new item fails, roll back
        // all previously initialized items. Existing items
        // in output are to be left unmodified.
        for (; i-- > output->capacity; ) {
          g1_interfaces__msg__ObjectIKInfo__fini(&output->data[i]);
        }
        return false;
      }
    }
    output->capacity = input->size;
  }
  output->size = input->size;
  for (size_t i = 0; i < input->size; ++i) {
    if (!g1_interfaces__msg__ObjectIKInfo__copy(
        &(input->data[i]), &(output->data[i])))
    {
      return false;
    }
  }
  return true;
}
