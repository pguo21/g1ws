// generated from rosidl_generator_c/resource/idl__functions.c.em
// with input from g1_interfaces:action/ExecutionMotion.idl
// generated code does not contain a copyright notice
#include "g1_interfaces/action/detail/execution_motion__functions.h"

#include <assert.h>
#include <stdbool.h>
#include <stdlib.h>
#include <string.h>

#include "rcutils/allocator.h"


// Include directives for member types
// Member `arm_num`
#include "rosidl_runtime_c/string_functions.h"
// Member `header_a`
// Member `header_b`
#include "std_msgs/msg/detail/header__functions.h"
// Member `plan_info_a`
// Member `plan_info_b`
#include "g1_interfaces/msg/detail/plan_one_info__functions.h"

bool
g1_interfaces__action__ExecutionMotion_Goal__init(g1_interfaces__action__ExecutionMotion_Goal * msg)
{
  if (!msg) {
    return false;
  }
  // arm_num
  if (!rosidl_runtime_c__String__init(&msg->arm_num)) {
    g1_interfaces__action__ExecutionMotion_Goal__fini(msg);
    return false;
  }
  // header_a
  if (!std_msgs__msg__Header__init(&msg->header_a)) {
    g1_interfaces__action__ExecutionMotion_Goal__fini(msg);
    return false;
  }
  // plan_info_a
  if (!g1_interfaces__msg__PlanOneInfo__init(&msg->plan_info_a)) {
    g1_interfaces__action__ExecutionMotion_Goal__fini(msg);
    return false;
  }
  // header_b
  if (!std_msgs__msg__Header__init(&msg->header_b)) {
    g1_interfaces__action__ExecutionMotion_Goal__fini(msg);
    return false;
  }
  // plan_info_b
  if (!g1_interfaces__msg__PlanOneInfo__init(&msg->plan_info_b)) {
    g1_interfaces__action__ExecutionMotion_Goal__fini(msg);
    return false;
  }
  return true;
}

void
g1_interfaces__action__ExecutionMotion_Goal__fini(g1_interfaces__action__ExecutionMotion_Goal * msg)
{
  if (!msg) {
    return;
  }
  // arm_num
  rosidl_runtime_c__String__fini(&msg->arm_num);
  // header_a
  std_msgs__msg__Header__fini(&msg->header_a);
  // plan_info_a
  g1_interfaces__msg__PlanOneInfo__fini(&msg->plan_info_a);
  // header_b
  std_msgs__msg__Header__fini(&msg->header_b);
  // plan_info_b
  g1_interfaces__msg__PlanOneInfo__fini(&msg->plan_info_b);
}

bool
g1_interfaces__action__ExecutionMotion_Goal__are_equal(const g1_interfaces__action__ExecutionMotion_Goal * lhs, const g1_interfaces__action__ExecutionMotion_Goal * rhs)
{
  if (!lhs || !rhs) {
    return false;
  }
  // arm_num
  if (!rosidl_runtime_c__String__are_equal(
      &(lhs->arm_num), &(rhs->arm_num)))
  {
    return false;
  }
  // header_a
  if (!std_msgs__msg__Header__are_equal(
      &(lhs->header_a), &(rhs->header_a)))
  {
    return false;
  }
  // plan_info_a
  if (!g1_interfaces__msg__PlanOneInfo__are_equal(
      &(lhs->plan_info_a), &(rhs->plan_info_a)))
  {
    return false;
  }
  // header_b
  if (!std_msgs__msg__Header__are_equal(
      &(lhs->header_b), &(rhs->header_b)))
  {
    return false;
  }
  // plan_info_b
  if (!g1_interfaces__msg__PlanOneInfo__are_equal(
      &(lhs->plan_info_b), &(rhs->plan_info_b)))
  {
    return false;
  }
  return true;
}

bool
g1_interfaces__action__ExecutionMotion_Goal__copy(
  const g1_interfaces__action__ExecutionMotion_Goal * input,
  g1_interfaces__action__ExecutionMotion_Goal * output)
{
  if (!input || !output) {
    return false;
  }
  // arm_num
  if (!rosidl_runtime_c__String__copy(
      &(input->arm_num), &(output->arm_num)))
  {
    return false;
  }
  // header_a
  if (!std_msgs__msg__Header__copy(
      &(input->header_a), &(output->header_a)))
  {
    return false;
  }
  // plan_info_a
  if (!g1_interfaces__msg__PlanOneInfo__copy(
      &(input->plan_info_a), &(output->plan_info_a)))
  {
    return false;
  }
  // header_b
  if (!std_msgs__msg__Header__copy(
      &(input->header_b), &(output->header_b)))
  {
    return false;
  }
  // plan_info_b
  if (!g1_interfaces__msg__PlanOneInfo__copy(
      &(input->plan_info_b), &(output->plan_info_b)))
  {
    return false;
  }
  return true;
}

g1_interfaces__action__ExecutionMotion_Goal *
g1_interfaces__action__ExecutionMotion_Goal__create()
{
  rcutils_allocator_t allocator = rcutils_get_default_allocator();
  g1_interfaces__action__ExecutionMotion_Goal * msg = (g1_interfaces__action__ExecutionMotion_Goal *)allocator.allocate(sizeof(g1_interfaces__action__ExecutionMotion_Goal), allocator.state);
  if (!msg) {
    return NULL;
  }
  memset(msg, 0, sizeof(g1_interfaces__action__ExecutionMotion_Goal));
  bool success = g1_interfaces__action__ExecutionMotion_Goal__init(msg);
  if (!success) {
    allocator.deallocate(msg, allocator.state);
    return NULL;
  }
  return msg;
}

void
g1_interfaces__action__ExecutionMotion_Goal__destroy(g1_interfaces__action__ExecutionMotion_Goal * msg)
{
  rcutils_allocator_t allocator = rcutils_get_default_allocator();
  if (msg) {
    g1_interfaces__action__ExecutionMotion_Goal__fini(msg);
  }
  allocator.deallocate(msg, allocator.state);
}


