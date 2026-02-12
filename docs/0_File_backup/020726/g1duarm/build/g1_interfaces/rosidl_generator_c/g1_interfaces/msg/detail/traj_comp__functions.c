// generated from rosidl_generator_c/resource/idl__functions.c.em
// with input from g1_interfaces:msg/TrajComp.idl
// generated code does not contain a copyright notice
#include "g1_interfaces/msg/detail/traj_comp__functions.h"

#include <assert.h>
#include <stdbool.h>
#include <stdlib.h>
#include <string.h>

#include "rcutils/allocator.h"


// Include directives for member types
// Member `traj_planner`
// Member `planning_stage`
// Member `segment_name`
#include "rosidl_runtime_c/string_functions.h"
// Member `traj_segment`
#include "g1_interfaces/msg/detail/traj_segment__functions.h"

bool
g1_interfaces__msg__TrajComp__init(g1_interfaces__msg__TrajComp * msg)
{
  if (!msg) {
    return false;
  }
  // traj_planner
  if (!rosidl_runtime_c__String__init(&msg->traj_planner)) {
    g1_interfaces__msg__TrajComp__fini(msg);
    return false;
  }
  // plan_time
  // traj_distance
  // traj_duration
  // max_velocity
  // avg_velocity
  // max_acceleration
  // avg_acceleration
  // num_points
  // planning_stage
  if (!rosidl_runtime_c__String__init(&msg->planning_stage)) {
    g1_interfaces__msg__TrajComp__fini(msg);
    return false;
  }
  // segment_name
  if (!rosidl_runtime_c__String__init(&msg->segment_name)) {
    g1_interfaces__msg__TrajComp__fini(msg);
    return false;
  }
  // is_stored
  // traj_segment
  if (!g1_interfaces__msg__TrajSegment__init(&msg->traj_segment)) {
    g1_interfaces__msg__TrajComp__fini(msg);
    return false;
  }
  return true;
}

void
g1_interfaces__msg__TrajComp__fini(g1_interfaces__msg__TrajComp * msg)
{
  if (!msg) {
    return;
  }
  // traj_planner
  rosidl_runtime_c__String__fini(&msg->traj_planner);
  // plan_time
  // traj_distance
  // traj_duration
  // max_velocity
  // avg_velocity
  // max_acceleration
  // avg_acceleration
  // num_points
  // planning_stage
  rosidl_runtime_c__String__fini(&msg->planning_stage);
  // segment_name
  rosidl_runtime_c__String__fini(&msg->segment_name);
  // is_stored
  // traj_segment
  g1_interfaces__msg__TrajSegment__fini(&msg->traj_segment);
}

bool
g1_interfaces__msg__TrajComp__are_equal(const g1_interfaces__msg__TrajComp * lhs, const g1_interfaces__msg__TrajComp * rhs)
{
  if (!lhs || !rhs) {
    return false;
  }
  // traj_planner
  if (!rosidl_runtime_c__String__are_equal(
      &(lhs->traj_planner), &(rhs->traj_planner)))
  {
    return false;
  }
  // plan_time
  if (lhs->plan_time != rhs->plan_time) {
    return false;
  }
  // traj_distance
  if (lhs->traj_distance != rhs->traj_distance) {
    return false;
  }
  // traj_duration
  if (lhs->traj_duration != rhs->traj_duration) {
    return false;
  }
  // max_velocity
  if (lhs->max_velocity != rhs->max_velocity) {
    return false;
  }
  // avg_velocity
  if (lhs->avg_velocity != rhs->avg_velocity) {
    return false;
  }
  // max_acceleration
  if (lhs->max_acceleration != rhs->max_acceleration) {
    return false;
  }
  // avg_acceleration
  if (lhs->avg_acceleration != rhs->avg_acceleration) {
    return false;
  }
  // num_points
  if (lhs->num_points != rhs->num_points) {
    return false;
  }
  // planning_stage
  if (!rosidl_runtime_c__String__are_equal(
      &(lhs->planning_stage), &(rhs->planning_stage)))
  {
    return false;
  }
  // segment_name
  if (!rosidl_runtime_c__String__are_equal(
      &(lhs->segment_name), &(rhs->segment_name)))
  {
    return false;
  }
  // is_stored
  if (lhs->is_stored != rhs->is_stored) {
    return false;
  }
  // traj_segment
  if (!g1_interfaces__msg__TrajSegment__are_equal(
      &(lhs->traj_segment), &(rhs->traj_segment)))
  {
    return false;
  }
  return true;
}

bool
g1_interfaces__msg__TrajComp__copy(
  const g1_interfaces__msg__TrajComp * input,
  g1_interfaces__msg__TrajComp * output)
{
  if (!input || !output) {
    return false;
  }
  // traj_planner
  if (!rosidl_runtime_c__String__copy(
      &(input->traj_planner), &(output->traj_planner)))
  {
    return false;
  }
  // plan_time
  output->plan_time = input->plan_time;
  // traj_distance
  output->traj_distance = input->traj_distance;
  // traj_duration
  output->traj_duration = input->traj_duration;
  // max_velocity
  output->max_velocity = input->max_velocity;
  // avg_velocity
  output->avg_velocity = input->avg_velocity;
  // max_acceleration
  output->max_acceleration = input->max_acceleration;
  // avg_acceleration
  output->avg_acceleration = input->avg_acceleration;
  // num_points
  output->num_points = input->num_points;
  // planning_stage
  if (!rosidl_runtime_c__String__copy(
      &(input->planning_stage), &(output->planning_stage)))
  {
    return false;
  }
  // segment_name
  if (!rosidl_runtime_c__String__copy(
      &(input->segment_name), &(output->segment_name)))
  {
    return false;
  }
  // is_stored
  output->is_stored = input->is_stored;
  // traj_segment
  if (!g1_interfaces__msg__TrajSegment__copy(
      &(input->traj_segment), &(output->traj_segment)))
  {
    return false;
  }
  return true;
}

