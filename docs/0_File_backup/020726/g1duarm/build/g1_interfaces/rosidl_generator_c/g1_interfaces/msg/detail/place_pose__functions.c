// generated from rosidl_generator_c/resource/idl__functions.c.em
// with input from g1_interfaces:msg/PlacePose.idl
// generated code does not contain a copyright notice
#include "g1_interfaces/msg/detail/place_pose__functions.h"

#include <assert.h>
#include <stdbool.h>
#include <stdlib.h>
#include <string.h>

#include "rcutils/allocator.h"


// Include directives for member types
// Member `place_pose_stamped`
#include "geometry_msgs/msg/detail/pose_stamped__functions.h"
// Member `place_comp`
#include "g1_interfaces/msg/detail/place_comp__functions.h"

bool
g1_interfaces__msg__PlacePose__init(g1_interfaces__msg__PlacePose * msg)
{
  if (!msg) {
    return false;
  }
  // place_pose_stamped
  if (!geometry_msgs__msg__PoseStamped__init(&msg->place_pose_stamped)) {
    g1_interfaces__msg__PlacePose__fini(msg);
    return false;
  }
  // place_comp
  if (!g1_interfaces__msg__PlaceCOMP__init(&msg->place_comp)) {
    g1_interfaces__msg__PlacePose__fini(msg);
    return false;
  }
  return true;
}

void
g1_interfaces__msg__PlacePose__fini(g1_interfaces__msg__PlacePose * msg)
{
  if (!msg) {
    return;
  }
  // place_pose_stamped
  geometry_msgs__msg__PoseStamped__fini(&msg->place_pose_stamped);
  // place_comp
  g1_interfaces__msg__PlaceCOMP__fini(&msg->place_comp);
}

bool
g1_interfaces__msg__PlacePose__are_equal(const g1_interfaces__msg__PlacePose * lhs, const g1_interfaces__msg__PlacePose * rhs)
{
  if (!lhs || !rhs) {
    return false;
  }
  // place_pose_stamped
  if (!geometry_msgs__msg__PoseStamped__are_equal(
      &(lhs->place_pose_stamped), &(rhs->place_pose_stamped)))
  {
    return false;
  }
  // place_comp
  if (!g1_interfaces__msg__PlaceCOMP__are_equal(
      &(lhs->place_comp), &(rhs->place_comp)))
  {
    return false;
  }
  return true;
}

bool
g1_interfaces__msg__PlacePose__copy(
  const g1_interfaces__msg__PlacePose * input,
  g1_interfaces__msg__PlacePose * output)
{
  if (!input || !output) {
    return false;
  }
  // place_pose_stamped
  if (!geometry_msgs__msg__PoseStamped__copy(
      &(input->place_pose_stamped), &(output->place_pose_stamped)))
  {
    return false;
  }
  // place_comp
  if (!g1_interfaces__msg__PlaceCOMP__copy(
      &(input->place_comp), &(output->place_comp)))
  {
    return false;
  }
  return true;
}

g1_interfaces__msg__PlacePose *
g1_interfaces__msg__PlacePose__create()
{
  rcutils_allocator_t allocator = rcutils_get_default_allocator();
  g1_interfaces__msg__PlacePose * msg = (g1_interfaces__msg__PlacePose *)allocator.allocate(sizeof(g1_interfaces__msg__PlacePose), allocator.state);
  if (!msg) {
    return NULL;
  }
  memset(msg, 0, sizeof(g1_interfaces__msg__PlacePose));
  bool success = g1_interfaces__msg__PlacePose__init(msg);
  if (!success) {
    allocator.deallocate(msg, allocator.state);
    return NULL;
  }
  return msg;
}

void
g1_interfaces__msg__PlacePose__destroy(g1_interfaces__msg__PlacePose * msg)
{
  rcutils_allocator_t allocator = rcutils_get_default_allocator();
  if (msg) {
    g1_interfaces__msg__PlacePose__fini(msg);
  }
  allocator.deallocate(msg, allocator.state);
}