bool
g1_interfaces__action__ExecutionMotion_Goal__Sequence__init(g1_interfaces__action__ExecutionMotion_Goal__Sequence * array, size_t size)
{
  if (!array) {
    return false;
  }
  rcutils_allocator_t allocator = rcutils_get_default_allocator();
  g1_interfaces__action__ExecutionMotion_Goal * data = NULL;

  if (size) {
    data = (g1_interfaces__action__ExecutionMotion_Goal *)allocator.zero_allocate(size, sizeof(g1_interfaces__action__ExecutionMotion_Goal), allocator.state);
    if (!data) {
      return false;
    }
    // initialize all array elements
    size_t i;
    for (i = 0; i < size; ++i) {
      bool success = g1_interfaces__action__ExecutionMotion_Goal__init(&data[i]);
      if (!success) {
        break;
      }
    }
    if (i < size) {
      // if initialization failed finalize the already initialized array elements
      for (; i > 0; --i) {
        g1_interfaces__action__ExecutionMotion_Goal__fini(&data[i - 1]);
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
g1_interfaces__action__ExecutionMotion_Goal__Sequence__fini(g1_interfaces__action__ExecutionMotion_Goal__Sequence * array)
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
      g1_interfaces__action__ExecutionMotion_Goal__fini(&array->data[i]);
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

g1_interfaces__action__ExecutionMotion_Goal__Sequence *
g1_interfaces__action__ExecutionMotion_Goal__Sequence__create(size_t size)
{
  rcutils_allocator_t allocator = rcutils_get_default_allocator();
  g1_interfaces__action__ExecutionMotion_Goal__Sequence * array = (g1_interfaces__action__ExecutionMotion_Goal__Sequence *)allocator.allocate(sizeof(g1_interfaces__action__ExecutionMotion_Goal__Sequence), allocator.state);
  if (!array) {
    return NULL;
  }
  bool success = g1_interfaces__action__ExecutionMotion_Goal__Sequence__init(array, size);
  if (!success) {
    allocator.deallocate(array, allocator.state);
    return NULL;
  }
  return array;
}

void
g1_interfaces__action__ExecutionMotion_Goal__Sequence__destroy(g1_interfaces__action__ExecutionMotion_Goal__Sequence * array)
{
  rcutils_allocator_t allocator = rcutils_get_default_allocator();
  if (array) {
    g1_interfaces__action__ExecutionMotion_Goal__Sequence__fini(array);
  }
  allocator.deallocate(array, allocator.state);
}

bool
g1_interfaces__action__ExecutionMotion_Goal__Sequence__are_equal(const g1_interfaces__action__ExecutionMotion_Goal__Sequence * lhs, const g1_interfaces__action__ExecutionMotion_Goal__Sequence * rhs)
{
  if (!lhs || !rhs) {
    return false;
  }
  if (lhs->size != rhs->size) {
    return false;
  }
  for (size_t i = 0; i < lhs->size; ++i) {
    if (!g1_interfaces__action__ExecutionMotion_Goal__are_equal(&(lhs->data[i]), &(rhs->data[i]))) {
      return false;
    }
  }
  return true;
}

bool
g1_interfaces__action__ExecutionMotion_Goal__Sequence__copy(
  const g1_interfaces__action__ExecutionMotion_Goal__Sequence * input,
  g1_interfaces__action__ExecutionMotion_Goal__Sequence * output)
{
  if (!input || !output) {
    return false;
  }
  if (output->capacity < input->size) {
    const size_t allocation_size =
      input->size * sizeof(g1_interfaces__action__ExecutionMotion_Goal);
    rcutils_allocator_t allocator = rcutils_get_default_allocator();
    g1_interfaces__action__ExecutionMotion_Goal * data =
      (g1_interfaces__action__ExecutionMotion_Goal *)allocator.reallocate(
      output->data, allocation_size, allocator.state);
    if (!data) {
      return false;
    }
    // If reallocation succeeded, memory may or may not have been moved
    // to fulfill the allocation request, invalidating output->data.
    output->data = data;
    for (size_t i = output->capacity; i < input->size; ++i) {
      if (!g1_interfaces__action__ExecutionMotion_Goal__init(&output->data[i])) {
        // If initialization of any new item fails, roll back
        // all previously initialized items. Existing items
        // in output are to be left unmodified.
        for (; i-- > output->capacity; ) {
          g1_interfaces__action__ExecutionMotion_Goal__fini(&output->data[i]);
        }
        return false;
      }
    }
    output->capacity = input->size;
  }
  output->size = input->size;
  for (size_t i = 0; i < input->size; ++i) {
    if (!g1_interfaces__action__ExecutionMotion_Goal__copy(
        &(input->data[i]), &(output->data[i])))
    {
      return false;
    }
  }
  return true;
}


// Include directives for member types
// Member `header_a`
// Member `header_b`
// already included above
// #include "std_msgs/msg/detail/header__functions.h"
// Member `execute_msg_a`
// Member `execute_msg_b`
#include "g1_interfaces/msg/detail/execute_msg__functions.h"

bool
g1_interfaces__action__ExecutionMotion_Result__init(g1_interfaces__action__ExecutionMotion_Result * msg)
{
  if (!msg) {
    return false;
  }
  // header_a
  if (!std_msgs__msg__Header__init(&msg->header_a)) {
    g1_interfaces__action__ExecutionMotion_Result__fini(msg);
    return false;
  }
  // execute_msg_a
  if (!g1_interfaces__msg__ExecuteMsg__init(&msg->execute_msg_a)) {
    g1_interfaces__action__ExecutionMotion_Result__fini(msg);
    return false;
  }
  // header_b
  if (!std_msgs__msg__Header__init(&msg->header_b)) {
    g1_interfaces__action__ExecutionMotion_Result__fini(msg);
    return false;
  }
  // execute_msg_b
  if (!g1_interfaces__msg__ExecuteMsg__init(&msg->execute_msg_b)) {
    g1_interfaces__action__ExecutionMotion_Result__fini(msg);
    return false;
  }
  return true;
}

void
g1_interfaces__action__ExecutionMotion_Result__fini(g1_interfaces__action__ExecutionMotion_Result * msg)
{
  if (!msg) {
    return;
  }
  // header_a
  std_msgs__msg__Header__fini(&msg->header_a);
  // execute_msg_a
  g1_interfaces__msg__ExecuteMsg__fini(&msg->execute_msg_a);
  // header_b
  std_msgs__msg__Header__fini(&msg->header_b);
  // execute_msg_b
  g1_interfaces__msg__ExecuteMsg__fini(&msg->execute_msg_b);
}

bool
g1_interfaces__action__ExecutionMotion_Result__are_equal(const g1_interfaces__action__ExecutionMotion_Result * lhs, const g1_interfaces__action__ExecutionMotion_Result * rhs)
{
  if (!lhs || !rhs) {
    return false;
  }
  // header_a
  if (!std_msgs__msg__Header__are_equal(
      &(lhs->header_a), &(rhs->header_a)))
  {
    return false;
  }
  // execute_msg_a
  if (!g1_interfaces__msg__ExecuteMsg__are_equal(
      &(lhs->execute_msg_a), &(rhs->execute_msg_a)))
  {
    return false;
  }
  // header_b
  if (!std_msgs__msg__Header__are_equal(
      &(lhs->header_b), &(rhs->header_b)))
  {
    return false;
  }
  // execute_msg_b
  if (!g1_interfaces__msg__ExecuteMsg__are_equal(
      &(lhs->execute_msg_b), &(rhs->execute_msg_b)))
  {
    return false;
  }
  return true;
}

bool
g1_interfaces__action__ExecutionMotion_Result__copy(
  const g1_interfaces__action__ExecutionMotion_Result * input,
  g1_interfaces__action__ExecutionMotion_Result * output)
{
  if (!input || !output) {
    return false;
  }
  // header_a
  if (!std_msgs__msg__Header__copy(
      &(input->header_a), &(output->header_a)))
  {
    return false;
  }
  // execute_msg_a
  if (!g1_interfaces__msg__ExecuteMsg__copy(
      &(input->execute_msg_a), &(output->execute_msg_a)))
  {
    return false;
  }
  // header_b
  if (!std_msgs__msg__Header__copy(
      &(input->header_b), &(output->header_b)))
  {
    return false;
  }
  // execute_msg_b
  if (!g1_interfaces__msg__ExecuteMsg__copy(
      &(input->execute_msg_b), &(output->execute_msg_b)))
  {
    return false;
  }
  return true;
}

g1_interfaces__action__ExecutionMotion_Result *
g1_interfaces__action__ExecutionMotion_Result__create()
{
  rcutils_allocator_t allocator = rcutils_get_default_allocator();
  g1_interfaces__action__ExecutionMotion_Result * msg = (g1_interfaces__action__ExecutionMotion_Result *)allocator.allocate(sizeof(g1_interfaces__action__ExecutionMotion_Result), allocator.state);
  if (!msg) {
    return NULL;
  }
  memset(msg, 0, sizeof(g1_interfaces__action__ExecutionMotion_Result));
  bool success = g1_interfaces__action__ExecutionMotion_Result__init(msg);
  if (!success) {
    allocator.deallocate(msg, allocator.state);
    return NULL;
  }
  return msg;
}

void
g1_interfaces__action__ExecutionMotion_Result__destroy(g1_interfaces__action__ExecutionMotion_Result * msg)
{
  rcutils_allocator_t allocator = rcutils_get_default_allocator();
  if (msg) {
    g1_interfaces__action__ExecutionMotion_Result__fini(msg);
  }
  allocator.deallocate(msg, allocator.state);
}


bool
g1_interfaces__action__ExecutionMotion_Result__Sequence__init(g1_interfaces__action__ExecutionMotion_Result__Sequence * array, size_t size)
{
  if (!array) {
    return false;
  }
  rcutils_allocator_t allocator = rcutils_get_default_allocator();
  g1_interfaces__action__ExecutionMotion_Result * data = NULL;

  if (size) {
    data = (g1_interfaces__action__ExecutionMotion_Result *)allocator.zero_allocate(size, sizeof(g1_interfaces__action__ExecutionMotion_Result), allocator.state);
    if (!data) {
      return false;
    }
    // initialize all array elements
    size_t i;
    for (i = 0; i < size; ++i) {
      bool success = g1_interfaces__action__ExecutionMotion_Result__init(&data[i]);
      if (!success) {
        break;
      }
    }
    if (i < size) {
      // if initialization failed finalize the already initialized array elements
      for (; i > 0; --i) {
        g1_interfaces__action__ExecutionMotion_Result__fini(&data[i - 1]);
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
g1_interfaces__action__ExecutionMotion_Result__Sequence__fini(g1_interfaces__action__ExecutionMotion_Result__Sequence * array)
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
      g1_interfaces__action__ExecutionMotion_Result__fini(&array->data[i]);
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

g1_interfaces__action__ExecutionMotion_Result__Sequence *
g1_interfaces__action__ExecutionMotion_Result__Sequence__create(size_t size)
{
  rcutils_allocator_t allocator = rcutils_get_default_allocator();
  g1_interfaces__action__ExecutionMotion_Result__Sequence * array = (g1_interfaces__action__ExecutionMotion_Result__Sequence *)allocator.allocate(sizeof(g1_interfaces__action__ExecutionMotion_Result__Sequence), allocator.state);
  if (!array) {
    return NULL;
  }
  bool success = g1_interfaces__action__ExecutionMotion_Result__Sequence__init(array, size);
  if (!success) {
    allocator.deallocate(array, allocator.state);
    return NULL;
  }
  return array;
}

void
g1_interfaces__action__ExecutionMotion_Result__Sequence__destroy(g1_interfaces__action__ExecutionMotion_Result__Sequence * array)
{
  rcutils_allocator_t allocator = rcutils_get_default_allocator();
  if (array) {
    g1_interfaces__action__ExecutionMotion_Result__Sequence__fini(array);
  }
  allocator.deallocate(array, allocator.state);
}

bool
g1_interfaces__action__ExecutionMotion_Result__Sequence__are_equal(const g1_interfaces__action__ExecutionMotion_Result__Sequence * lhs, const g1_interfaces__action__ExecutionMotion_Result__Sequence * rhs)
{
  if (!lhs || !rhs) {
    return false;
  }
  if (lhs->size != rhs->size) {
    return false;
  }
  for (size_t i = 0; i < lhs->size; ++i) {
    if (!g1_interfaces__action__ExecutionMotion_Result__are_equal(&(lhs->data[i]), &(rhs->data[i]))) {
      return false;
    }
  }
  return true;
}

bool
g1_interfaces__action__ExecutionMotion_Result__Sequence__copy(
  const g1_interfaces__action__ExecutionMotion_Result__Sequence * input,
  g1_interfaces__action__ExecutionMotion_Result__Sequence * output)
{
  if (!input || !output) {
    return false;
  }
  if (output->capacity < input->size) {
    const size_t allocation_size =
      input->size * sizeof(g1_interfaces__action__ExecutionMotion_Result);
    rcutils_allocator_t allocator = rcutils_get_default_allocator();
    g1_interfaces__action__ExecutionMotion_Result * data =
      (g1_interfaces__action__ExecutionMotion_Result *)allocator.reallocate(
      output->data, allocation_size, allocator.state);
    if (!data) {
      return false;
    }
    // If reallocation succeeded, memory may or may not have been moved
    // to fulfill the allocation request, invalidating output->data.
    output->data = data;
    for (size_t i = output->capacity; i < input->size; ++i) {
      if (!g1_interfaces__action__ExecutionMotion_Result__init(&output->data[i])) {
        // If initialization of any new item fails, roll back
        // all previously initialized items. Existing items
        // in output are to be left unmodified.
        for (; i-- > output->capacity; ) {
          g1_interfaces__action__ExecutionMotion_Result__fini(&output->data[i]);
        }
        return false;
      }
    }
    output->capacity = input->size;
  }
  output->size = input->size;
  for (size_t i = 0; i < input->size; ++i) {
    if (!g1_interfaces__action__ExecutionMotion_Result__copy(
        &(input->data[i]), &(output->data[i])))
    {
      return false;
    }
  }
  return true;
}


// Include directives for member types
// Member `header_a`
// Member `header_b`
// already included above
// #include "std_msgs/msg/detail/header__functions.h"
// Member `action_info_a`
// Member `action_info_b`
#include "g1_interfaces/msg/detail/action_info__functions.h"
// Member `action_comp_a`
// Member `action_comp_b`
#include "g1_interfaces/msg/detail/action_comp__functions.h"
// Member `execute_status_a`
// Member `execute_status_b`
#include "g1_interfaces/msg/detail/execute_status__functions.h"

bool
g1_interfaces__action__ExecutionMotion_Feedback__init(g1_interfaces__action__ExecutionMotion_Feedback * msg)
{
  if (!msg) {
    return false;
  }
  // header_a
  if (!std_msgs__msg__Header__init(&msg->header_a)) {
    g1_interfaces__action__ExecutionMotion_Feedback__fini(msg);
    return false;
  }
  // action_info_a
  if (!g1_interfaces__msg__ActionInfo__init(&msg->action_info_a)) {
    g1_interfaces__action__ExecutionMotion_Feedback__fini(msg);
    return false;
  }
  // action_comp_a
  if (!g1_interfaces__msg__ActionComp__init(&msg->action_comp_a)) {
    g1_interfaces__action__ExecutionMotion_Feedback__fini(msg);
    return false;
  }
  // execute_status_a
  if (!g1_interfaces__msg__ExecuteStatus__init(&msg->execute_status_a)) {
    g1_interfaces__action__ExecutionMotion_Feedback__fini(msg);
    return false;
  }
  // header_b
  if (!std_msgs__msg__Header__init(&msg->header_b)) {
    g1_interfaces__action__ExecutionMotion_Feedback__fini(msg);
    return false;
  }
  // action_info_b
  if (!g1_interfaces__msg__ActionInfo__init(&msg->action_info_b)) {
    g1_interfaces__action__ExecutionMotion_Feedback__fini(msg);
    return false;
  }
  // action_comp_b
  if (!g1_interfaces__msg__ActionComp__init(&msg->action_comp_b)) {
    g1_interfaces__action__ExecutionMotion_Feedback__fini(msg);
    return false;
  }
  // execute_status_b
  if (!g1_interfaces__msg__ExecuteStatus__init(&msg->execute_status_b)) {
    g1_interfaces__action__ExecutionMotion_Feedback__fini(msg);
    return false;
  }
  return true;
}

void
g1_interfaces__action__ExecutionMotion_Feedback__fini(g1_interfaces__action__ExecutionMotion_Feedback * msg)
{
  if (!msg) {
    return;
  }
  // header_a
  std_msgs__msg__Header__fini(&msg->header_a);
  // action_info_a
  g1_interfaces__msg__ActionInfo__fini(&msg->action_info_a);
  // action_comp_a
  g1_interfaces__msg__ActionComp__fini(&msg->action_comp_a);
  // execute_status_a
  g1_interfaces__msg__ExecuteStatus__fini(&msg->execute_status_a);
  // header_b
  std_msgs__msg__Header__fini(&msg->header_b);
  // action_info_b
  g1_interfaces__msg__ActionInfo__fini(&msg->action_info_b);
  // action_comp_b
  g1_interfaces__msg__ActionComp__fini(&msg->action_comp_b);
  // execute_status_b
  g1_interfaces__msg__ExecuteStatus__fini(&msg->execute_status_b);
}

bool
g1_interfaces__action__ExecutionMotion_Feedback__are_equal(const g1_interfaces__action__ExecutionMotion_Feedback * lhs, const g1_interfaces__action__ExecutionMotion_Feedback * rhs)
{
  if (!lhs || !rhs) {
    return false;
  }
  // header_a
  if (!std_msgs__msg__Header__are_equal(
      &(lhs->header_a), &(rhs->header_a)))
  {
    return false;
  }
  // action_info_a
  if (!g1_interfaces__msg__ActionInfo__are_equal(
      &(lhs->action_info_a), &(rhs->action_info_a)))
  {
    return false;
  }
  // action_comp_a
  if (!g1_interfaces__msg__ActionComp__are_equal(
      &(lhs->action_comp_a), &(rhs->action_comp_a)))
  {
    return false;
  }
  // execute_status_a
  if (!g1_interfaces__msg__ExecuteStatus__are_equal(
      &(lhs->execute_status_a), &(rhs->execute_status_a)))
  {
    return false;
  }
  // header_b
  if (!std_msgs__msg__Header__are_equal(
      &(lhs->header_b), &(rhs->header_b)))
  {
    return false;
  }
  // action_info_b
  if (!g1_interfaces__msg__ActionInfo__are_equal(
      &(lhs->action_info_b), &(rhs->action_info_b)))
  {
    return false;
  }
  // action_comp_b
  if (!g1_interfaces__msg__ActionComp__are_equal(
      &(lhs->action_comp_b), &(rhs->action_comp_b)))
  {
    return false;
  }
  // execute_status_b
  if (!g1_interfaces__msg__ExecuteStatus__are_equal(
      &(lhs->execute_status_b), &(rhs->execute_status_b)))
  {
    return false;
  }
  return true;
}

bool
g1_interfaces__action__ExecutionMotion_Feedback__copy(
  const g1_interfaces__action__ExecutionMotion_Feedback * input,
  g1_interfaces__action__ExecutionMotion_Feedback * output)
{
  if (!input || !output) {
    return false;
  }
  // header_a
  if (!std_msgs__msg__Header__copy(
      &(input->header_a), &(output->header_a)))
  {
    return false;
  }
  // action_info_a
  if (!g1_interfaces__msg__ActionInfo__copy(
      &(input->action_info_a), &(output->action_info_a)))
  {
    return false;
  }
  // action_comp_a
  if (!g1_interfaces__msg__ActionComp__copy(
      &(input->action_comp_a), &(output->action_comp_a)))
  {
    return false;
  }
  // execute_status_a
  if (!g1_interfaces__msg__ExecuteStatus__copy(
      &(input->execute_status_a), &(output->execute_status_a)))
  {
    return false;
  }
  // header_b
  if (!std_msgs__msg__Header__copy(
      &(input->header_b), &(output->header_b)))
  {
    return false;
  }
  // action_info_b
  if (!g1_interfaces__msg__ActionInfo__copy(
      &(input->action_info_b), &(output->action_info_b)))
  {
    return false;
  }
  // action_comp_b
  if (!g1_interfaces__msg__ActionComp__copy(
      &(input->action_comp_b), &(output->action_comp_b)))
  {
    return false;
  }
  // execute_status_b
  if (!g1_interfaces__msg__ExecuteStatus__copy(
      &(input->execute_status_b), &(output->execute_status_b)))
  {
    return false;
  }
  return true;
}

g1_interfaces__action__ExecutionMotion_Feedback *
g1_interfaces__action__ExecutionMotion_Feedback__create()
{
  rcutils_allocator_t allocator = rcutils_get_default_allocator();
  g1_interfaces__action__ExecutionMotion_Feedback * msg = (g1_interfaces__action__ExecutionMotion_Feedback *)allocator.allocate(sizeof(g1_interfaces__action__ExecutionMotion_Feedback), allocator.state);
  if (!msg) {
    return NULL;
  }
  memset(msg, 0, sizeof(g1_interfaces__action__ExecutionMotion_Feedback));
  bool success = g1_interfaces__action__ExecutionMotion_Feedback__init(msg);
  if (!success) {
    allocator.deallocate(msg, allocator.state);
    return NULL;
  }
  return msg;
}

void
g1_interfaces__action__ExecutionMotion_Feedback__destroy(g1_interfaces__action__ExecutionMotion_Feedback * msg)
{
  rcutils_allocator_t allocator = rcutils_get_default_allocator();
  if (msg) {
    g1_interfaces__action__ExecutionMotion_Feedback__fini(msg);
  }
  allocator.deallocate(msg, allocator.state);
}


bool
g1_interfaces__action__ExecutionMotion_Feedback__Sequence__init(g1_interfaces__action__ExecutionMotion_Feedback__Sequence * array, size_t size)
{
  if (!array) {
    return false;
  }
  rcutils_allocator_t allocator = rcutils_get_default_allocator();
  g1_interfaces__action__ExecutionMotion_Feedback * data = NULL;

  if (size) {
    data = (g1_interfaces__action__ExecutionMotion_Feedback *)allocator.zero_allocate(size, sizeof(g1_interfaces__action__ExecutionMotion_Feedback), allocator.state);
    if (!data) {
      return false;
    }
    // initialize all array elements
    size_t i;
    for (i = 0; i < size; ++i) {
      bool success = g1_interfaces__action__ExecutionMotion_Feedback__init(&data[i]);
      if (!success) {
        break;
      }
    }
    if (i < size) {
      // if initialization failed finalize the already initialized array elements
      for (; i > 0; --i) {
        g1_interfaces__action__ExecutionMotion_Feedback__fini(&data[i - 1]);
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
g1_interfaces__action__ExecutionMotion_Feedback__Sequence__fini(g1_interfaces__action__ExecutionMotion_Feedback__Sequence * array)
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
      g1_interfaces__action__ExecutionMotion_Feedback__fini(&array->data[i]);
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

g1_interfaces__action__ExecutionMotion_Feedback__Sequence *
g1_interfaces__action__ExecutionMotion_Feedback__Sequence__create(size_t size)
{
  rcutils_allocator_t allocator = rcutils_get_default_allocator();
  g1_interfaces__action__ExecutionMotion_Feedback__Sequence * array = (g1_interfaces__action__ExecutionMotion_Feedback__Sequence *)allocator.allocate(sizeof(g1_interfaces__action__ExecutionMotion_Feedback__Sequence), allocator.state);
  if (!array) {
    return NULL;
  }
  bool success = g1_interfaces__action__ExecutionMotion_Feedback__Sequence__init(array, size);
  if (!success) {
    allocator.deallocate(array, allocator.state);
    return NULL;
  }
  return array;
}

void
g1_interfaces__action__ExecutionMotion_Feedback__Sequence__destroy(g1_interfaces__action__ExecutionMotion_Feedback__Sequence * array)
{
  rcutils_allocator_t allocator = rcutils_get_default_allocator();
  if (array) {
    g1_interfaces__action__ExecutionMotion_Feedback__Sequence__fini(array);
  }
  allocator.deallocate(array, allocator.state);
}

bool
g1_interfaces__action__ExecutionMotion_Feedback__Sequence__are_equal(const g1_interfaces__action__ExecutionMotion_Feedback__Sequence * lhs, const g1_interfaces__action__ExecutionMotion_Feedback__Sequence * rhs)
{
  if (!lhs || !rhs) {
    return false;
  }
  if (lhs->size != rhs->size) {
    return false;
  }
  for (size_t i = 0; i < lhs->size; ++i) {
    if (!g1_interfaces__action__ExecutionMotion_Feedback__are_equal(&(lhs->data[i]), &(rhs->data[i]))) {
      return false;
    }
  }
  return true;
}

bool
g1_interfaces__action__ExecutionMotion_Feedback__Sequence__copy(
  const g1_interfaces__action__ExecutionMotion_Feedback__Sequence * input,
  g1_interfaces__action__ExecutionMotion_Feedback__Sequence * output)
{
  if (!input || !output) {
    return false;
  }
  if (output->capacity < input->size) {
    const size_t allocation_size =
      input->size * sizeof(g1_interfaces__action__ExecutionMotion_Feedback);
    rcutils_allocator_t allocator = rcutils_get_default_allocator();
    g1_interfaces__action__ExecutionMotion_Feedback * data =
      (g1_interfaces__action__ExecutionMotion_Feedback *)allocator.reallocate(
      output->data, allocation_size, allocator.state);
    if (!data) {
      return false;
    }
    // If reallocation succeeded, memory may or may not have been moved
    // to fulfill the allocation request, invalidating output->data.
    output->data = data;
    for (size_t i = output->capacity; i < input->size; ++i) {
      if (!g1_interfaces__action__ExecutionMotion_Feedback__init(&output->data[i])) {
        // If initialization of any new item fails, roll back
        // all previously initialized items. Existing items
        // in output are to be left unmodified.
        for (; i-- > output->capacity; ) {
          g1_interfaces__action__ExecutionMotion_Feedback__fini(&output->data[i]);
        }
        return false;
      }
    }
    output->capacity = input->size;
  }
  output->size = input->size;
  for (size_t i = 0; i < input->size; ++i) {
    if (!g1_interfaces__action__ExecutionMotion_Feedback__copy(
        &(input->data[i]), &(output->data[i])))
    {
      return false;
    }
  }
  return true;
}


// Include directives for member types
// Member `goal_id`
#include "unique_identifier_msgs/msg/detail/uuid__functions.h"
// Member `goal`
// already included above
// #include "g1_interfaces/action/detail/execution_motion__functions.h"

bool
g1_interfaces__action__ExecutionMotion_SendGoal_Request__init(g1_interfaces__action__ExecutionMotion_SendGoal_Request * msg)
{
  if (!msg) {
    return false;
  }
  // goal_id
  if (!unique_identifier_msgs__msg__UUID__init(&msg->goal_id)) {
    g1_interfaces__action__ExecutionMotion_SendGoal_Request__fini(msg);
    return false;
  }
  // goal
  if (!g1_interfaces__action__ExecutionMotion_Goal__init(&msg->goal)) {
    g1_interfaces__action__ExecutionMotion_SendGoal_Request__fini(msg);
    return false;
  }
  return true;
}

void
g1_interfaces__action__ExecutionMotion_SendGoal_Request__fini(g1_interfaces__action__ExecutionMotion_SendGoal_Request * msg)
{
  if (!msg) {
    return;
  }
  // goal_id
  unique_identifier_msgs__msg__UUID__fini(&msg->goal_id);
  // goal
  g1_interfaces__action__ExecutionMotion_Goal__fini(&msg->goal);
}

bool
g1_interfaces__action__ExecutionMotion_SendGoal_Request__are_equal(const g1_interfaces__action__ExecutionMotion_SendGoal_Request * lhs, const g1_interfaces__action__ExecutionMotion_SendGoal_Request * rhs)
{
  if (!lhs || !rhs) {
    return false;
  }
  // goal_id
  if (!unique_identifier_msgs__msg__UUID__are_equal(
      &(lhs->goal_id), &(rhs->goal_id)))
  {
    return false;
  }
  // goal
  if (!g1_interfaces__action__ExecutionMotion_Goal__are_equal(
      &(lhs->goal), &(rhs->goal)))
  {
    return false;
  }
  return true;
}

bool
g1_interfaces__action__ExecutionMotion_SendGoal_Request__copy(
  const g1_interfaces__action__ExecutionMotion_SendGoal_Request * input,
  g1_interfaces__action__ExecutionMotion_SendGoal_Request * output)
{
  if (!input || !output) {
    return false;
  }
  // goal_id
  if (!unique_identifier_msgs__msg__UUID__copy(
      &(input->goal_id), &(output->goal_id)))
  {
    return false;
  }
  // goal
  if (!g1_interfaces__action__ExecutionMotion_Goal__copy(
      &(input->goal), &(output->goal)))
  {
    return false;
  }
  return true;
}

g1_interfaces__action__ExecutionMotion_SendGoal_Request *
g1_interfaces__action__ExecutionMotion_SendGoal_Request__create()
{
  rcutils_allocator_t allocator = rcutils_get_default_allocator();
  g1_interfaces__action__ExecutionMotion_SendGoal_Request * msg = (g1_interfaces__action__ExecutionMotion_SendGoal_Request *)allocator.allocate(sizeof(g1_interfaces__action__ExecutionMotion_SendGoal_Request), allocator.state);
  if (!msg) {
    return NULL;
  }
  memset(msg, 0, sizeof(g1_interfaces__action__ExecutionMotion_SendGoal_Request));
  bool success = g1_interfaces__action__ExecutionMotion_SendGoal_Request__init(msg);
  if (!success) {
    allocator.deallocate(msg, allocator.state);
    return NULL;
  }
  return msg;
}

void
g1_interfaces__action__ExecutionMotion_SendGoal_Request__destroy(g1_interfaces__action__ExecutionMotion_SendGoal_Request * msg)
{
  rcutils_allocator_t allocator = rcutils_get_default_allocator();
  if (msg) {
    g1_interfaces__action__ExecutionMotion_SendGoal_Request__fini(msg);
  }
  allocator.deallocate(msg, allocator.state);
}


bool
g1_interfaces__action__ExecutionMotion_SendGoal_Request__Sequence__init(g1_interfaces__action__ExecutionMotion_SendGoal_Request__Sequence * array, size_t size)
{
  if (!array) {
    return false;
  }
  rcutils_allocator_t allocator = rcutils_get_default_allocator();
  g1_interfaces__action__ExecutionMotion_SendGoal_Request * data = NULL;

  if (size) {
    data = (g1_interfaces__action__ExecutionMotion_SendGoal_Request *)allocator.zero_allocate(size, sizeof(g1_interfaces__action__ExecutionMotion_SendGoal_Request), allocator.state);
    if (!data) {
      return false;
    }
    // initialize all array elements
    size_t i;
    for (i = 0; i < size; ++i) {
      bool success = g1_interfaces__action__ExecutionMotion_SendGoal_Request__init(&data[i]);
      if (!success) {
        break;
      }
    }
    if (i < size) {
      // if initialization failed finalize the already initialized array elements
      for (; i > 0; --i) {
        g1_interfaces__action__ExecutionMotion_SendGoal_Request__fini(&data[i - 1]);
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
g1_interfaces__action__ExecutionMotion_SendGoal_Request__Sequence__fini(g1_interfaces__action__ExecutionMotion_SendGoal_Request__Sequence * array)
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
      g1_interfaces__action__ExecutionMotion_SendGoal_Request__fini(&array->data[i]);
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

g1_interfaces__action__ExecutionMotion_SendGoal_Request__Sequence *
g1_interfaces__action__ExecutionMotion_SendGoal_Request__Sequence__create(size_t size)
{
  rcutils_allocator_t allocator = rcutils_get_default_allocator();
  g1_interfaces__action__ExecutionMotion_SendGoal_Request__Sequence * array = (g1_interfaces__action__ExecutionMotion_SendGoal_Request__Sequence *)allocator.allocate(sizeof(g1_interfaces__action__ExecutionMotion_SendGoal_Request__Sequence), allocator.state);
  if (!array) {
    return NULL;
  }
  bool success = g1_interfaces__action__ExecutionMotion_SendGoal_Request__Sequence__init(array, size);
  if (!success) {
    allocator.deallocate(array, allocator.state);
    return NULL;
  }
  return array;
}

void
g1_interfaces__action__ExecutionMotion_SendGoal_Request__Sequence__destroy(g1_interfaces__action__ExecutionMotion_SendGoal_Request__Sequence * array)
{
  rcutils_allocator_t allocator = rcutils_get_default_allocator();
  if (array) {
    g1_interfaces__action__ExecutionMotion_SendGoal_Request__Sequence__fini(array);
  }
  allocator.deallocate(array, allocator.state);
}

bool
g1_interfaces__action__ExecutionMotion_SendGoal_Request__Sequence__are_equal(const g1_interfaces__action__ExecutionMotion_SendGoal_Request__Sequence * lhs, const g1_interfaces__action__ExecutionMotion_SendGoal_Request__Sequence * rhs)
{
  if (!lhs || !rhs) {
    return false;
  }
  if (lhs->size != rhs->size) {
    return false;
  }
  for (size_t i = 0; i < lhs->size; ++i) {
    if (!g1_interfaces__action__ExecutionMotion_SendGoal_Request__are_equal(&(lhs->data[i]), &(rhs->data[i]))) {
      return false;
    }
  }
  return true;
}

bool
g1_interfaces__action__ExecutionMotion_SendGoal_Request__Sequence__copy(
  const g1_interfaces__action__ExecutionMotion_SendGoal_Request__Sequence * input,
  g1_interfaces__action__ExecutionMotion_SendGoal_Request__Sequence * output)
{
  if (!input || !output) {
    return false;
  }
  if (output->capacity < input->size) {
    const size_t allocation_size =
      input->size * sizeof(g1_interfaces__action__ExecutionMotion_SendGoal_Request);
    rcutils_allocator_t allocator = rcutils_get_default_allocator();
    g1_interfaces__action__ExecutionMotion_SendGoal_Request * data =
      (g1_interfaces__action__ExecutionMotion_SendGoal_Request *)allocator.reallocate(
      output->data, allocation_size, allocator.state);
    if (!data) {
      return false;
    }
    // If reallocation succeeded, memory may or may not have been moved
    // to fulfill the allocation request, invalidating output->data.
    output->data = data;
    for (size_t i = output->capacity; i < input->size; ++i) {
      if (!g1_interfaces__action__ExecutionMotion_SendGoal_Request__init(&output->data[i])) {
        // If initialization of any new item fails, roll back
        // all previously initialized items. Existing items
        // in output are to be left unmodified.
        for (; i-- > output->capacity; ) {
          g1_interfaces__action__ExecutionMotion_SendGoal_Request__fini(&output->data[i]);
        }
        return false;
      }
    }
    output->capacity = input->size;
  }
  output->size = input->size;
  for (size_t i = 0; i < input->size; ++i) {
    if (!g1_interfaces__action__ExecutionMotion_SendGoal_Request__copy(
        &(input->data[i]), &(output->data[i])))
    {
      return false;
    }
  }
  return true;
}


// Include directives for member types
// Member `stamp`
#include "builtin_interfaces/msg/detail/time__functions.h"

bool
g1_interfaces__action__ExecutionMotion_SendGoal_Response__init(g1_interfaces__action__ExecutionMotion_SendGoal_Response * msg)
{
  if (!msg) {
    return false;
  }
  // accepted
  // stamp
  if (!builtin_interfaces__msg__Time__init(&msg->stamp)) {
    g1_interfaces__action__ExecutionMotion_SendGoal_Response__fini(msg);
    return false;
  }
  return true;
}

void
g1_interfaces__action__ExecutionMotion_SendGoal_Response__fini(g1_interfaces__action__ExecutionMotion_SendGoal_Response * msg)
{
  if (!msg) {
    return;
  }
  // accepted
  // stamp
  builtin_interfaces__msg__Time__fini(&msg->stamp);
}

bool
g1_interfaces__action__ExecutionMotion_SendGoal_Response__are_equal(const g1_interfaces__action__ExecutionMotion_SendGoal_Response * lhs, const g1_interfaces__action__ExecutionMotion_SendGoal_Response * rhs)
{
  if (!lhs || !rhs) {
    return false;
  }
  // accepted
  if (lhs->accepted != rhs->accepted) {
    return false;
  }
  // stamp
  if (!builtin_interfaces__msg__Time__are_equal(
      &(lhs->stamp), &(rhs->stamp)))
  {
    return false;
  }
  return true;
}

bool
g1_interfaces__action__ExecutionMotion_SendGoal_Response__copy(
  const g1_interfaces__action__ExecutionMotion_SendGoal_Response * input,
  g1_interfaces__action__ExecutionMotion_SendGoal_Response * output)
{
  if (!input || !output) {
    return false;
  }
  // accepted
  output->accepted = input->accepted;
  // stamp
  if (!builtin_interfaces__msg__Time__copy(
      &(input->stamp), &(output->stamp)))
  {
    return false;
  }
  return true;
}

g1_interfaces__action__ExecutionMotion_SendGoal_Response *
g1_interfaces__action__ExecutionMotion_SendGoal_Response__create()
{
  rcutils_allocator_t allocator = rcutils_get_default_allocator();
  g1_interfaces__action__ExecutionMotion_SendGoal_Response * msg = (g1_interfaces__action__ExecutionMotion_SendGoal_Response *)allocator.allocate(sizeof(g1_interfaces__action__ExecutionMotion_SendGoal_Response), allocator.state);
  if (!msg) {
    return NULL;
  }
  memset(msg, 0, sizeof(g1_interfaces__action__ExecutionMotion_SendGoal_Response));
  bool success = g1_interfaces__action__ExecutionMotion_SendGoal_Response__init(msg);
  if (!success) {
    allocator.deallocate(msg, allocator.state);
    return NULL;
  }
  return msg;
}

void
g1_interfaces__action__ExecutionMotion_SendGoal_Response__destroy(g1_interfaces__action__ExecutionMotion_SendGoal_Response * msg)
{
  rcutils_allocator_t allocator = rcutils_get_default_allocator();
  if (msg) {
    g1_interfaces__action__ExecutionMotion_SendGoal_Response__fini(msg);
  }
  allocator.deallocate(msg, allocator.state);
}


bool
g1_interfaces__action__ExecutionMotion_SendGoal_Response__Sequence__init(g1_interfaces__action__ExecutionMotion_SendGoal_Response__Sequence * array, size_t size)
{
  if (!array) {
    return false;
  }
  rcutils_allocator_t allocator = rcutils_get_default_allocator();
  g1_interfaces__action__ExecutionMotion_SendGoal_Response * data = NULL;

  if (size) {
    data = (g1_interfaces__action__ExecutionMotion_SendGoal_Response *)allocator.zero_allocate(size, sizeof(g1_interfaces__action__ExecutionMotion_SendGoal_Response), allocator.state);
    if (!data) {
      return false;
    }
    // initialize all array elements
    size_t i;
    for (i = 0; i < size; ++i) {
      bool success = g1_interfaces__action__ExecutionMotion_SendGoal_Response__init(&data[i]);
      if (!success) {
        break;
      }
    }
    if (i < size) {
      // if initialization failed finalize the already initialized array elements
      for (; i > 0; --i) {
        g1_interfaces__action__ExecutionMotion_SendGoal_Response__fini(&data[i - 1]);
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
g1_interfaces__action__ExecutionMotion_SendGoal_Response__Sequence__fini(g1_interfaces__action__ExecutionMotion_SendGoal_Response__Sequence * array)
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
      g1_interfaces__action__ExecutionMotion_SendGoal_Response__fini(&array->data[i]);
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

g1_interfaces__action__ExecutionMotion_SendGoal_Response__Sequence *
g1_interfaces__action__ExecutionMotion_SendGoal_Response__Sequence__create(size_t size)
{
  rcutils_allocator_t allocator = rcutils_get_default_allocator();
  g1_interfaces__action__ExecutionMotion_SendGoal_Response__Sequence * array = (g1_interfaces__action__ExecutionMotion_SendGoal_Response__Sequence *)allocator.allocate(sizeof(g1_interfaces__action__ExecutionMotion_SendGoal_Response__Sequence), allocator.state);
  if (!array) {
    return NULL;
  }
  bool success = g1_interfaces__action__ExecutionMotion_SendGoal_Response__Sequence__init(array, size);
  if (!success) {
    allocator.deallocate(array, allocator.state);
    return NULL;
  }
  return array;
}

void
g1_interfaces__action__ExecutionMotion_SendGoal_Response__Sequence__destroy(g1_interfaces__action__ExecutionMotion_SendGoal_Response__Sequence * array)
{
  rcutils_allocator_t allocator = rcutils_get_default_allocator();
  if (array) {
    g1_interfaces__action__ExecutionMotion_SendGoal_Response__Sequence__fini(array);
  }
  allocator.deallocate(array, allocator.state);
}

bool
g1_interfaces__action__ExecutionMotion_SendGoal_Response__Sequence__are_equal(const g1_interfaces__action__ExecutionMotion_SendGoal_Response__Sequence * lhs, const g1_interfaces__action__ExecutionMotion_SendGoal_Response__Sequence * rhs)
{
  if (!lhs || !rhs) {
    return false;
  }
  if (lhs->size != rhs->size) {
    return false;
  }
  for (size_t i = 0; i < lhs->size; ++i) {
    if (!g1_interfaces__action__ExecutionMotion_SendGoal_Response__are_equal(&(lhs->data[i]), &(rhs->data[i]))) {
      return false;
    }
  }
  return true;
}

bool
g1_interfaces__action__ExecutionMotion_SendGoal_Response__Sequence__copy(
  const g1_interfaces__action__ExecutionMotion_SendGoal_Response__Sequence * input,
  g1_interfaces__action__ExecutionMotion_SendGoal_Response__Sequence * output)
{
  if (!input || !output) {
    return false;
  }
  if (output->capacity < input->size) {
    const size_t allocation_size =
      input->size * sizeof(g1_interfaces__action__ExecutionMotion_SendGoal_Response);
    rcutils_allocator_t allocator = rcutils_get_default_allocator();
    g1_interfaces__action__ExecutionMotion_SendGoal_Response * data =
      (g1_interfaces__action__ExecutionMotion_SendGoal_Response *)allocator.reallocate(
      output->data, allocation_size, allocator.state);
    if (!data) {
      return false;
    }
    // If reallocation succeeded, memory may or may not have been moved
    // to fulfill the allocation request, invalidating output->data.
    output->data = data;
    for (size_t i = output->capacity; i < input->size; ++i) {
      if (!g1_interfaces__action__ExecutionMotion_SendGoal_Response__init(&output->data[i])) {
        // If initialization of any new item fails, roll back
        // all previously initialized items. Existing items
        // in output are to be left unmodified.
        for (; i-- > output->capacity; ) {
          g1_interfaces__action__ExecutionMotion_SendGoal_Response__fini(&output->data[i]);
        }
        return false;
      }
    }
    output->capacity = input->size;
  }
  output->size = input->size;
  for (size_t i = 0; i < input->size; ++i) {
    if (!g1_interfaces__action__ExecutionMotion_SendGoal_Response__copy(
        &(input->data[i]), &(output->data[i])))
    {
      return false;
    }
  }
  return true;
}


// Include directives for member types
// Member `goal_id`
// already included above
// #include "unique_identifier_msgs/msg/detail/uuid__functions.h"

bool
g1_interfaces__action__ExecutionMotion_GetResult_Request__init(g1_interfaces__action__ExecutionMotion_GetResult_Request * msg)
{
  if (!msg) {
    return false;
  }
  // goal_id
  if (!unique_identifier_msgs__msg__UUID__init(&msg->goal_id)) {
    g1_interfaces__action__ExecutionMotion_GetResult_Request__fini(msg);
    return false;
  }
  return true;
}

void
g1_interfaces__action__ExecutionMotion_GetResult_Request__fini(g1_interfaces__action__ExecutionMotion_GetResult_Request * msg)
{
  if (!msg) {
    return;
  }
  // goal_id
  unique_identifier_msgs__msg__UUID__fini(&msg->goal_id);
}

bool
g1_interfaces__action__ExecutionMotion_GetResult_Request__are_equal(const g1_interfaces__action__ExecutionMotion_GetResult_Request * lhs, const g1_interfaces__action__ExecutionMotion_GetResult_Request * rhs)
{
  if (!lhs || !rhs) {
    return false;
  }
  // goal_id
  if (!unique_identifier_msgs__msg__UUID__are_equal(
      &(lhs->goal_id), &(rhs->goal_id)))
  {
    return false;
  }
  return true;
}

bool
g1_interfaces__action__ExecutionMotion_GetResult_Request__copy(
  const g1_interfaces__action__ExecutionMotion_GetResult_Request * input,
  g1_interfaces__action__ExecutionMotion_GetResult_Request * output)
{
  if (!input || !output) {
    return false;
  }
  // goal_id
  if (!unique_identifier_msgs__msg__UUID__copy(
      &(input->goal_id), &(output->goal_id)))
  {
    return false;
  }
  return true;
}

g1_interfaces__action__ExecutionMotion_GetResult_Request *
g1_interfaces__action__ExecutionMotion_GetResult_Request__create()
{
  rcutils_allocator_t allocator = rcutils_get_default_allocator();
  g1_interfaces__action__ExecutionMotion_GetResult_Request * msg = (g1_interfaces__action__ExecutionMotion_GetResult_Request *)allocator.allocate(sizeof(g1_interfaces__action__ExecutionMotion_GetResult_Request), allocator.state);
  if (!msg) {
    return NULL;
  }
  memset(msg, 0, sizeof(g1_interfaces__action__ExecutionMotion_GetResult_Request));
  bool success = g1_interfaces__action__ExecutionMotion_GetResult_Request__init(msg);
  if (!success) {
    allocator.deallocate(msg, allocator.state);
    return NULL;
  }
  return msg;
}

void
g1_interfaces__action__ExecutionMotion_GetResult_Request__destroy(g1_interfaces__action__ExecutionMotion_GetResult_Request * msg)
{
  rcutils_allocator_t allocator = rcutils_get_default_allocator();
  if (msg) {
    g1_interfaces__action__ExecutionMotion_GetResult_Request__fini(msg);
  }
  allocator.deallocate(msg, allocator.state);
}


bool
g1_interfaces__action__ExecutionMotion_GetResult_Request__Sequence__init(g1_interfaces__action__ExecutionMotion_GetResult_Request__Sequence * array, size_t size)
{
  if (!array) {
    return false;
  }
  rcutils_allocator_t allocator = rcutils_get_default_allocator();
  g1_interfaces__action__ExecutionMotion_GetResult_Request * data = NULL;

  if (size) {
    data = (g1_interfaces__action__ExecutionMotion_GetResult_Request *)allocator.zero_allocate(size, sizeof(g1_interfaces__action__ExecutionMotion_GetResult_Request), allocator.state);
    if (!data) {
      return false;
    }
    // initialize all array elements
    size_t i;
    for (i = 0; i < size; ++i) {
      bool success = g1_interfaces__action__ExecutionMotion_GetResult_Request__init(&data[i]);
      if (!success) {
        break;
      }
    }
    if (i < size) {
      // if initialization failed finalize the already initialized array elements
      for (; i > 0; --i) {
        g1_interfaces__action__ExecutionMotion_GetResult_Request__fini(&data[i - 1]);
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
g1_interfaces__action__ExecutionMotion_GetResult_Request__Sequence__fini(g1_interfaces__action__ExecutionMotion_GetResult_Request__Sequence * array)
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
      g1_interfaces__action__ExecutionMotion_GetResult_Request__fini(&array->data[i]);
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

g1_interfaces__action__ExecutionMotion_GetResult_Request__Sequence *
g1_interfaces__action__ExecutionMotion_GetResult_Request__Sequence__create(size_t size)
{
  rcutils_allocator_t allocator = rcutils_get_default_allocator();
  g1_interfaces__action__ExecutionMotion_GetResult_Request__Sequence * array = (g1_interfaces__action__ExecutionMotion_GetResult_Request__Sequence *)allocator.allocate(sizeof(g1_interfaces__action__ExecutionMotion_GetResult_Request__Sequence), allocator.state);
  if (!array) {
    return NULL;
  }
  bool success = g1_interfaces__action__ExecutionMotion_GetResult_Request__Sequence__init(array, size);
  if (!success) {
    allocator.deallocate(array, allocator.state);
    return NULL;
  }
  return array;
}

void
g1_interfaces__action__ExecutionMotion_GetResult_Request__Sequence__destroy(g1_interfaces__action__ExecutionMotion_GetResult_Request__Sequence * array)
{
  rcutils_allocator_t allocator = rcutils_get_default_allocator();
  if (array) {
    g1_interfaces__action__ExecutionMotion_GetResult_Request__Sequence__fini(array);
  }
  allocator.deallocate(array, allocator.state);
}

bool
g1_interfaces__action__ExecutionMotion_GetResult_Request__Sequence__are_equal(const g1_interfaces__action__ExecutionMotion_GetResult_Request__Sequence * lhs, const g1_interfaces__action__ExecutionMotion_GetResult_Request__Sequence * rhs)
{
  if (!lhs || !rhs) {
    return false;
  }
  if (lhs->size != rhs->size) {
    return false;
  }
  for (size_t i = 0; i < lhs->size; ++i) {
    if (!g1_interfaces__action__ExecutionMotion_GetResult_Request__are_equal(&(lhs->data[i]), &(rhs->data[i]))) {
      return false;
    }
  }
  return true;
}

bool
g1_interfaces__action__ExecutionMotion_GetResult_Request__Sequence__copy(
  const g1_interfaces__action__ExecutionMotion_GetResult_Request__Sequence * input,
  g1_interfaces__action__ExecutionMotion_GetResult_Request__Sequence * output)
{
  if (!input || !output) {
    return false;
  }
  if (output->capacity < input->size) {
    const size_t allocation_size =
      input->size * sizeof(g1_interfaces__action__ExecutionMotion_GetResult_Request);
    rcutils_allocator_t allocator = rcutils_get_default_allocator();
    g1_interfaces__action__ExecutionMotion_GetResult_Request * data =
      (g1_interfaces__action__ExecutionMotion_GetResult_Request *)allocator.reallocate(
      output->data, allocation_size, allocator.state);
    if (!data) {
      return false;
    }
    // If reallocation succeeded, memory may or may not have been moved
    // to fulfill the allocation request, invalidating output->data.
    output->data = data;
    for (size_t i = output->capacity; i < input->size; ++i) {
      if (!g1_interfaces__action__ExecutionMotion_GetResult_Request__init(&output->data[i])) {
        // If initialization of any new item fails, roll back
        // all previously initialized items. Existing items
        // in output are to be left unmodified.
        for (; i-- > output->capacity; ) {
          g1_interfaces__action__ExecutionMotion_GetResult_Request__fini(&output->data[i]);
        }
        return false;
      }
    }
    output->capacity = input->size;
  }
  output->size = input->size;
  for (size_t i = 0; i < input->size; ++i) {
    if (!g1_interfaces__action__ExecutionMotion_GetResult_Request__copy(
        &(input->data[i]), &(output->data[i])))
    {
      return false;
    }
  }
  return true;
}


// Include directives for member types
// Member `result`
// already included above
// #include "g1_interfaces/action/detail/execution_motion__functions.h"

bool
g1_interfaces__action__ExecutionMotion_GetResult_Response__init(g1_interfaces__action__ExecutionMotion_GetResult_Response * msg)
{
  if (!msg) {
    return false;
  }
  // status
  // result
  if (!g1_interfaces__action__ExecutionMotion_Result__init(&msg->result)) {
    g1_interfaces__action__ExecutionMotion_GetResult_Response__fini(msg);
    return false;
  }
  return true;
}

void
g1_interfaces__action__ExecutionMotion_GetResult_Response__fini(g1_interfaces__action__ExecutionMotion_GetResult_Response * msg)
{
  if (!msg) {
    return;
  }
  // status
  // result
  g1_interfaces__action__ExecutionMotion_Result__fini(&msg->result);
}

bool
g1_interfaces__action__ExecutionMotion_GetResult_Response__are_equal(const g1_interfaces__action__ExecutionMotion_GetResult_Response * lhs, const g1_interfaces__action__ExecutionMotion_GetResult_Response * rhs)
{
  if (!lhs || !rhs) {
    return false;
  }
  // status
  if (lhs->status != rhs->status) {
    return false;
  }
  // result
  if (!g1_interfaces__action__ExecutionMotion_Result__are_equal(
      &(lhs->result), &(rhs->result)))
  {
    return false;
  }
  return true;
}

bool
g1_interfaces__action__ExecutionMotion_GetResult_Response__copy(
  const g1_interfaces__action__ExecutionMotion_GetResult_Response * input,
  g1_interfaces__action__ExecutionMotion_GetResult_Response * output)
{
  if (!input || !output) {
    return false;
  }
  // status
  output->status = input->status;
  // result
  if (!g1_interfaces__action__ExecutionMotion_Result__copy(
      &(input->result), &(output->result)))
  {
    return false;
  }
  return true;
}

g1_interfaces__action__ExecutionMotion_GetResult_Response *
g1_interfaces__action__ExecutionMotion_GetResult_Response__create()
{
  rcutils_allocator_t allocator = rcutils_get_default_allocator();
  g1_interfaces__action__ExecutionMotion_GetResult_Response * msg = (g1_interfaces__action__ExecutionMotion_GetResult_Response *)allocator.allocate(sizeof(g1_interfaces__action__ExecutionMotion_GetResult_Response), allocator.state);
  if (!msg) {
    return NULL;
  }
  memset(msg, 0, sizeof(g1_interfaces__action__ExecutionMotion_GetResult_Response));
  bool success = g1_interfaces__action__ExecutionMotion_GetResult_Response__init(msg);
  if (!success) {
    allocator.deallocate(msg, allocator.state);
    return NULL;
  }
  return msg;
}

void
g1_interfaces__action__ExecutionMotion_GetResult_Response__destroy(g1_interfaces__action__ExecutionMotion_GetResult_Response * msg)
{
  rcutils_allocator_t allocator = rcutils_get_default_allocator();
  if (msg) {
    g1_interfaces__action__ExecutionMotion_GetResult_Response__fini(msg);
  }
  allocator.deallocate(msg, allocator.state);
}


bool
g1_interfaces__action__ExecutionMotion_GetResult_Response__Sequence__init(g1_interfaces__action__ExecutionMotion_GetResult_Response__Sequence * array, size_t size)
{
  if (!array) {
    return false;
  }
  rcutils_allocator_t allocator = rcutils_get_default_allocator();
  g1_interfaces__action__ExecutionMotion_GetResult_Response * data = NULL;

  if (size) {
    data = (g1_interfaces__action__ExecutionMotion_GetResult_Response *)allocator.zero_allocate(size, sizeof(g1_interfaces__action__ExecutionMotion_GetResult_Response), allocator.state);
    if (!data) {
      return false;
    }
    // initialize all array elements
    size_t i;
    for (i = 0; i < size; ++i) {
      bool success = g1_interfaces__action__ExecutionMotion_GetResult_Response__init(&data[i]);
      if (!success) {
        break;
      }
    }
    if (i < size) {
      // if initialization failed finalize the already initialized array elements
      for (; i > 0; --i) {
        g1_interfaces__action__ExecutionMotion_GetResult_Response__fini(&data[i - 1]);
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
g1_interfaces__action__ExecutionMotion_GetResult_Response__Sequence__fini(g1_interfaces__action__ExecutionMotion_GetResult_Response__Sequence * array)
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
      g1_interfaces__action__ExecutionMotion_GetResult_Response__fini(&array->data[i]);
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

g1_interfaces__action__ExecutionMotion_GetResult_Response__Sequence *
g1_interfaces__action__ExecutionMotion_GetResult_Response__Sequence__create(size_t size)
{
  rcutils_allocator_t allocator = rcutils_get_default_allocator();
  g1_interfaces__action__ExecutionMotion_GetResult_Response__Sequence * array = (g1_interfaces__action__ExecutionMotion_GetResult_Response__Sequence *)allocator.allocate(sizeof(g1_interfaces__action__ExecutionMotion_GetResult_Response__Sequence), allocator.state);
  if (!array) {
    return NULL;
  }
  bool success = g1_interfaces__action__ExecutionMotion_GetResult_Response__Sequence__init(array, size);
  if (!success) {
    allocator.deallocate(array, allocator.state);
    return NULL;
  }
  return array;
}

void
g1_interfaces__action__ExecutionMotion_GetResult_Response__Sequence__destroy(g1_interfaces__action__ExecutionMotion_GetResult_Response__Sequence * array)
{
  rcutils_allocator_t allocator = rcutils_get_default_allocator();
  if (array) {
    g1_interfaces__action__ExecutionMotion_GetResult_Response__Sequence__fini(array);
  }
  allocator.deallocate(array, allocator.state);
}

bool
g1_interfaces__action__ExecutionMotion_GetResult_Response__Sequence__are_equal(const g1_interfaces__action__ExecutionMotion_GetResult_Response__Sequence * lhs, const g1_interfaces__action__ExecutionMotion_GetResult_Response__Sequence * rhs)
{
  if (!lhs || !rhs) {
    return false;
  }
  if (lhs->size != rhs->size) {
    return false;
  }
  for (size_t i = 0; i < lhs->size; ++i) {
    if (!g1_interfaces__action__ExecutionMotion_GetResult_Response__are_equal(&(lhs->data[i]), &(rhs->data[i]))) {
      return false;
    }
  }
  return true;
}

bool
g1_interfaces__action__ExecutionMotion_GetResult_Response__Sequence__copy(
  const g1_interfaces__action__ExecutionMotion_GetResult_Response__Sequence * input,
  g1_interfaces__action__ExecutionMotion_GetResult_Response__Sequence * output)
{
  if (!input || !output) {
    return false;
  }
  if (output->capacity < input->size) {
    const size_t allocation_size =
      input->size * sizeof(g1_interfaces__action__ExecutionMotion_GetResult_Response);
    rcutils_allocator_t allocator = rcutils_get_default_allocator();
    g1_interfaces__action__ExecutionMotion_GetResult_Response * data =
      (g1_interfaces__action__ExecutionMotion_GetResult_Response *)allocator.reallocate(
      output->data, allocation_size, allocator.state);
    if (!data) {
      return false;
    }
    // If reallocation succeeded, memory may or may not have been moved
    // to fulfill the allocation request, invalidating output->data.
    output->data = data;
    for (size_t i = output->capacity; i < input->size; ++i) {
      if (!g1_interfaces__action__ExecutionMotion_GetResult_Response__init(&output->data[i])) {
        // If initialization of any new item fails, roll back
        // all previously initialized items. Existing items
        // in output are to be left unmodified.
        for (; i-- > output->capacity; ) {
          g1_interfaces__action__ExecutionMotion_GetResult_Response__fini(&output->data[i]);
        }
        return false;
      }
    }
    output->capacity = input->size;
  }
  output->size = input->size;
  for (size_t i = 0; i < input->size; ++i) {
    if (!g1_interfaces__action__ExecutionMotion_GetResult_Response__copy(
        &(input->data[i]), &(output->data[i])))
    {
      return false;
    }
  }
  return true;
}


// Include directives for member types
// Member `goal_id`
// already included above
// #include "unique_identifier_msgs/msg/detail/uuid__functions.h"
// Member `feedback`
// already included above
// #include "g1_interfaces/action/detail/execution_motion__functions.h"

bool
g1_interfaces__action__ExecutionMotion_FeedbackMessage__init(g1_interfaces__action__ExecutionMotion_FeedbackMessage * msg)
{
  if (!msg) {
    return false;
  }
  // goal_id
  if (!unique_identifier_msgs__msg__UUID__init(&msg->goal_id)) {
    g1_interfaces__action__ExecutionMotion_FeedbackMessage__fini(msg);
    return false;
  }
  // feedback
  if (!g1_interfaces__action__ExecutionMotion_Feedback__init(&msg->feedback)) {
    g1_interfaces__action__ExecutionMotion_FeedbackMessage__fini(msg);
    return false;
  }
  return true;
}

void
g1_interfaces__action__ExecutionMotion_FeedbackMessage__fini(g1_interfaces__action__ExecutionMotion_FeedbackMessage * msg)
{
  if (!msg) {
    return;
  }
  // goal_id
  unique_identifier_msgs__msg__UUID__fini(&msg->goal_id);
  // feedback
  g1_interfaces__action__ExecutionMotion_Feedback__fini(&msg->feedback);
}

bool
g1_interfaces__action__ExecutionMotion_FeedbackMessage__are_equal(const g1_interfaces__action__ExecutionMotion_FeedbackMessage * lhs, const g1_interfaces__action__ExecutionMotion_FeedbackMessage * rhs)
{
  if (!lhs || !rhs) {
    return false;
  }
  // goal_id
  if (!unique_identifier_msgs__msg__UUID__are_equal(
      &(lhs->goal_id), &(rhs->goal_id)))
  {
    return false;
  }
  // feedback
  if (!g1_interfaces__action__ExecutionMotion_Feedback__are_equal(
      &(lhs->feedback), &(rhs->feedback)))
  {
    return false;
  }
  return true;
}

bool
g1_interfaces__action__ExecutionMotion_FeedbackMessage__copy(
  const g1_interfaces__action__ExecutionMotion_FeedbackMessage * input,
  g1_interfaces__action__ExecutionMotion_FeedbackMessage * output)
{
  if (!input || !output) {
    return false;
  }
  // goal_id
  if (!unique_identifier_msgs__msg__UUID__copy(
      &(input->goal_id), &(output->goal_id)))
  {
    return false;
  }
  // feedback
  if (!g1_interfaces__action__ExecutionMotion_Feedback__copy(
      &(input->feedback), &(output->feedback)))
  {
    return false;
  }
  return true;
}

g1_interfaces__action__ExecutionMotion_FeedbackMessage *
g1_interfaces__action__ExecutionMotion_FeedbackMessage__create()
{
  rcutils_allocator_t allocator = rcutils_get_default_allocator();
  g1_interfaces__action__ExecutionMotion_FeedbackMessage * msg = (g1_interfaces__action__ExecutionMotion_FeedbackMessage *)allocator.allocate(sizeof(g1_interfaces__action__ExecutionMotion_FeedbackMessage), allocator.state);
  if (!msg) {
    return NULL;
  }
  memset(msg, 0, sizeof(g1_interfaces__action__ExecutionMotion_FeedbackMessage));
  bool success = g1_interfaces__action__ExecutionMotion_FeedbackMessage__init(msg);
  if (!success) {
    allocator.deallocate(msg, allocator.state);
    return NULL;
  }
  return msg;
}

void
g1_interfaces__action__ExecutionMotion_FeedbackMessage__destroy(g1_interfaces__action__ExecutionMotion_FeedbackMessage * msg)
{
  rcutils_allocator_t allocator = rcutils_get_default_allocator();
  if (msg) {
    g1_interfaces__action__ExecutionMotion_FeedbackMessage__fini(msg);
  }
  allocator.deallocate(msg, allocator.state);
}


bool
g1_interfaces__action__ExecutionMotion_FeedbackMessage__Sequence__init(g1_interfaces__action__ExecutionMotion_FeedbackMessage__Sequence * array, size_t size)
{
  if (!array) {
    return false;
  }
  rcutils_allocator_t allocator = rcutils_get_default_allocator();
  g1_interfaces__action__ExecutionMotion_FeedbackMessage * data = NULL;

  if (size) {
    data = (g1_interfaces__action__ExecutionMotion_FeedbackMessage *)allocator.zero_allocate(size, sizeof(g1_interfaces__action__ExecutionMotion_FeedbackMessage), allocator.state);
    if (!data) {
      return false;
    }
    // initialize all array elements
    size_t i;
    for (i = 0; i < size; ++i) {
      bool success = g1_interfaces__action__ExecutionMotion_FeedbackMessage__init(&data[i]);
      if (!success) {
        break;
      }
    }
    if (i < size) {
      // if initialization failed finalize the already initialized array elements
      for (; i > 0; --i) {
        g1_interfaces__action__ExecutionMotion_FeedbackMessage__fini(&data[i - 1]);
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
g1_interfaces__action__ExecutionMotion_FeedbackMessage__Sequence__fini(g1_interfaces__action__ExecutionMotion_FeedbackMessage__Sequence * array)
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
      g1_interfaces__action__ExecutionMotion_FeedbackMessage__fini(&array->data[i]);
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

g1_interfaces__action__ExecutionMotion_FeedbackMessage__Sequence *
g1_interfaces__action__ExecutionMotion_FeedbackMessage__Sequence__create(size_t size)
{
  rcutils_allocator_t allocator = rcutils_get_default_allocator();
  g1_interfaces__action__ExecutionMotion_FeedbackMessage__Sequence * array = (g1_interfaces__action__ExecutionMotion_FeedbackMessage__Sequence *)allocator.allocate(sizeof(g1_interfaces__action__ExecutionMotion_FeedbackMessage__Sequence), allocator.state);
  if (!array) {
    return NULL;
  }
  bool success = g1_interfaces__action__ExecutionMotion_FeedbackMessage__Sequence__init(array, size);
  if (!success) {
    allocator.deallocate(array, allocator.state);
    return NULL;
  }
  return array;
}

void
g1_interfaces__action__ExecutionMotion_FeedbackMessage__Sequence__destroy(g1_interfaces__action__ExecutionMotion_FeedbackMessage__Sequence * array)
{
  rcutils_allocator_t allocator = rcutils_get_default_allocator();
  if (array) {
    g1_interfaces__action__ExecutionMotion_FeedbackMessage__Sequence__fini(array);
  }
  allocator.deallocate(array, allocator.state);
}

bool
g1_interfaces__action__ExecutionMotion_FeedbackMessage__Sequence__are_equal(const g1_interfaces__action__ExecutionMotion_FeedbackMessage__Sequence * lhs, const g1_interfaces__action__ExecutionMotion_FeedbackMessage__Sequence * rhs)
{
  if (!lhs || !rhs) {
    return false;
  }
  if (lhs->size != rhs->size) {
    return false;
  }
  for (size_t i = 0; i < lhs->size; ++i) {
    if (!g1_interfaces__action__ExecutionMotion_FeedbackMessage__are_equal(&(lhs->data[i]), &(rhs->data[i]))) {
      return false;
    }
  }
  return true;
}

bool
g1_interfaces__action__ExecutionMotion_FeedbackMessage__Sequence__copy(
  const g1_interfaces__action__ExecutionMotion_FeedbackMessage__Sequence * input,
  g1_interfaces__action__ExecutionMotion_FeedbackMessage__Sequence * output)
{
  if (!input || !output) {
    return false;
  }
  if (output->capacity < input->size) {
    const size_t allocation_size =
      input->size * sizeof(g1_interfaces__action__ExecutionMotion_FeedbackMessage);
    rcutils_allocator_t allocator = rcutils_get_default_allocator();
    g1_interfaces__action__ExecutionMotion_FeedbackMessage * data =
      (g1_interfaces__action__ExecutionMotion_FeedbackMessage *)allocator.reallocate(
      output->data, allocation_size, allocator.state);
    if (!data) {
      return false;
    }
    // If reallocation succeeded, memory may or may not have been moved
    // to fulfill the allocation request, invalidating output->data.
    output->data = data;
    for (size_t i = output->capacity; i < input->size; ++i) {
      if (!g1_interfaces__action__ExecutionMotion_FeedbackMessage__init(&output->data[i])) {
        // If initialization of any new item fails, roll back
        // all previously initialized items. Existing items
        // in output are to be left unmodified.
        for (; i-- > output->capacity; ) {
          g1_interfaces__action__ExecutionMotion_FeedbackMessage__fini(&output->data[i]);
        }
        return false;
      }
    }
    output->capacity = input->size;
  }
  output->size = input->size;
  for (size_t i = 0; i < input->size; ++i) {
    if (!g1_interfaces__action__ExecutionMotion_FeedbackMessage__copy(
        &(input->data[i]), &(output->data[i])))
    {
      return false;
    }
  }
  return true;
}