g1_interfaces__msg__TrajComp *
g1_interfaces__msg__TrajComp__create()
{
  rcutils_allocator_t allocator = rcutils_get_default_allocator();
  g1_interfaces__msg__TrajComp * msg = (g1_interfaces__msg__TrajComp *)allocator.allocate(sizeof(g1_interfaces__msg__TrajComp), allocator.state);
  if (!msg) {
    return NULL;
  }
  memset(msg, 0, sizeof(g1_interfaces__msg__TrajComp));
  bool success = g1_interfaces__msg__TrajComp__init(msg);
  if (!success) {
    allocator.deallocate(msg, allocator.state);
    return NULL;
  }
  return msg;
}

void
g1_interfaces__msg__TrajComp__destroy(g1_interfaces__msg__TrajComp * msg)
{
  rcutils_allocator_t allocator = rcutils_get_default_allocator();
  if (msg) {
    g1_interfaces__msg__TrajComp__fini(msg);
  }
  allocator.deallocate(msg, allocator.state);
}


bool
g1_interfaces__msg__TrajComp__Sequence__init(g1_interfaces__msg__TrajComp__Sequence * array, size_t size)
{
  if (!array) {
    return false;
  }
  rcutils_allocator_t allocator = rcutils_get_default_allocator();
  g1_interfaces__msg__TrajComp * data = NULL;

  if (size) {
    data = (g1_interfaces__msg__TrajComp *)allocator.zero_allocate(size, sizeof(g1_interfaces__msg__TrajComp), allocator.state);
    if (!data) {
      return false;
    }
    // initialize all array elements
    size_t i;
    for (i = 0; i < size; ++i) {
      bool success = g1_interfaces__msg__TrajComp__init(&data[i]);
      if (!success) {
        break;
      }
    }
    if (i < size) {
      // if initialization failed finalize the already initialized array elements
      for (; i > 0; --i) {
        g1_interfaces__msg__TrajComp__fini(&data[i - 1]);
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
g1_interfaces__msg__TrajComp__Sequence__fini(g1_interfaces__msg__TrajComp__Sequence * array)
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
      g1_interfaces__msg__TrajComp__fini(&array->data[i]);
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

g1_interfaces__msg__TrajComp__Sequence *
g1_interfaces__msg__TrajComp__Sequence__create(size_t size)
{
  rcutils_allocator_t allocator = rcutils_get_default_allocator();
  g1_interfaces__msg__TrajComp__Sequence * array = (g1_interfaces__msg__TrajComp__Sequence *)allocator.allocate(sizeof(g1_interfaces__msg__TrajComp__Sequence), allocator.state);
  if (!array) {
    return NULL;
  }
  bool success = g1_interfaces__msg__TrajComp__Sequence__init(array, size);
  if (!success) {
    allocator.deallocate(array, allocator.state);
    return NULL;
  }
  return array;
}

void
g1_interfaces__msg__TrajComp__Sequence__destroy(g1_interfaces__msg__TrajComp__Sequence * array)
{
  rcutils_allocator_t allocator = rcutils_get_default_allocator();
  if (array) {
    g1_interfaces__msg__TrajComp__Sequence__fini(array);
  }
  allocator.deallocate(array, allocator.state);
}

bool
g1_interfaces__msg__TrajComp__Sequence__are_equal(const g1_interfaces__msg__TrajComp__Sequence * lhs, const g1_interfaces__msg__TrajComp__Sequence * rhs)
{
  if (!lhs || !rhs) {
    return false;
  }
  if (lhs->size != rhs->size) {
    return false;
  }
  for (size_t i = 0; i < lhs->size; ++i) {
    if (!g1_interfaces__msg__TrajComp__are_equal(&(lhs->data[i]), &(rhs->data[i]))) {
      return false;
    }
  }
  return true;
}

bool
g1_interfaces__msg__TrajComp__Sequence__copy(
  const g1_interfaces__msg__TrajComp__Sequence * input,
  g1_interfaces__msg__TrajComp__Sequence * output)
{
  if (!input || !output) {
    return false;
  }
  if (output->capacity < input->size) {
    const size_t allocation_size =
      input->size * sizeof(g1_interfaces__msg__TrajComp);
    rcutils_allocator_t allocator = rcutils_get_default_allocator();
    g1_interfaces__msg__TrajComp * data =
      (g1_interfaces__msg__TrajComp *)allocator.reallocate(
      output->data, allocation_size, allocator.state);
    if (!data) {
      return false;
    }
    // If reallocation succeeded, memory may or may not have been moved
    // to fulfill the allocation request, invalidating output->data.
    output->data = data;
    for (size_t i = output->capacity; i < input->size; ++i) {
      if (!g1_interfaces__msg__TrajComp__init(&output->data[i])) {
        // If initialization of any new item fails, roll back
        // all previously initialized items. Existing items
        // in output are to be left unmodified.
        for (; i-- > output->capacity; ) {
          g1_interfaces__msg__TrajComp__fini(&output->data[i]);
        }
        return false;
      }
    }
    output->capacity = input->size;
  }
  output->size = input->size;
  for (size_t i = 0; i < input->size; ++i) {
    if (!g1_interfaces__msg__TrajComp__copy(
        &(input->data[i]), &(output->data[i])))
    {
      return false;
    }
  }
  return true;
}