bool
g1_interfaces__msg__PlacePose__Sequence__init(g1_interfaces__msg__PlacePose__Sequence * array, size_t size)
{
  if (!array) {
    return false;
  }
  rcutils_allocator_t allocator = rcutils_get_default_allocator();
  g1_interfaces__msg__PlacePose * data = NULL;

  if (size) {
    data = (g1_interfaces__msg__PlacePose *)allocator.zero_allocate(size, sizeof(g1_interfaces__msg__PlacePose), allocator.state);
    if (!data) {
      return false;
    }
    // initialize all array elements
    size_t i;
    for (i = 0; i < size; ++i) {
      bool success = g1_interfaces__msg__PlacePose__init(&data[i]);
      if (!success) {
        break;
      }
    }
    if (i < size) {
      // if initialization failed finalize the already initialized array elements
      for (; i > 0; --i) {
        g1_interfaces__msg__PlacePose__fini(&data[i - 1]);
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
g1_interfaces__msg__PlacePose__Sequence__fini(g1_interfaces__msg__PlacePose__Sequence * array)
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
      g1_interfaces__msg__PlacePose__fini(&array->data[i]);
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

g1_interfaces__msg__PlacePose__Sequence *
g1_interfaces__msg__PlacePose__Sequence__create(size_t size)
{
  rcutils_allocator_t allocator = rcutils_get_default_allocator();
  g1_interfaces__msg__PlacePose__Sequence * array = (g1_interfaces__msg__PlacePose__Sequence *)allocator.allocate(sizeof(g1_interfaces__msg__PlacePose__Sequence), allocator.state);
  if (!array) {
    return NULL;
  }
  bool success = g1_interfaces__msg__PlacePose__Sequence__init(array, size);
  if (!success) {
    allocator.deallocate(array, allocator.state);
    return NULL;
  }
  return array;
}

void
g1_interfaces__msg__PlacePose__Sequence__destroy(g1_interfaces__msg__PlacePose__Sequence * array)
{
  rcutils_allocator_t allocator = rcutils_get_default_allocator();
  if (array) {
    g1_interfaces__msg__PlacePose__Sequence__fini(array);
  }
  allocator.deallocate(array, allocator.state);
}

bool
g1_interfaces__msg__PlacePose__Sequence__are_equal(const g1_interfaces__msg__PlacePose__Sequence * lhs, const g1_interfaces__msg__PlacePose__Sequence * rhs)
{
  if (!lhs || !rhs) {
    return false;
  }
  if (lhs->size != rhs->size) {
    return false;
  }
  for (size_t i = 0; i < lhs->size; ++i) {
    if (!g1_interfaces__msg__PlacePose__are_equal(&(lhs->data[i]), &(rhs->data[i]))) {
      return false;
    }
  }
  return true;
}

bool
g1_interfaces__msg__PlacePose__Sequence__copy(
  const g1_interfaces__msg__PlacePose__Sequence * input,
  g1_interfaces__msg__PlacePose__Sequence * output)
{
  if (!input || !output) {
    return false;
  }
  if (output->capacity < input->size) {
    const size_t allocation_size =
      input->size * sizeof(g1_interfaces__msg__PlacePose);
    rcutils_allocator_t allocator = rcutils_get_default_allocator();
    g1_interfaces__msg__PlacePose * data =
      (g1_interfaces__msg__PlacePose *)allocator.reallocate(
      output->data, allocation_size, allocator.state);
    if (!data) {
      return false;
    }
    // If reallocation succeeded, memory may or may not have been moved
    // to fulfill the allocation request, invalidating output->data.
    output->data = data;
    for (size_t i = output->capacity; i < input->size; ++i) {
      if (!g1_interfaces__msg__PlacePose__init(&output->data[i])) {
        // If initialization of any new item fails, roll back
        // all previously initialized items. Existing items
        // in output are to be left unmodified.
        for (; i-- > output->capacity; ) {
          g1_interfaces__msg__PlacePose__fini(&output->data[i]);
        }
        return false;
      }
    }
    output->capacity = input->size;
  }
  output->size = input->size;
  for (size_t i = 0; i < input->size; ++i) {
    if (!g1_interfaces__msg__PlacePose__copy(
        &(input->data[i]), &(output->data[i])))
    {
      return false;
    }
  }
  return true;
}
