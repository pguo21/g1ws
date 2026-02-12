// generated from rosidl_generator_c/resource/idl__functions.c.em
// with input from g1_interfaces:msg/TrajData.idl
// generated code does not contain a copyright notice
#include "g1_interfaces/msg/detail/traj_data__functions.h"

#include <assert.h>
#include <stdbool.h>
#include <stdlib.h>
#include <string.h>

#include "rcutils/allocator.h"


// Include directives for member types
// Member `joint_names`
#include "rosidl_runtime_c/string_functions.h"
// Member `q_traj_start`
// Member `q_traj_end`
#include "rosidl_runtime_c/primitives_sequence_functions.h"
// Member `points`
#include "g1_interfaces/msg/detail/traj_point__functions.h"

bool
g1_interfaces__msg__TrajData__init(g1_interfaces__msg__TrajData * msg)
{
  if (!msg) {
    return false;
  }
  // joint_names
  if (!rosidl_runtime_c__String__Sequence__init(&msg->joint_names, 0)) {
    g1_interfaces__msg__TrajData__fini(msg);
    return false;
  }
  // q_traj_start
  if (!rosidl_runtime_c__double__Sequence__init(&msg->q_traj_start, 0)) {
    g1_interfaces__msg__TrajData__fini(msg);
    return false;
  }
  // q_traj_end
  if (!rosidl_runtime_c__double__Sequence__init(&msg->q_traj_end, 0)) {
    g1_interfaces__msg__TrajData__fini(msg);
    return false;
  }
  // points
  if (!g1_interfaces__msg__TrajPoint__Sequence__init(&msg->points, 0)) {
    g1_interfaces__msg__TrajData__fini(msg);
    return false;
  }
  return true;
}

void
g1_interfaces__msg__TrajData__fini(g1_interfaces__msg__TrajData * msg)
{
  if (!msg) {
    return;
  }
  // joint_names
  rosidl_runtime_c__String__Sequence__fini(&msg->joint_names);
  // q_traj_start
  rosidl_runtime_c__double__Sequence__fini(&msg->q_traj_start);
  // q_traj_end
  rosidl_runtime_c__double__Sequence__fini(&msg->q_traj_end);
  // points
  g1_interfaces__msg__TrajPoint__Sequence__fini(&msg->points);
}

bool
g1_interfaces__msg__TrajData__are_equal(const g1_interfaces__msg__TrajData * lhs, const g1_interfaces__msg__TrajData * rhs)
{
  if (!lhs || !rhs) {
    return false;
  }
  // joint_names
  if (!rosidl_runtime_c__String__Sequence__are_equal(
      &(lhs->joint_names), &(rhs->joint_names)))
  {
    return false;
  }
  // q_traj_start
  if (!rosidl_runtime_c__double__Sequence__are_equal(
      &(lhs->q_traj_start), &(rhs->q_traj_start)))
  {
    return false;
  }
  // q_traj_end
  if (!rosidl_runtime_c__double__Sequence__are_equal(
      &(lhs->q_traj_end), &(rhs->q_traj_end)))
  {
    return false;
  }
  // points
  if (!g1_interfaces__msg__TrajPoint__Sequence__are_equal(
      &(lhs->points), &(rhs->points)))
  {
    return false;
  }
  return true;
}

bool
g1_interfaces__msg__TrajData__copy(
  const g1_interfaces__msg__TrajData * input,
  g1_interfaces__msg__TrajData * output)
{
  if (!input || !output) {
    return false;
  }
  // joint_names
  if (!rosidl_runtime_c__String__Sequence__copy(
      &(input->joint_names), &(output->joint_names)))
  {
    return false;
  }
  // q_traj_start
  if (!rosidl_runtime_c__double__Sequence__copy(
      &(input->q_traj_start), &(output->q_traj_start)))
  {
    return false;
  }
  // q_traj_end
  if (!rosidl_runtime_c__double__Sequence__copy(
      &(input->q_traj_end), &(output->q_traj_end)))
  {
    return false;
  }
  // points
  if (!g1_interfaces__msg__TrajPoint__Sequence__copy(
      &(input->points), &(output->points)))
  {
    return false;
  }
  return true;
}

g1_interfaces__msg__TrajData *
g1_interfaces__msg__TrajData__create()
{
  rcutils_allocator_t allocator = rcutils_get_default_allocator();
  g1_interfaces__msg__TrajData * msg = (g1_interfaces__msg__TrajData *)allocator.allocate(sizeof(g1_interfaces__msg__TrajData), allocator.state);
  if (!msg) {
    return NULL;
  }
  memset(msg, 0, sizeof(g1_interfaces__msg__TrajData));
  bool success = g1_interfaces__msg__TrajData__init(msg);
  if (!success) {
    allocator.deallocate(msg, allocator.state);
    return NULL;
  }
  return msg;
}

