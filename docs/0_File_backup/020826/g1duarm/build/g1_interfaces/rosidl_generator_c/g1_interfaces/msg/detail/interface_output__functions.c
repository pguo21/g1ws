// generated from rosidl_generator_c/resource/idl__functions.c.em
// with input from g1_interfaces:msg/InterfaceOutput.idl
// generated code does not contain a copyright notice
#include "g1_interfaces/msg/detail/interface_output__functions.h"

#include <assert.h>
#include <stdbool.h>
#include <stdlib.h>
#include <string.h>

#include "rcutils/allocator.h"


// Include directives for member types
// Member `header`
#include "std_msgs/msg/detail/header__functions.h"
// Member `task_type`
// Member `arm_num`
#include "rosidl_runtime_c/string_functions.h"
// Member `grasp_targets`
#include "g1_interfaces/msg/detail/grasp_target__functions.h"
// Member `place_targets`
#include "g1_interfaces/msg/detail/place_target__functions.h"

bool
g1_interfaces__msg__InterfaceOutput__init(g1_interfaces__msg__InterfaceOutput * msg)
{
  if (!msg) {
    return false;
  }
  // header
  if (!std_msgs__msg__Header__init(&msg->header)) {
    g1_interfaces__msg__InterfaceOutput__fini(msg);
    return false;
  }
  // scene_id
  // task_type
  if (!rosidl_runtime_c__String__init(&msg->task_type)) {
    g1_interfaces__msg__InterfaceOutput__fini(msg);
    return false;
  }
  // arm_num
  if (!rosidl_runtime_c__String__init(&msg->arm_num)) {
    g1_interfaces__msg__InterfaceOutput__fini(msg);
    return false;
  }
  // grasp_targets
  if (!g1_interfaces__msg__GraspTarget__Sequence__init(&msg->grasp_targets, 0)) {
    g1_interfaces__msg__InterfaceOutput__fini(msg);
    return false;
  }
  // place_targets
  if (!g1_interfaces__msg__PlaceTarget__Sequence__init(&msg->place_targets, 0)) {
    g1_interfaces__msg__InterfaceOutput__fini(msg);
    return false;
  }
  return true;
}

void
g1_interfaces__msg__InterfaceOutput__fini(g1_interfaces__msg__InterfaceOutput * msg)
{
  if (!msg) {
    return;
  }
  // header
  std_msgs__msg__Header__fini(&msg->header);
  // scene_id
  // task_type
  rosidl_runtime_c__String__fini(&msg->task_type);
  // arm_num
  rosidl_runtime_c__String__fini(&msg->arm_num);
  // grasp_targets
  g1_interfaces__msg__GraspTarget__Sequence__fini(&msg->grasp_targets);
  // place_targets
  g1_interfaces__msg__PlaceTarget__Sequence__fini(&msg->place_targets);
}

bool
g1_interfaces__msg__InterfaceOutput__are_equal(const g1_interfaces__msg__InterfaceOutput * lhs, const g1_interfaces__msg__InterfaceOutput * rhs)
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
  // scene_id
  if (lhs->scene_id != rhs->scene_id) {
    return false;
  }
  // task_type
  if (!rosidl_runtime_c__String__are_equal(
      &(lhs->task_type), &(rhs->task_type)))
  {
    return false;
  }
  // arm_num
  if (!rosidl_runtime_c__String__are_equal(
      &(lhs->arm_num), &(rhs->arm_num)))
  {
    return false;
  }
  // grasp_targets
  if (!g1_interfaces__msg__GraspTarget__Sequence__are_equal(
      &(lhs->grasp_targets), &(rhs->grasp_targets)))
  {
    return false;
  }
  // place_targets
  if (!g1_interfaces__msg__PlaceTarget__Sequence__are_equal(
      &(lhs->place_targets), &(rhs->place_targets)))
  {
    return false;
  }
  return true;
}

bool
g1_interfaces__msg__InterfaceOutput__copy(
  const g1_interfaces__msg__InterfaceOutput * input,
  g1_interfaces__msg__InterfaceOutput * output)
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
  // scene_id
  output->scene_id = input->scene_id;
  // task_type
  if (!rosidl_runtime_c__String__copy(
      &(input->task_type), &(output->task_type)))
  {
    return false;
  }
  // arm_num
  if (!rosidl_runtime_c__String__copy(
      &(input->arm_num), &(output->arm_num)))
  {
    return false;
  }
  // grasp_targets
  if (!g1_interfaces__msg__GraspTarget__Sequence__copy(
      &(input->grasp_targets), &(output->grasp_targets)))
  {
    return false;
  }
  // place_targets
  if (!g1_interfaces__msg__PlaceTarget__Sequence__copy(
      &(input->place_targets), &(output->place_targets)))
  {
    return false;
  }
  return true;
}

g1_interfaces__msg__InterfaceOutput *
g1_interfaces__msg__InterfaceOutput__create()
{
  rcutils_allocator_t allocator = rcutils_get_default_allocator();
  g1_interfaces__msg__InterfaceOutput * msg = (g1_interfaces__msg__InterfaceOutput *)allocator.allocate(sizeof(g1_interfaces__msg__InterfaceOutput), allocator.state);
  if (!msg) {
    return NULL;
  }
  memset(msg, 0, sizeof(g1_interfaces__msg__InterfaceOutput));
  bool success = g1_interfaces__msg__InterfaceOutput__init(msg);
  if (!success) {
    allocator.deallocate(msg, allocator.state);
    return NULL;
  }
  return msg;
}

