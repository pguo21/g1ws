// generated from rosidl_generator_c/resource/idl__functions.c.em
// with input from g1_interfaces:msg/ArmStates.idl
// generated code does not contain a copyright notice
#include "g1_interfaces/msg/detail/arm_states__functions.h"

#include <assert.h>
#include <stdbool.h>
#include <stdlib.h>
#include <string.h>

#include "rcutils/allocator.h"


// Include directives for member types
// Member `header`
#include "std_msgs/msg/detail/header__functions.h"
// Member `arm_model`
#include "rosidl_runtime_c/string_functions.h"
// Member `arm_status`
#include "g1_interfaces/msg/detail/arm_status__functions.h"

bool
g1_interfaces__msg__ArmStates__init(g1_interfaces__msg__ArmStates * msg)
{
  if (!msg) {
    return false;
  }
  // header
  if (!std_msgs__msg__Header__init(&msg->header)) {
    g1_interfaces__msg__ArmStates__fini(msg);
    return false;
  }
  // arm_model
  if (!rosidl_runtime_c__String__init(&msg->arm_model)) {
    g1_interfaces__msg__ArmStates__fini(msg);
    return false;
  }
  // arm_status
  if (!g1_interfaces__msg__ArmStatus__init(&msg->arm_status)) {
    g1_interfaces__msg__ArmStates__fini(msg);
    return false;
  }
  return true;
}

void
g1_interfaces__msg__ArmStates__fini(g1_interfaces__msg__ArmStates * msg)
{
  if (!msg) {
    return;
  }
  // header
  std_msgs__msg__Header__fini(&msg->header);
  // arm_model
  rosidl_runtime_c__String__fini(&msg->arm_model);
  // arm_status
  g1_interfaces__msg__ArmStatus__fini(&msg->arm_status);
}

bool
g1_interfaces__msg__ArmStates__are_equal(const g1_interfaces__msg__ArmStates * lhs, const g1_interfaces__msg__ArmStates * rhs)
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
  // arm_model
  if (!rosidl_runtime_c__String__are_equal(
      &(lhs->arm_model), &(rhs->arm_model)))
  {
    return false;
  }
  // arm_status
  if (!g1_interfaces__msg__ArmStatus__are_equal(
      &(lhs->arm_status), &(rhs->arm_status)))
  {
    return false;
  }
  return true;
}

bool
g1_interfaces__msg__ArmStates__copy(
  const g1_interfaces__msg__ArmStates * input,
  g1_interfaces__msg__ArmStates * output)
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
  // arm_model
  if (!rosidl_runtime_c__String__copy(
      &(input->arm_model), &(output->arm_model)))
  {
    return false;
  }
  // arm_status
  if (!g1_interfaces__msg__ArmStatus__copy(
      &(input->arm_status), &(output->arm_status)))
  {
    return false;
  }
  return true;
}

g1_interfaces__msg__ArmStates *
g1_interfaces__msg__ArmStates__create()
{
  rcutils_allocator_t allocator = rcutils_get_default_allocator();
  g1_interfaces__msg__ArmStates * msg = (g1_interfaces__msg__ArmStates *)allocator.allocate(sizeof(g1_interfaces__msg__ArmStates), allocator.state);
  if (!msg) {
    return NULL;
  }
  memset(msg, 0, sizeof(g1_interfaces__msg__ArmStates));
  bool success = g1_interfaces__msg__ArmStates__init(msg);
  if (!success) {
    allocator.deallocate(msg, allocator.state);
    return NULL;
  }
  return msg;
}

void
g1_interfaces__msg__ArmStates__destroy(g1_interfaces__msg__ArmStates * msg)
{
  rcutils_allocator_t allocator = rcutils_get_default_allocator();
  if (msg) {
    g1_interfaces__msg__ArmStates__fini(msg);
  }
  allocator.deallocate(msg, allocator.state);
}