void
g1_interfaces__msg__TrajData__destroy(g1_interfaces__msg__TrajData * msg)
{
  rcutils_allocator_t allocator = rcutils_get_default_allocator();
  if (msg) {
    g1_interfaces__msg__TrajData__fini(msg);
  }
  allocator.deallocate(msg, allocator.state);
}


bool
g1_interfaces__msg__TrajData__Sequence__init(g1_interfaces__msg__TrajData__Sequence * array, size_t size)
{
  if (!array) {
    return false;
  }
  rcutils_allocator_t allocator = rcutils_get_default_allocator();
  g1_interfaces__msg__TrajData * data = NULL;

  if (size) {
    data = (g1_interfaces__msg__TrajData *)allocator.zero_allocate(size, sizeof(g1_interfaces__msg__TrajData), allocator.state);
    if (!data) {
      return false;
    }
    // initialize all array elements
    size_t i;
    for (i = 0; i < size; ++i) {
      bool success = g1_interfaces__msg__TrajData__init(&data[i]);
      if (!success) {
        break;
      }
    }
    if (i < size) {
      // if initialization failed finalize the already initialized array elements
      for (; i > 0; --i) {
        g1_interfaces__msg__TrajData__fini(&data[i - 1]);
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
g1_interfaces__msg__TrajData__Sequence__fini(g1_interfaces__msg__TrajData__Sequence * array)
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
      g1_interfaces__msg__TrajData__fini(&array->data[i]);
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

g1_interfaces__msg__TrajData__Sequence *
g1_interfaces__msg__TrajData__Sequence__create(size_t size)
{
  rcutils_allocator_t allocator = rcutils_get_default_allocator();
  g1_interfaces__msg__TrajData__Sequence * array = (g1_interfaces__msg__TrajData__Sequence *)allocator.allocate(sizeof(g1_interfaces__msg__TrajData__Sequence), allocator.state);
  if (!array) {
    return NULL;
  }
  bool success = g1_interfaces__msg__TrajData__Sequence__init(array, size);
  if (!success) {
    allocator.deallocate(array, allocator.state);
    return NULL;
  }
  return array;
}

void
g1_interfaces__msg__TrajData__Sequence__destroy(g1_interfaces__msg__TrajData__Sequence * array)
{
  rcutils_allocator_t allocator = rcutils_get_default_allocator();
  if (array) {
    g1_interfaces__msg__TrajData__Sequence__fini(array);
  }
  allocator.deallocate(array, allocator.state);
}

bool
g1_interfaces__msg__TrajData__Sequence__are_equal(const g1_interfaces__msg__TrajData__Sequence * lhs, const g1_interfaces__msg__TrajData__Sequence * rhs)
{
  if (!lhs || !rhs) {
    return false;
  }
  if (lhs->size != rhs->size) {
    return false;
  }
  for (size_t i = 0; i < lhs->size; ++i) {
    if (!g1_interfaces__msg__TrajData__are_equal(&(lhs->data[i]), &(rhs->data[i]))) {
      return false;
    }
  }
  return true;
}

bool
g1_interfaces__msg__TrajData__Sequence__copy(
  const g1_interfaces__msg__TrajData__Sequence * input,
  g1_interfaces__msg__TrajData__Sequence * output)
{
  if (!input || !output) {
    return false;
  }
  if (output->capacity < input->size) {
    const size_t allocation_size =
      input->size * sizeof(g1_interfaces__msg__TrajData);
    rcutils_allocator_t allocator = rcutils_get_default_allocator();
    g1_interfaces__msg__TrajData * data =
      (g1_interfaces__msg__TrajData *)allocator.reallocate(
      output->data, allocation_size, allocator.state);
    if (!data) {
      return false;
    }
    // If reallocation succeeded, memory may or may not have been moved
    // to fulfill the allocation request, invalidating output->data.
    output->data = data;
    for (size_t i = output->capacity; i < input->size; ++i) {
      if (!g1_interfaces__msg__TrajData__init(&output->data[i])) {
        // If initialization of any new item fails, roll back
        // all previously initialized items. Existing items
        // in output are to be left unmodified.
        for (; i-- > output->capacity; ) {
          g1_interfaces__msg__TrajData__fini(&output->data[i]);
        }
        return false;
      }
    }
    output->capacity = input->size;
  }
  output->size = input->size;
  for (size_t i = 0; i < input->size; ++i) {
    if (!g1_interfaces__msg__TrajData__copy(
        &(input->data[i]), &(output->data[i])))
    {
      return false;
    }
  }
  return true;
}