void
g1_interfaces__msg__InterfaceOutput__destroy(g1_interfaces__msg__InterfaceOutput * msg)
{
  rcutils_allocator_t allocator = rcutils_get_default_allocator();
  if (msg) {
    g1_interfaces__msg__InterfaceOutput__fini(msg);
  }
  allocator.deallocate(msg, allocator.state);
}


bool
g1_interfaces__msg__InterfaceOutput__Sequence__init(g1_interfaces__msg__InterfaceOutput__Sequence * array, size_t size)
{
  if (!array) {
    return false;
  }
  rcutils_allocator_t allocator = rcutils_get_default_allocator();
  g1_interfaces__msg__InterfaceOutput * data = NULL;

  if (size) {
    data = (g1_interfaces__msg__InterfaceOutput *)allocator.zero_allocate(size, sizeof(g1_interfaces__msg__InterfaceOutput), allocator.state);
    if (!data) {
      return false;
    }
    // initialize all array elements
    size_t i;
    for (i = 0; i < size; ++i) {
      bool success = g1_interfaces__msg__InterfaceOutput__init(&data[i]);
      if (!success) {
        break;
      }
    }
    if (i < size) {
      // if initialization failed finalize the already initialized array elements
      for (; i > 0; --i) {
        g1_interfaces__msg__InterfaceOutput__fini(&data[i - 1]);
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
g1_interfaces__msg__InterfaceOutput__Sequence__fini(g1_interfaces__msg__InterfaceOutput__Sequence * array)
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
      g1_interfaces__msg__InterfaceOutput__fini(&array->data[i]);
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

g1_interfaces__msg__InterfaceOutput__Sequence *
g1_interfaces__msg__InterfaceOutput__Sequence__create(size_t size)
{
  rcutils_allocator_t allocator = rcutils_get_default_allocator();
  g1_interfaces__msg__InterfaceOutput__Sequence * array = (g1_interfaces__msg__InterfaceOutput__Sequence *)allocator.allocate(sizeof(g1_interfaces__msg__InterfaceOutput__Sequence), allocator.state);
  if (!array) {
    return NULL;
  }
  bool success = g1_interfaces__msg__InterfaceOutput__Sequence__init(array, size);
  if (!success) {
    allocator.deallocate(array, allocator.state);
    return NULL;
  }
  return array;
}

void
g1_interfaces__msg__InterfaceOutput__Sequence__destroy(g1_interfaces__msg__InterfaceOutput__Sequence * array)
{
  rcutils_allocator_t allocator = rcutils_get_default_allocator();
  if (array) {
    g1_interfaces__msg__InterfaceOutput__Sequence__fini(array);
  }
  allocator.deallocate(array, allocator.state);
}

bool
g1_interfaces__msg__InterfaceOutput__Sequence__are_equal(const g1_interfaces__msg__InterfaceOutput__Sequence * lhs, const g1_interfaces__msg__InterfaceOutput__Sequence * rhs)
{
  if (!lhs || !rhs) {
    return false;
  }
  if (lhs->size != rhs->size) {
    return false;
  }
  for (size_t i = 0; i < lhs->size; ++i) {
    if (!g1_interfaces__msg__InterfaceOutput__are_equal(&(lhs->data[i]), &(rhs->data[i]))) {
      return false;
    }
  }
  return true;
}

bool
g1_interfaces__msg__InterfaceOutput__Sequence__copy(
  const g1_interfaces__msg__InterfaceOutput__Sequence * input,
  g1_interfaces__msg__InterfaceOutput__Sequence * output)
{
  if (!input || !output) {
    return false;
  }
  if (output->capacity < input->size) {
    const size_t allocation_size =
      input->size * sizeof(g1_interfaces__msg__InterfaceOutput);
    rcutils_allocator_t allocator = rcutils_get_default_allocator();
    g1_interfaces__msg__InterfaceOutput * data =
      (g1_interfaces__msg__InterfaceOutput *)allocator.reallocate(
      output->data, allocation_size, allocator.state);
    if (!data) {
      return false;
    }
    // If reallocation succeeded, memory may or may not have been moved
    // to fulfill the allocation request, invalidating output->data.
    output->data = data;
    for (size_t i = output->capacity; i < input->size; ++i) {
      if (!g1_interfaces__msg__InterfaceOutput__init(&output->data[i])) {
        // If initialization of any new item fails, roll back
        // all previously initialized items. Existing items
        // in output are to be left unmodified.
        for (; i-- > output->capacity; ) {
          g1_interfaces__msg__InterfaceOutput__fini(&output->data[i]);
        }
        return false;
      }
    }
    output->capacity = input->size;
  }
  output->size = input->size;
  for (size_t i = 0; i < input->size; ++i) {
    if (!g1_interfaces__msg__InterfaceOutput__copy(
        &(input->data[i]), &(output->data[i])))
    {
      return false;
    }
  }
  return true;
}
