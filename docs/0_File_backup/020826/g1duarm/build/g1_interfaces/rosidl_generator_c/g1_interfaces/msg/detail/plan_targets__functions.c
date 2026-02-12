// generated from rosidl_generator_c/resource/idl__functions.c.em
// with input from g1_interfaces:msg/PlanTargets.idl
// generated code does not contain a copyright notice
#include "g1_interfaces/msg/detail/plan_targets__functions.h"

#include <assert.h>
#include <stdbool.h>
#include <stdlib.h>
#include <string.h>

#include "rcutils/allocator.h"


// Include directives for member types
// Member `action_type`
// Member `arm`
#include "rosidl_runtime_c/string_functions.h"
// Member `action_comp`
#include "g1_interfaces/msg/detail/action_comp__functions.h"
// Member `targets`
#include "g1_interfaces/msg/detail/plan_target__functions.h"

bool
g1_interfaces__msg__PlanTargets__init(g1_interfaces__msg__PlanTargets * msg)
{
  if (!msg) {
    return false;
  }
  // action_type
  if (!rosidl_runtime_c__String__init(&msg->action_type)) {
    g1_interfaces__msg__PlanTargets__fini(msg);
    return false;
  }
  // arm
  if (!rosidl_runtime_c__String__init(&msg->arm)) {
    g1_interfaces__msg__PlanTargets__fini(msg);
    return false;
  }
  // action_comp
  if (!g1_interfaces__msg__ActionComp__init(&msg->action_comp)) {
    g1_interfaces__msg__PlanTargets__fini(msg);
    return false;
  }
  // targets
  if (!g1_interfaces__msg__PlanTarget__Sequence__init(&msg->targets, 0)) {
    g1_interfaces__msg__PlanTargets__fini(msg);
    return false;
  }
  return true;
}

void
g1_interfaces__msg__PlanTargets__fini(g1_interfaces__msg__PlanTargets * msg)
{
  if (!msg) {
    return;
  }
  // action_type
  rosidl_runtime_c__String__fini(&msg->action_type);
  // arm
  rosidl_runtime_c__String__fini(&msg->arm);
  // action_comp
  g1_interfaces__msg__ActionComp__fini(&msg->action_comp);
  // targets
  g1_interfaces__msg__PlanTarget__Sequence__fini(&msg->targets);
}

bool
g1_interfaces__msg__PlanTargets__are_equal(const g1_interfaces__msg__PlanTargets * lhs, const g1_interfaces__msg__PlanTargets * rhs)
{
  if (!lhs || !rhs) {
    return false;
  }
  // action_type
  if (!rosidl_runtime_c__String__are_equal(
      &(lhs->action_type), &(rhs->action_type)))
  {
    return false;
  }
  // arm
  if (!rosidl_runtime_c__String__are_equal(
      &(lhs->arm), &(rhs->arm)))
  {
    return false;
  }
  // action_comp
  if (!g1_interfaces__msg__ActionComp__are_equal(
      &(lhs->action_comp), &(rhs->action_comp)))
  {
    return false;
  }
  // targets
  if (!g1_interfaces__msg__PlanTarget__Sequence__are_equal(
      &(lhs->targets), &(rhs->targets)))
  {
    return false;
  }
  return true;
}

bool
g1_interfaces__msg__PlanTargets__copy(
  const g1_interfaces__msg__PlanTargets * input,
  g1_interfaces__msg__PlanTargets * output)
{
  if (!input || !output) {
    return false;
  }
  // action_type
  if (!rosidl_runtime_c__String__copy(
      &(input->action_type), &(output->action_type)))
  {
    return false;
  }
  // arm
  if (!rosidl_runtime_c__String__copy(
      &(input->arm), &(output->arm)))
  {
    return false;
  }
  // action_comp
  if (!g1_interfaces__msg__ActionComp__copy(
      &(input->action_comp), &(output->action_comp)))
  {
    return false;
  }
  // targets
  if (!g1_interfaces__msg__PlanTarget__Sequence__copy(
      &(input->targets), &(output->targets)))
  {
    return false;
  }
  return true;
}

g1_interfaces__msg__PlanTargets *
g1_interfaces__msg__PlanTargets__create()
{
  rcutils_allocator_t allocator = rcutils_get_default_allocator();
  g1_interfaces__msg__PlanTargets * msg = (g1_interfaces__msg__PlanTargets *)allocator.allocate(sizeof(g1_interfaces__msg__PlanTargets), allocator.state);
  if (!msg) {
    return NULL;
  }
  memset(msg, 0, sizeof(g1_interfaces__msg__PlanTargets));
  bool success = g1_interfaces__msg__PlanTargets__init(msg);
  if (!success) {
    allocator.deallocate(msg, allocator.state);
    return NULL;
  }
  return msg;
}

