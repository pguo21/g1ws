// generated from rosidl_generator_c/resource/idl__functions.c.em
// with input from g1_interfaces:msg/PlanOneInfo.idl
// generated code does not contain a copyright notice
#include "g1_interfaces/msg/detail/plan_one_info__functions.h"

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
// Member `traj_planner`
#include "rosidl_runtime_c/string_functions.h"

bool
g1_interfaces__msg__PlanOneInfo__init(g1_interfaces__msg__PlanOneInfo * msg)
{
  if (!msg) {
    return false;
  }
  // object_info
  if (!g1_interfaces__msg__ObjectInfo__init(&msg->object_info)) {
    g1_interfaces__msg__PlanOneInfo__fini(msg);
    return false;
  }
  // action_info
  if (!g1_interfaces__msg__ActionInfo__init(&msg->action_info)) {
    g1_interfaces__msg__PlanOneInfo__fini(msg);
    return false;
  }
  // action_comp
  if (!g1_interfaces__msg__ActionComp__init(&msg->action_comp)) {
    g1_interfaces__msg__PlanOneInfo__fini(msg);
    return false;
  }
  // traj_id
  // traj_planner
  if (!rosidl_runtime_c__String__init(&msg->traj_planner)) {
    g1_interfaces__msg__PlanOneInfo__fini(msg);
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
  return true;
}

void
g1_interfaces__msg__PlanOneInfo__fini(g1_interfaces__msg__PlanOneInfo * msg)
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
  // traj_id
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
}

bool
g1_interfaces__msg__PlanOneInfo__are_equal(const g1_interfaces__msg__PlanOneInfo * lhs, const g1_interfaces__msg__PlanOneInfo * rhs)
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
  // traj_id
  if (lhs->traj_id != rhs->traj_id) {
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
  return true;
}

bool
g1_interfaces__msg__PlanOneInfo__copy(
  const g1_interfaces__msg__PlanOneInfo * input,
  g1_interfaces__msg__PlanOneInfo * output)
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
  // traj_id
  output->traj_id = input->traj_id;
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
  return true;
}

g1_interfaces__msg__PlanOneInfo *
g1_interfaces__msg__PlanOneInfo__create()
{
  rcutils_allocator_t allocator = rcutils_get_default_allocator();
  g1_interfaces__msg__PlanOneInfo * msg = (g1_interfaces__msg__PlanOneInfo *)allocator.allocate(sizeof(g1_interfaces__msg__PlanOneInfo), allocator.state);
  if (!msg) {
    return NULL;
  }
  memset(msg, 0, sizeof(g1_interfaces__msg__PlanOneInfo));
  bool success = g1_interfaces__msg__PlanOneInfo__init(msg);
  if (!success) {
    allocator.deallocate(msg, allocator.state);
    return NULL;
  }
  return msg;
}

void
g1_interfaces__msg__PlanOneInfo__destroy(g1_interfaces__msg__PlanOneInfo * msg)
{
  rcutils_allocator_t allocator = rcutils_get_default_allocator();
  if (msg) {
    g1_interfaces__msg__PlanOneInfo__fini(msg);
  }
  allocator.deallocate(msg, allocator.state);
}


bool
g1_interfaces__msg__PlanOneInfo__Sequence__init(g1_interfaces__msg__PlanOneInfo__Sequence * array, size_t size)
{
  if (!array) {
    return false;
  }
  rcutils_allocator_t allocator = rcutils_get_default_allocator();
  g1_interfaces__msg__PlanOneInfo * data = NULL;

  if (size) {
    data = (g1_interfaces__msg__PlanOneInfo *)allocator.zero_allocate(size, sizeof(g1_interfaces__msg__PlanOneInfo), allocator.state);
    if (!data) {
      return false;
    }
    // initialize all array elements
    size_t i;
    for (i = 0; i < size; ++i) {
      bool success = g1_interfaces__msg__PlanOneInfo__init(&data[i]);
      if (!success) {
        break;
      }
    }
    if (i < size) {
      // if initialization failed finalize the already initialized array elements
      for (; i > 0; --i) {
        g1_interfaces__msg__PlanOneInfo__fini(&data[i - 1]);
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
g1_interfaces__msg__PlanOneInfo__Sequence__fini(g1_interfaces__msg__PlanOneInfo__Sequence * array)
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
      g1_interfaces__msg__PlanOneInfo__fini(&array->data[i]);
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

g1_interfaces__msg__PlanOneInfo__Sequence *
g1_interfaces__msg__PlanOneInfo__Sequence__create(size_t size)
{
  rcutils_allocator_t allocator = rcutils_get_default_allocator();
  g1_interfaces__msg__PlanOneInfo__Sequence * array = (g1_interfaces__msg__PlanOneInfo__Sequence *)allocator.allocate(sizeof(g1_interfaces__msg__PlanOneInfo__Sequence), allocator.state);
  if (!array) {
    return NULL;
  }
  bool success = g1_interfaces__msg__PlanOneInfo__Sequence__init(array, size);
  if (!success) {
    allocator.deallocate(array, allocator.state);
    return NULL;
  }
  return array;
}

void
g1_interfaces__msg__PlanOneInfo__Sequence__destroy(g1_interfaces__msg__PlanOneInfo__Sequence * array)
{
  rcutils_allocator_t allocator = rcutils_get_default_allocator();
  if (array) {
    g1_interfaces__msg__PlanOneInfo__Sequence__fini(array);
  }
  allocator.deallocate(array, allocator.state);
}

bool
g1_interfaces__msg__PlanOneInfo__Sequence__are_equal(const g1_interfaces__msg__PlanOneInfo__Sequence * lhs, const g1_interfaces__msg__PlanOneInfo__Sequence * rhs)
{
  if (!lhs || !rhs) {
    return false;
  }
  if (lhs->size != rhs->size) {
    return false;
  }
  for (size_t i = 0; i < lhs->size; ++i) {
    if (!g1_interfaces__msg__PlanOneInfo__are_equal(&(lhs->data[i]), &(rhs->data[i]))) {
      return false;
    }
  }
  return true;
}

bool
g1_interfaces__msg__PlanOneInfo__Sequence__copy(
  const g1_interfaces__msg__PlanOneInfo__Sequence * input,
  g1_interfaces__msg__PlanOneInfo__Sequence * output)
{
  if (!input || !output) {
    return false;
  }
  if (output->capacity < input->size) {
    const size_t allocation_size =
      input->size * sizeof(g1_interfaces__msg__PlanOneInfo);
    rcutils_allocator_t allocator = rcutils_get_default_allocator();
    g1_interfaces__msg__PlanOneInfo * data =
      (g1_interfaces__msg__PlanOneInfo *)allocator.reallocate(
      output->data, allocation_size, allocator.state);
    if (!data) {
      return false;
    }
    // If reallocation succeeded, memory may or may not have been moved
    // to fulfill the allocation request, invalidating output->data.
    output->data = data;
    for (size_t i = output->capacity; i < input->size; ++i) {
      if (!g1_interfaces__msg__PlanOneInfo__init(&output->data[i])) {
        // If initialization of any new item fails, roll back
        // all previously initialized items. Existing items
        // in output are to be left unmodified.
        for (; i-- > output->capacity; ) {
          g1_interfaces__msg__PlanOneInfo__fini(&output->data[i]);
        }
        return false;
      }
    }
    output->capacity = input->size;
  }
  output->size = input->size;
  for (size_t i = 0; i < input->size; ++i) {
    if (!g1_interfaces__msg__PlanOneInfo__copy(
        &(input->data[i]), &(output->data[i])))
    {
      return false;
    }
  }
  return true;
}