bool
g1_interfaces__msg__ArmStates__Sequence__init(g1_interfaces__msg__ArmStates__Sequence * array, size_t size)
{
  if (!array) {
    return false;
  }
  rcutils_allocator_t allocator = rcutils_get_default_allocator();
  g1_interfaces__msg__ArmStates * data = NULL;

  if (size) {
    data = (g1_interfaces__msg__ArmStates *)allocator.zero_allocate(size, sizeof(g1_interfaces__msg__ArmStates), allocator.state);
    if (!data) {
      return false;
    }
    // initialize all array elements
    size_t i;
    for (i = 0; i < size; ++i) {
      bool success = g1_interfaces__msg__ArmStates__init(&data[i]);
      if (!success) {
        break;
      }
    }
    if (i < size) {
      // if initialization failed finalize the already initialized array elements
      for (; i > 0; --i) {
        g1_interfaces__msg__ArmStates__fini(&data[i - 1]);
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
g1_interfaces__msg__ArmStates__Sequence__fini(g1_interfaces__msg__ArmStates__Sequence * array)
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
      g1_interfaces__msg__ArmStates__fini(&array->data[i]);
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

g1_interfaces__msg__ArmStates__Sequence *
g1_interfaces__msg__ArmStates__Sequence__create(size_t size)
{
  rcutils_allocator_t allocator = rcutils_get_default_allocator();
  g1_interfaces__msg__ArmStates__Sequence * array = (g1_interfaces__msg__ArmStates__Sequence *)allocator.allocate(sizeof(g1_interfaces__msg__ArmStates__Sequence), allocator.state);
  if (!array) {
    return NULL;
  }
  bool success = g1_interfaces__msg__ArmStates__Sequence__init(array, size);
  if (!success) {
    allocator.deallocate(array, allocator.state);
    return NULL;
  }
  return array;
}

void
g1_interfaces__msg__ArmStates__Sequence__destroy(g1_interfaces__msg__ArmStates__Sequence * array)
{
  rcutils_allocator_t allocator = rcutils_get_default_allocator();
  if (array) {
    g1_interfaces__msg__ArmStates__Sequence__fini(array);
  }
  allocator.deallocate(array, allocator.state);
}

bool
g1_interfaces__msg__ArmStates__Sequence__are_equal(const g1_interfaces__msg__ArmStates__Sequence * lhs, const g1_interfaces__msg__ArmStates__Sequence * rhs)
{
  if (!lhs || !rhs) {
    return false;
  }
  if (lhs->size != rhs->size) {
    return false;
  }
  for (size_t i = 0; i < lhs->size; ++i) {
    if (!g1_interfaces__msg__ArmStates__are_equal(&(lhs->data[i]), &(rhs->data[i]))) {
      return false;
    }
  }
  return true;
}

bool
g1_interfaces__msg__ArmStates__Sequence__copy(
  const g1_interfaces__msg__ArmStates__Sequence * input,
  g1_interfaces__msg__ArmStates__Sequence * output)
{
  if (!input || !output) {
    return false;
  }
  if (output->capacity < input->size) {
    const size_t allocation_size =
      input->size * sizeof(g1_interfaces__msg__ArmStates);
    rcutils_allocator_t allocator = rcutils_get_default_allocator();
    g1_interfaces__msg__ArmStates * data =
      (g1_interfaces__msg__ArmStates *)allocator.reallocate(
      output->data, allocation_size, allocator.state);
    if (!data) {
      return false;
    }
    // If reallocation succeeded, memory may or may not have been moved
    // to fulfill the allocation request, invalidating output->data.
    output->data = data;
    for (size_t i = output->capacity; i < input->size; ++i) {
      if (!g1_interfaces__msg__ArmStates__init(&output->data[i])) {
        // If initialization of any new item fails, roll back
        // all previously initialized items. Existing items
        // in output are to be left unmodified.
        for (; i-- > output->capacity; ) {
          g1_interfaces__msg__ArmStates__fini(&output->data[i]);
        }
        return false;
      }
    }
    output->capacity = input->size;
  }
  output->size = input->size;
  for (size_t i = 0; i < input->size; ++i) {
    if (!g1_interfaces__msg__ArmStates__copy(
        &(input->data[i]), &(output->data[i])))
    {
      return false;
    }
  }
  return true;
}