void
g1_interfaces__msg__PlanTargets__destroy(g1_interfaces__msg__PlanTargets * msg)
{
  rcutils_allocator_t allocator = rcutils_get_default_allocator();
  if (msg) {
    g1_interfaces__msg__PlanTargets__fini(msg);
  }
  allocator.deallocate(msg, allocator.state);
}


bool
g1_interfaces__msg__PlanTargets__Sequence__init(g1_interfaces__msg__PlanTargets__Sequence * array, size_t size)
{
  if (!array) {
    return false;
  }
  rcutils_allocator_t allocator = rcutils_get_default_allocator();
  g1_interfaces__msg__PlanTargets * data = NULL;

  if (size) {
    data = (g1_interfaces__msg__PlanTargets *)allocator.zero_allocate(size, sizeof(g1_interfaces__msg__PlanTargets), allocator.state);
    if (!data) {
      return false;
    }
    // initialize all array elements
    size_t i;
    for (i = 0; i < size; ++i) {
      bool success = g1_interfaces__msg__PlanTargets__init(&data[i]);
      if (!success) {
        break;
      }
    }
    if (i < size) {
      // if initialization failed finalize the already initialized array elements
      for (; i > 0; --i) {
        g1_interfaces__msg__PlanTargets__fini(&data[i - 1]);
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
g1_interfaces__msg__PlanTargets__Sequence__fini(g1_interfaces__msg__PlanTargets__Sequence * array)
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
      g1_interfaces__msg__PlanTargets__fini(&array->data[i]);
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

g1_interfaces__msg__PlanTargets__Sequence *
g1_interfaces__msg__PlanTargets__Sequence__create(size_t size)
{
  rcutils_allocator_t allocator = rcutils_get_default_allocator();
  g1_interfaces__msg__PlanTargets__Sequence * array = (g1_interfaces__msg__PlanTargets__Sequence *)allocator.allocate(sizeof(g1_interfaces__msg__PlanTargets__Sequence), allocator.state);
  if (!array) {
    return NULL;
  }
  bool success = g1_interfaces__msg__PlanTargets__Sequence__init(array, size);
  if (!success) {
    allocator.deallocate(array, allocator.state);
    return NULL;
  }
  return array;
}

void
g1_interfaces__msg__PlanTargets__Sequence__destroy(g1_interfaces__msg__PlanTargets__Sequence * array)
{
  rcutils_allocator_t allocator = rcutils_get_default_allocator();
  if (array) {
    g1_interfaces__msg__PlanTargets__Sequence__fini(array);
  }
  allocator.deallocate(array, allocator.state);
}

bool
g1_interfaces__msg__PlanTargets__Sequence__are_equal(const g1_interfaces__msg__PlanTargets__Sequence * lhs, const g1_interfaces__msg__PlanTargets__Sequence * rhs)
{
  if (!lhs || !rhs) {
    return false;
  }
  if (lhs->size != rhs->size) {
    return false;
  }
  for (size_t i = 0; i < lhs->size; ++i) {
    if (!g1_interfaces__msg__PlanTargets__are_equal(&(lhs->data[i]), &(rhs->data[i]))) {
      return false;
    }
  }
  return true;
}

bool
g1_interfaces__msg__PlanTargets__Sequence__copy(
  const g1_interfaces__msg__PlanTargets__Sequence * input,
  g1_interfaces__msg__PlanTargets__Sequence * output)
{
  if (!input || !output) {
    return false;
  }
  if (output->capacity < input->size) {
    const size_t allocation_size =
      input->size * sizeof(g1_interfaces__msg__PlanTargets);
    rcutils_allocator_t allocator = rcutils_get_default_allocator();
    g1_interfaces__msg__PlanTargets * data =
      (g1_interfaces__msg__PlanTargets *)allocator.reallocate(
      output->data, allocation_size, allocator.state);
    if (!data) {
      return false;
    }
    // If reallocation succeeded, memory may or may not have been moved
    // to fulfill the allocation request, invalidating output->data.
    output->data = data;
    for (size_t i = output->capacity; i < input->size; ++i) {
      if (!g1_interfaces__msg__PlanTargets__init(&output->data[i])) {
        // If initialization of any new item fails, roll back
        // all previously initialized items. Existing items
        // in output are to be left unmodified.
        for (; i-- > output->capacity; ) {
          g1_interfaces__msg__PlanTargets__fini(&output->data[i]);
        }
        return false;
      }
    }
    output->capacity = input->size;
  }
  output->size = input->size;
  for (size_t i = 0; i < input->size; ++i) {
    if (!g1_interfaces__msg__PlanTargets__copy(
        &(input->data[i]), &(output->data[i])))
    {
      return false;
    }
  }
  return true;
}
