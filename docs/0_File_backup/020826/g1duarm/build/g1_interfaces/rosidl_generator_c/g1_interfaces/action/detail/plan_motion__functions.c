// generated from rosidl_generator_c/resource/idl__functions.c.em
// with input from g1_interfaces:action/PlanMotion.idl
// generated code does not contain a copyright notice
#include "g1_interfaces/action/detail/plan_motion__functions.h"

#include <assert.h>
#include <stdbool.h>
#include <stdlib.h>
#include <string.h>

#include "rcutils/allocator.h"


// Include directives for member types
// Member `header`
#include "std_msgs/msg/detail/header__functions.h"
// Member `action_info`
#include "g1_interfaces/msg/detail/action_info__functions.h"
// Member `action_comp`
#include "g1_interfaces/msg/detail/action_comp__functions.h"
// Member `plan_target`
#include "g1_interfaces/msg/detail/plan_target__functions.h"
// Member `arm_num`
#include "rosidl_runtime_c/string_functions.h"

bool
g1_interfaces__action__PlanMotion_Goal__init(g1_interfaces__action__PlanMotion_Goal * msg)
{
  if (!msg) {
    return false;
  }
  // header
  if (!std_msgs__msg__Header__init(&msg->header)) {
    g1_interfaces__action__PlanMotion_Goal__fini(msg);
    return false;
  }
  // action_info
  if (!g1_interfaces__msg__ActionInfo__init(&msg->action_info)) {
    g1_interfaces__action__PlanMotion_Goal__fini(msg);
    return false;
  }
  // action_comp
  if (!g1_interfaces__msg__ActionComp__init(&msg->action_comp)) {
    g1_interfaces__action__PlanMotion_Goal__fini(msg);
    return false;
  }
  // plan_target
  if (!g1_interfaces__msg__PlanTarget__Sequence__init(&msg->plan_target, 0)) {
    g1_interfaces__action__PlanMotion_Goal__fini(msg);
    return false;
  }
  // arm_num
  if (!rosidl_runtime_c__String__init(&msg->arm_num)) {
    g1_interfaces__action__PlanMotion_Goal__fini(msg);
    return false;
  }
  return true;
}

void
g1_interfaces__action__PlanMotion_Goal__fini(g1_interfaces__action__PlanMotion_Goal * msg)
{
  if (!msg) {
    return;
  }
  // header
  std_msgs__msg__Header__fini(&msg->header);
  // action_info
  g1_interfaces__msg__ActionInfo__fini(&msg->action_info);
  // action_comp
  g1_interfaces__msg__ActionComp__fini(&msg->action_comp);
  // plan_target
  g1_interfaces__msg__PlanTarget__Sequence__fini(&msg->plan_target);
  // arm_num
  rosidl_runtime_c__String__fini(&msg->arm_num);
}

bool
g1_interfaces__action__PlanMotion_Goal__are_equal(const g1_interfaces__action__PlanMotion_Goal * lhs, const g1_interfaces__action__PlanMotion_Goal * rhs)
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
  // plan_target
  if (!g1_interfaces__msg__PlanTarget__Sequence__are_equal(
      &(lhs->plan_target), &(rhs->plan_target)))
  {
    return false;
  }
  // arm_num
  if (!rosidl_runtime_c__String__are_equal(
      &(lhs->arm_num), &(rhs->arm_num)))
  {
    return false;
  }
  return true;
}

bool
g1_interfaces__action__PlanMotion_Goal__copy(
  const g1_interfaces__action__PlanMotion_Goal * input,
  g1_interfaces__action__PlanMotion_Goal * output)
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
  // plan_target
  if (!g1_interfaces__msg__PlanTarget__Sequence__copy(
      &(input->plan_target), &(output->plan_target)))
  {
    return false;
  }
  // arm_num
  if (!rosidl_runtime_c__String__copy(
      &(input->arm_num), &(output->arm_num)))
  {
    return false;
  }
  return true;
}

g1_interfaces__action__PlanMotion_Goal *
g1_interfaces__action__PlanMotion_Goal__create()
{
  rcutils_allocator_t allocator = rcutils_get_default_allocator();
  g1_interfaces__action__PlanMotion_Goal * msg = (g1_interfaces__action__PlanMotion_Goal *)allocator.allocate(sizeof(g1_interfaces__action__PlanMotion_Goal), allocator.state);
  if (!msg) {
    return NULL;
  }
  memset(msg, 0, sizeof(g1_interfaces__action__PlanMotion_Goal));
  bool success = g1_interfaces__action__PlanMotion_Goal__init(msg);
  if (!success) {
    allocator.deallocate(msg, allocator.state);
    return NULL;
  }
  return msg;
}

void
g1_interfaces__action__PlanMotion_Goal__destroy(g1_interfaces__action__PlanMotion_Goal * msg)
{
  rcutils_allocator_t allocator = rcutils_get_default_allocator();
  if (msg) {
    g1_interfaces__action__PlanMotion_Goal__fini(msg);
  }
  allocator.deallocate(msg, allocator.state);
}


bool
g1_interfaces__action__PlanMotion_Goal__Sequence__init(g1_interfaces__action__PlanMotion_Goal__Sequence * array, size_t size)
{
  if (!array) {
    return false;
  }
  rcutils_allocator_t allocator = rcutils_get_default_allocator();
  g1_interfaces__action__PlanMotion_Goal * data = NULL;

  if (size) {
    data = (g1_interfaces__action__PlanMotion_Goal *)allocator.zero_allocate(size, sizeof(g1_interfaces__action__PlanMotion_Goal), allocator.state);
    if (!data) {
      return false;
    }
    // initialize all array elements
    size_t i;
    for (i = 0; i < size; ++i) {
      bool success = g1_interfaces__action__PlanMotion_Goal__init(&data[i]);
      if (!success) {
        break;
      }
    }
    if (i < size) {
      // if initialization failed finalize the already initialized array elements
      for (; i > 0; --i) {
        g1_interfaces__action__PlanMotion_Goal__fini(&data[i - 1]);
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
g1_interfaces__action__PlanMotion_Goal__Sequence__fini(g1_interfaces__action__PlanMotion_Goal__Sequence * array)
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
      g1_interfaces__action__PlanMotion_Goal__fini(&array->data[i]);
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

g1_interfaces__action__PlanMotion_Goal__Sequence *
g1_interfaces__action__PlanMotion_Goal__Sequence__create(size_t size)
{
  rcutils_allocator_t allocator = rcutils_get_default_allocator();
  g1_interfaces__action__PlanMotion_Goal__Sequence * array = (g1_interfaces__action__PlanMotion_Goal__Sequence *)allocator.allocate(sizeof(g1_interfaces__action__PlanMotion_Goal__Sequence), allocator.state);
  if (!array) {
    return NULL;
  }
  bool success = g1_interfaces__action__PlanMotion_Goal__Sequence__init(array, size);
  if (!success) {
    allocator.deallocate(array, allocator.state);
    return NULL;
  }
  return array;
}

void
g1_interfaces__action__PlanMotion_Goal__Sequence__destroy(g1_interfaces__action__PlanMotion_Goal__Sequence * array)
{
  rcutils_allocator_t allocator = rcutils_get_default_allocator();
  if (array) {
    g1_interfaces__action__PlanMotion_Goal__Sequence__fini(array);
  }
  allocator.deallocate(array, allocator.state);
}

bool
g1_interfaces__action__PlanMotion_Goal__Sequence__are_equal(const g1_interfaces__action__PlanMotion_Goal__Sequence * lhs, const g1_interfaces__action__PlanMotion_Goal__Sequence * rhs)
{
  if (!lhs || !rhs) {
    return false;
  }
  if (lhs->size != rhs->size) {
    return false;
  }
  for (size_t i = 0; i < lhs->size; ++i) {
    if (!g1_interfaces__action__PlanMotion_Goal__are_equal(&(lhs->data[i]), &(rhs->data[i]))) {
      return false;
    }
  }
  return true;
}

bool
g1_interfaces__action__PlanMotion_Goal__Sequence__copy(
  const g1_interfaces__action__PlanMotion_Goal__Sequence * input,
  g1_interfaces__action__PlanMotion_Goal__Sequence * output)
{
  if (!input || !output) {
    return false;
  }
  if (output->capacity < input->size) {
    const size_t allocation_size =
      input->size * sizeof(g1_interfaces__action__PlanMotion_Goal);
    rcutils_allocator_t allocator = rcutils_get_default_allocator();
    g1_interfaces__action__PlanMotion_Goal * data =
      (g1_interfaces__action__PlanMotion_Goal *)allocator.reallocate(
      output->data, allocation_size, allocator.state);
    if (!data) {
      return false;
    }
    // If reallocation succeeded, memory may or may not have been moved
    // to fulfill the allocation request, invalidating output->data.
    output->data = data;
    for (size_t i = output->capacity; i < input->size; ++i) {
      if (!g1_interfaces__action__PlanMotion_Goal__init(&output->data[i])) {
        // If initialization of any new item fails, roll back
        // all previously initialized items. Existing items
        // in output are to be left unmodified.
        for (; i-- > output->capacity; ) {
          g1_interfaces__action__PlanMotion_Goal__fini(&output->data[i]);
        }
        return false;
      }
    }
    output->capacity = input->size;
  }
  output->size = input->size;
  for (size_t i = 0; i < input->size; ++i) {
    if (!g1_interfaces__action__PlanMotion_Goal__copy(
        &(input->data[i]), &(output->data[i])))
    {
      return false;
    }
  }
  return true;
}


// Include directives for member types
// Member `header`
// already included above
// #include "std_msgs/msg/detail/header__functions.h"
// Member `action_info`
// already included above
// #include "g1_interfaces/msg/detail/action_info__functions.h"
// Member `object_ik_sorted`
#include "g1_interfaces/msg/detail/object_ik_sorted__functions.h"
// Member `plan_msg`
#include "g1_interfaces/msg/detail/plan_msg__functions.h"
// Member `plan_info`
#include "g1_interfaces/msg/detail/plan_one_info__functions.h"

bool
g1_interfaces__action__PlanMotion_Result__init(g1_interfaces__action__PlanMotion_Result * msg)
{
  if (!msg) {
    return false;
  }
  // header
  if (!std_msgs__msg__Header__init(&msg->header)) {
    g1_interfaces__action__PlanMotion_Result__fini(msg);
    return false;
  }
  // action_info
  if (!g1_interfaces__msg__ActionInfo__init(&msg->action_info)) {
    g1_interfaces__action__PlanMotion_Result__fini(msg);
    return false;
  }
  // object_ik_sorted
  if (!g1_interfaces__msg__ObjectIKSorted__Sequence__init(&msg->object_ik_sorted, 0)) {
    g1_interfaces__action__PlanMotion_Result__fini(msg);
    return false;
  }
  // plan_msg
  if (!g1_interfaces__msg__PlanMsg__Sequence__init(&msg->plan_msg, 0)) {
    g1_interfaces__action__PlanMotion_Result__fini(msg);
    return false;
  }
  // plan_info
  if (!g1_interfaces__msg__PlanOneInfo__Sequence__init(&msg->plan_info, 0)) {
    g1_interfaces__action__PlanMotion_Result__fini(msg);
    return false;
  }
  return true;
}

void
g1_interfaces__action__PlanMotion_Result__fini(g1_interfaces__action__PlanMotion_Result * msg)
{
  if (!msg) {
    return;
  }
  // header
  std_msgs__msg__Header__fini(&msg->header);
  // action_info
  g1_interfaces__msg__ActionInfo__fini(&msg->action_info);
  // object_ik_sorted
  g1_interfaces__msg__ObjectIKSorted__Sequence__fini(&msg->object_ik_sorted);
  // plan_msg
  g1_interfaces__msg__PlanMsg__Sequence__fini(&msg->plan_msg);
  // plan_info
  g1_interfaces__msg__PlanOneInfo__Sequence__fini(&msg->plan_info);
}

bool
g1_interfaces__action__PlanMotion_Result__are_equal(const g1_interfaces__action__PlanMotion_Result * lhs, const g1_interfaces__action__PlanMotion_Result * rhs)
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
  // action_info
  if (!g1_interfaces__msg__ActionInfo__are_equal(
      &(lhs->action_info), &(rhs->action_info)))
  {
    return false;
  }
  // object_ik_sorted
  if (!g1_interfaces__msg__ObjectIKSorted__Sequence__are_equal(
      &(lhs->object_ik_sorted), &(rhs->object_ik_sorted)))
  {
    return false;
  }
  // plan_msg
  if (!g1_interfaces__msg__PlanMsg__Sequence__are_equal(
      &(lhs->plan_msg), &(rhs->plan_msg)))
  {
    return false;
  }
  // plan_info
  if (!g1_interfaces__msg__PlanOneInfo__Sequence__are_equal(
      &(lhs->plan_info), &(rhs->plan_info)))
  {
    return false;
  }
  return true;
}

bool
g1_interfaces__action__PlanMotion_Result__copy(
  const g1_interfaces__action__PlanMotion_Result * input,
  g1_interfaces__action__PlanMotion_Result * output)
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
  // action_info
  if (!g1_interfaces__msg__ActionInfo__copy(
      &(input->action_info), &(output->action_info)))
  {
    return false;
  }
  // object_ik_sorted
  if (!g1_interfaces__msg__ObjectIKSorted__Sequence__copy(
      &(input->object_ik_sorted), &(output->object_ik_sorted)))
  {
    return false;
  }
  // plan_msg
  if (!g1_interfaces__msg__PlanMsg__Sequence__copy(
      &(input->plan_msg), &(output->plan_msg)))
  {
    return false;
  }
  // plan_info
  if (!g1_interfaces__msg__PlanOneInfo__Sequence__copy(
      &(input->plan_info), &(output->plan_info)))
  {
    return false;
  }
  return true;
}

g1_interfaces__action__PlanMotion_Result *
g1_interfaces__action__PlanMotion_Result__create()
{
  rcutils_allocator_t allocator = rcutils_get_default_allocator();
  g1_interfaces__action__PlanMotion_Result * msg = (g1_interfaces__action__PlanMotion_Result *)allocator.allocate(sizeof(g1_interfaces__action__PlanMotion_Result), allocator.state);
  if (!msg) {
    return NULL;
  }
  memset(msg, 0, sizeof(g1_interfaces__action__PlanMotion_Result));
  bool success = g1_interfaces__action__PlanMotion_Result__init(msg);
  if (!success) {
    allocator.deallocate(msg, allocator.state);
    return NULL;
  }
  return msg;
}

void
g1_interfaces__action__PlanMotion_Result__destroy(g1_interfaces__action__PlanMotion_Result * msg)
{
  rcutils_allocator_t allocator = rcutils_get_default_allocator();
  if (msg) {
    g1_interfaces__action__PlanMotion_Result__fini(msg);
  }
  allocator.deallocate(msg, allocator.state);
}


bool
g1_interfaces__action__PlanMotion_Result__Sequence__init(g1_interfaces__action__PlanMotion_Result__Sequence * array, size_t size)
{
  if (!array) {
    return false;
  }
  rcutils_allocator_t allocator = rcutils_get_default_allocator();
  g1_interfaces__action__PlanMotion_Result * data = NULL;

  if (size) {
    data = (g1_interfaces__action__PlanMotion_Result *)allocator.zero_allocate(size, sizeof(g1_interfaces__action__PlanMotion_Result), allocator.state);
    if (!data) {
      return false;
    }
    // initialize all array elements
    size_t i;
    for (i = 0; i < size; ++i) {
      bool success = g1_interfaces__action__PlanMotion_Result__init(&data[i]);
      if (!success) {
        break;
      }
    }
    if (i < size) {
      // if initialization failed finalize the already initialized array elements
      for (; i > 0; --i) {
        g1_interfaces__action__PlanMotion_Result__fini(&data[i - 1]);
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
g1_interfaces__action__PlanMotion_Result__Sequence__fini(g1_interfaces__action__PlanMotion_Result__Sequence * array)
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
      g1_interfaces__action__PlanMotion_Result__fini(&array->data[i]);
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

g1_interfaces__action__PlanMotion_Result__Sequence *
g1_interfaces__action__PlanMotion_Result__Sequence__create(size_t size)
{
  rcutils_allocator_t allocator = rcutils_get_default_allocator();
  g1_interfaces__action__PlanMotion_Result__Sequence * array = (g1_interfaces__action__PlanMotion_Result__Sequence *)allocator.allocate(sizeof(g1_interfaces__action__PlanMotion_Result__Sequence), allocator.state);
  if (!array) {
    return NULL;
  }
  bool success = g1_interfaces__action__PlanMotion_Result__Sequence__init(array, size);
  if (!success) {
    allocator.deallocate(array, allocator.state);
    return NULL;
  }
  return array;
}

void
g1_interfaces__action__PlanMotion_Result__Sequence__destroy(g1_interfaces__action__PlanMotion_Result__Sequence * array)
{
  rcutils_allocator_t allocator = rcutils_get_default_allocator();
  if (array) {
    g1_interfaces__action__PlanMotion_Result__Sequence__fini(array);
  }
  allocator.deallocate(array, allocator.state);
}

bool
g1_interfaces__action__PlanMotion_Result__Sequence__are_equal(const g1_interfaces__action__PlanMotion_Result__Sequence * lhs, const g1_interfaces__action__PlanMotion_Result__Sequence * rhs)
{
  if (!lhs || !rhs) {
    return false;
  }
  if (lhs->size != rhs->size) {
    return false;
  }
  for (size_t i = 0; i < lhs->size; ++i) {
    if (!g1_interfaces__action__PlanMotion_Result__are_equal(&(lhs->data[i]), &(rhs->data[i]))) {
      return false;
    }
  }
  return true;
}

bool
g1_interfaces__action__PlanMotion_Result__Sequence__copy(
  const g1_interfaces__action__PlanMotion_Result__Sequence * input,
  g1_interfaces__action__PlanMotion_Result__Sequence * output)
{
  if (!input || !output) {
    return false;
  }
  if (output->capacity < input->size) {
    const size_t allocation_size =
      input->size * sizeof(g1_interfaces__action__PlanMotion_Result);
    rcutils_allocator_t allocator = rcutils_get_default_allocator();
    g1_interfaces__action__PlanMotion_Result * data =
      (g1_interfaces__action__PlanMotion_Result *)allocator.reallocate(
      output->data, allocation_size, allocator.state);
    if (!data) {
      return false;
    }
    // If reallocation succeeded, memory may or may not have been moved
    // to fulfill the allocation request, invalidating output->data.
    output->data = data;
    for (size_t i = output->capacity; i < input->size; ++i) {
      if (!g1_interfaces__action__PlanMotion_Result__init(&output->data[i])) {
        // If initialization of any new item fails, roll back
        // all previously initialized items. Existing items
        // in output are to be left unmodified.
        for (; i-- > output->capacity; ) {
          g1_interfaces__action__PlanMotion_Result__fini(&output->data[i]);
        }
        return false;
      }
    }
    output->capacity = input->size;
  }
  output->size = input->size;
  for (size_t i = 0; i < input->size; ++i) {
    if (!g1_interfaces__action__PlanMotion_Result__copy(
        &(input->data[i]), &(output->data[i])))
    {
      return false;
    }
  }
  return true;
}


// Include directives for member types
// Member `header`
// already included above
// #include "std_msgs/msg/detail/header__functions.h"
// Member `action_info`
// already included above
// #include "g1_interfaces/msg/detail/action_info__functions.h"
// Member `action_comp`
// already included above
// #include "g1_interfaces/msg/detail/action_comp__functions.h"
// Member `plan_status`
#include "g1_interfaces/msg/detail/plan_status__functions.h"

bool
g1_interfaces__action__PlanMotion_Feedback__init(g1_interfaces__action__PlanMotion_Feedback * msg)
{
  if (!msg) {
    return false;
  }
  // header
  if (!std_msgs__msg__Header__init(&msg->header)) {
    g1_interfaces__action__PlanMotion_Feedback__fini(msg);
    return false;
  }
  // action_info
  if (!g1_interfaces__msg__ActionInfo__init(&msg->action_info)) {
    g1_interfaces__action__PlanMotion_Feedback__fini(msg);
    return false;
  }
  // action_comp
  if (!g1_interfaces__msg__ActionComp__init(&msg->action_comp)) {
    g1_interfaces__action__PlanMotion_Feedback__fini(msg);
    return false;
  }
  // plan_status
  if (!g1_interfaces__msg__PlanStatus__init(&msg->plan_status)) {
    g1_interfaces__action__PlanMotion_Feedback__fini(msg);
    return false;
  }
  return true;
}

void
g1_interfaces__action__PlanMotion_Feedback__fini(g1_interfaces__action__PlanMotion_Feedback * msg)
{
  if (!msg) {
    return;
  }
  // header
  std_msgs__msg__Header__fini(&msg->header);
  // action_info
  g1_interfaces__msg__ActionInfo__fini(&msg->action_info);
  // action_comp
  g1_interfaces__msg__ActionComp__fini(&msg->action_comp);
  // plan_status
  g1_interfaces__msg__PlanStatus__fini(&msg->plan_status);
}

bool
g1_interfaces__action__PlanMotion_Feedback__are_equal(const g1_interfaces__action__PlanMotion_Feedback * lhs, const g1_interfaces__action__PlanMotion_Feedback * rhs)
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
  // plan_status
  if (!g1_interfaces__msg__PlanStatus__are_equal(
      &(lhs->plan_status), &(rhs->plan_status)))
  {
    return false;
  }
  return true;
}

bool
g1_interfaces__action__PlanMotion_Feedback__copy(
  const g1_interfaces__action__PlanMotion_Feedback * input,
  g1_interfaces__action__PlanMotion_Feedback * output)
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
  // plan_status
  if (!g1_interfaces__msg__PlanStatus__copy(
      &(input->plan_status), &(output->plan_status)))
  {
    return false;
  }
  return true;
}

g1_interfaces__action__PlanMotion_Feedback *
g1_interfaces__action__PlanMotion_Feedback__create()
{
  rcutils_allocator_t allocator = rcutils_get_default_allocator();
  g1_interfaces__action__PlanMotion_Feedback * msg = (g1_interfaces__action__PlanMotion_Feedback *)allocator.allocate(sizeof(g1_interfaces__action__PlanMotion_Feedback), allocator.state);
  if (!msg) {
    return NULL;
  }
  memset(msg, 0, sizeof(g1_interfaces__action__PlanMotion_Feedback));
  bool success = g1_interfaces__action__PlanMotion_Feedback__init(msg);
  if (!success) {
    allocator.deallocate(msg, allocator.state);
    return NULL;
  }
  return msg;
}

void
g1_interfaces__action__PlanMotion_Feedback__destroy(g1_interfaces__action__PlanMotion_Feedback * msg)
{
  rcutils_allocator_t allocator = rcutils_get_default_allocator();
  if (msg) {
    g1_interfaces__action__PlanMotion_Feedback__fini(msg);
  }
  allocator.deallocate(msg, allocator.state);
}


bool
g1_interfaces__action__PlanMotion_Feedback__Sequence__init(g1_interfaces__action__PlanMotion_Feedback__Sequence * array, size_t size)
{
  if (!array) {
    return false;
  }
  rcutils_allocator_t allocator = rcutils_get_default_allocator();
  g1_interfaces__action__PlanMotion_Feedback * data = NULL;

  if (size) {
    data = (g1_interfaces__action__PlanMotion_Feedback *)allocator.zero_allocate(size, sizeof(g1_interfaces__action__PlanMotion_Feedback), allocator.state);
    if (!data) {
      return false;
    }
    // initialize all array elements
    size_t i;
    for (i = 0; i < size; ++i) {
      bool success = g1_interfaces__action__PlanMotion_Feedback__init(&data[i]);
      if (!success) {
        break;
      }
    }
    if (i < size) {
      // if initialization failed finalize the already initialized array elements
      for (; i > 0; --i) {
        g1_interfaces__action__PlanMotion_Feedback__fini(&data[i - 1]);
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
g1_interfaces__action__PlanMotion_Feedback__Sequence__fini(g1_interfaces__action__PlanMotion_Feedback__Sequence * array)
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
      g1_interfaces__action__PlanMotion_Feedback__fini(&array->data[i]);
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

g1_interfaces__action__PlanMotion_Feedback__Sequence *
g1_interfaces__action__PlanMotion_Feedback__Sequence__create(size_t size)
{
  rcutils_allocator_t allocator = rcutils_get_default_allocator();
  g1_interfaces__action__PlanMotion_Feedback__Sequence * array = (g1_interfaces__action__PlanMotion_Feedback__Sequence *)allocator.allocate(sizeof(g1_interfaces__action__PlanMotion_Feedback__Sequence), allocator.state);
  if (!array) {
    return NULL;
  }
  bool success = g1_interfaces__action__PlanMotion_Feedback__Sequence__init(array, size);
  if (!success) {
    allocator.deallocate(array, allocator.state);
    return NULL;
  }
  return array;
}

void
g1_interfaces__action__PlanMotion_Feedback__Sequence__destroy(g1_interfaces__action__PlanMotion_Feedback__Sequence * array)
{
  rcutils_allocator_t allocator = rcutils_get_default_allocator();
  if (array) {
    g1_interfaces__action__PlanMotion_Feedback__Sequence__fini(array);
  }
  allocator.deallocate(array, allocator.state);
}

bool
g1_interfaces__action__PlanMotion_Feedback__Sequence__are_equal(const g1_interfaces__action__PlanMotion_Feedback__Sequence * lhs, const g1_interfaces__action__PlanMotion_Feedback__Sequence * rhs)
{
  if (!lhs || !rhs) {
    return false;
  }
  if (lhs->size != rhs->size) {
    return false;
  }
  for (size_t i = 0; i < lhs->size; ++i) {
    if (!g1_interfaces__action__PlanMotion_Feedback__are_equal(&(lhs->data[i]), &(rhs->data[i]))) {
      return false;
    }
  }
  return true;
}

bool
g1_interfaces__action__PlanMotion_Feedback__Sequence__copy(
  const g1_interfaces__action__PlanMotion_Feedback__Sequence * input,
  g1_interfaces__action__PlanMotion_Feedback__Sequence * output)
{
  if (!input || !output) {
    return false;
  }
  if (output->capacity < input->size) {
    const size_t allocation_size =
      input->size * sizeof(g1_interfaces__action__PlanMotion_Feedback);
    rcutils_allocator_t allocator = rcutils_get_default_allocator();
    g1_interfaces__action__PlanMotion_Feedback * data =
      (g1_interfaces__action__PlanMotion_Feedback *)allocator.reallocate(
      output->data, allocation_size, allocator.state);
    if (!data) {
      return false;
    }
    // If reallocation succeeded, memory may or may not have been moved
    // to fulfill the allocation request, invalidating output->data.
    output->data = data;
    for (size_t i = output->capacity; i < input->size; ++i) {
      if (!g1_interfaces__action__PlanMotion_Feedback__init(&output->data[i])) {
        // If initialization of any new item fails, roll back
        // all previously initialized items. Existing items
        // in output are to be left unmodified.
        for (; i-- > output->capacity; ) {
          g1_interfaces__action__PlanMotion_Feedback__fini(&output->data[i]);
        }
        return false;
      }
    }
    output->capacity = input->size;
  }
  output->size = input->size;
  for (size_t i = 0; i < input->size; ++i) {
    if (!g1_interfaces__action__PlanMotion_Feedback__copy(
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
// #include "g1_interfaces/action/detail/plan_motion__functions.h"

bool
g1_interfaces__action__PlanMotion_SendGoal_Request__init(g1_interfaces__action__PlanMotion_SendGoal_Request * msg)
{
  if (!msg) {
    return false;
  }
  // goal_id
  if (!unique_identifier_msgs__msg__UUID__init(&msg->goal_id)) {
    g1_interfaces__action__PlanMotion_SendGoal_Request__fini(msg);
    return false;
  }
  // goal
  if (!g1_interfaces__action__PlanMotion_Goal__init(&msg->goal)) {
    g1_interfaces__action__PlanMotion_SendGoal_Request__fini(msg);
    return false;
  }
  return true;
}

void
g1_interfaces__action__PlanMotion_SendGoal_Request__fini(g1_interfaces__action__PlanMotion_SendGoal_Request * msg)
{
  if (!msg) {
    return;
  }
  // goal_id
  unique_identifier_msgs__msg__UUID__fini(&msg->goal_id);
  // goal
  g1_interfaces__action__PlanMotion_Goal__fini(&msg->goal);
}

bool
g1_interfaces__action__PlanMotion_SendGoal_Request__are_equal(const g1_interfaces__action__PlanMotion_SendGoal_Request * lhs, const g1_interfaces__action__PlanMotion_SendGoal_Request * rhs)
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
  if (!g1_interfaces__action__PlanMotion_Goal__are_equal(
      &(lhs->goal), &(rhs->goal)))
  {
    return false;
  }
  return true;
}

bool
g1_interfaces__action__PlanMotion_SendGoal_Request__copy(
  const g1_interfaces__action__PlanMotion_SendGoal_Request * input,
  g1_interfaces__action__PlanMotion_SendGoal_Request * output)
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
  if (!g1_interfaces__action__PlanMotion_Goal__copy(
      &(input->goal), &(output->goal)))
  {
    return false;
  }
  return true;
}

g1_interfaces__action__PlanMotion_SendGoal_Request *
g1_interfaces__action__PlanMotion_SendGoal_Request__create()
{
  rcutils_allocator_t allocator = rcutils_get_default_allocator();
  g1_interfaces__action__PlanMotion_SendGoal_Request * msg = (g1_interfaces__action__PlanMotion_SendGoal_Request *)allocator.allocate(sizeof(g1_interfaces__action__PlanMotion_SendGoal_Request), allocator.state);
  if (!msg) {
    return NULL;
  }
  memset(msg, 0, sizeof(g1_interfaces__action__PlanMotion_SendGoal_Request));
  bool success = g1_interfaces__action__PlanMotion_SendGoal_Request__init(msg);
  if (!success) {
    allocator.deallocate(msg, allocator.state);
    return NULL;
  }
  return msg;
}

void
g1_interfaces__action__PlanMotion_SendGoal_Request__destroy(g1_interfaces__action__PlanMotion_SendGoal_Request * msg)
{
  rcutils_allocator_t allocator = rcutils_get_default_allocator();
  if (msg) {
    g1_interfaces__action__PlanMotion_SendGoal_Request__fini(msg);
  }
  allocator.deallocate(msg, allocator.state);
}


bool
g1_interfaces__action__PlanMotion_SendGoal_Request__Sequence__init(g1_interfaces__action__PlanMotion_SendGoal_Request__Sequence * array, size_t size)
{
  if (!array) {
    return false;
  }
  rcutils_allocator_t allocator = rcutils_get_default_allocator();
  g1_interfaces__action__PlanMotion_SendGoal_Request * data = NULL;

  if (size) {
    data = (g1_interfaces__action__PlanMotion_SendGoal_Request *)allocator.zero_allocate(size, sizeof(g1_interfaces__action__PlanMotion_SendGoal_Request), allocator.state);
    if (!data) {
      return false;
    }
    // initialize all array elements
    size_t i;
    for (i = 0; i < size; ++i) {
      bool success = g1_interfaces__action__PlanMotion_SendGoal_Request__init(&data[i]);
      if (!success) {
        break;
      }
    }
    if (i < size) {
      // if initialization failed finalize the already initialized array elements
      for (; i > 0; --i) {
        g1_interfaces__action__PlanMotion_SendGoal_Request__fini(&data[i - 1]);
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
g1_interfaces__action__PlanMotion_SendGoal_Request__Sequence__fini(g1_interfaces__action__PlanMotion_SendGoal_Request__Sequence * array)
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
      g1_interfaces__action__PlanMotion_SendGoal_Request__fini(&array->data[i]);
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

g1_interfaces__action__PlanMotion_SendGoal_Request__Sequence *
g1_interfaces__action__PlanMotion_SendGoal_Request__Sequence__create(size_t size)
{
  rcutils_allocator_t allocator = rcutils_get_default_allocator();
  g1_interfaces__action__PlanMotion_SendGoal_Request__Sequence * array = (g1_interfaces__action__PlanMotion_SendGoal_Request__Sequence *)allocator.allocate(sizeof(g1_interfaces__action__PlanMotion_SendGoal_Request__Sequence), allocator.state);
  if (!array) {
    return NULL;
  }
  bool success = g1_interfaces__action__PlanMotion_SendGoal_Request__Sequence__init(array, size);
  if (!success) {
    allocator.deallocate(array, allocator.state);
    return NULL;
  }
  return array;
}

void
g1_interfaces__action__PlanMotion_SendGoal_Request__Sequence__destroy(g1_interfaces__action__PlanMotion_SendGoal_Request__Sequence * array)
{
  rcutils_allocator_t allocator = rcutils_get_default_allocator();
  if (array) {
    g1_interfaces__action__PlanMotion_SendGoal_Request__Sequence__fini(array);
  }
  allocator.deallocate(array, allocator.state);
}

bool
g1_interfaces__action__PlanMotion_SendGoal_Request__Sequence__are_equal(const g1_interfaces__action__PlanMotion_SendGoal_Request__Sequence * lhs, const g1_interfaces__action__PlanMotion_SendGoal_Request__Sequence * rhs)
{
  if (!lhs || !rhs) {
    return false;
  }
  if (lhs->size != rhs->size) {
    return false;
  }
  for (size_t i = 0; i < lhs->size; ++i) {
    if (!g1_interfaces__action__PlanMotion_SendGoal_Request__are_equal(&(lhs->data[i]), &(rhs->data[i]))) {
      return false;
    }
  }
  return true;
}

bool
g1_interfaces__action__PlanMotion_SendGoal_Request__Sequence__copy(
  const g1_interfaces__action__PlanMotion_SendGoal_Request__Sequence * input,
  g1_interfaces__action__PlanMotion_SendGoal_Request__Sequence * output)
{
  if (!input || !output) {
    return false;
  }
  if (output->capacity < input->size) {
    const size_t allocation_size =
      input->size * sizeof(g1_interfaces__action__PlanMotion_SendGoal_Request);
    rcutils_allocator_t allocator = rcutils_get_default_allocator();
    g1_interfaces__action__PlanMotion_SendGoal_Request * data =
      (g1_interfaces__action__PlanMotion_SendGoal_Request *)allocator.reallocate(
      output->data, allocation_size, allocator.state);
    if (!data) {
      return false;
    }
    // If reallocation succeeded, memory may or may not have been moved
    // to fulfill the allocation request, invalidating output->data.
    output->data = data;
    for (size_t i = output->capacity; i < input->size; ++i) {
      if (!g1_interfaces__action__PlanMotion_SendGoal_Request__init(&output->data[i])) {
        // If initialization of any new item fails, roll back
        // all previously initialized items. Existing items
        // in output are to be left unmodified.
        for (; i-- > output->capacity; ) {
          g1_interfaces__action__PlanMotion_SendGoal_Request__fini(&output->data[i]);
        }
        return false;
      }
    }
    output->capacity = input->size;
  }
  output->size = input->size;
  for (size_t i = 0; i < input->size; ++i) {
    if (!g1_interfaces__action__PlanMotion_SendGoal_Request__copy(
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
g1_interfaces__action__PlanMotion_SendGoal_Response__init(g1_interfaces__action__PlanMotion_SendGoal_Response * msg)
{
  if (!msg) {
    return false;
  }
  // accepted
  // stamp
  if (!builtin_interfaces__msg__Time__init(&msg->stamp)) {
    g1_interfaces__action__PlanMotion_SendGoal_Response__fini(msg);
    return false;
  }
  return true;
}

void
g1_interfaces__action__PlanMotion_SendGoal_Response__fini(g1_interfaces__action__PlanMotion_SendGoal_Response * msg)
{
  if (!msg) {
    return;
  }
  // accepted
  // stamp
  builtin_interfaces__msg__Time__fini(&msg->stamp);
}

bool
g1_interfaces__action__PlanMotion_SendGoal_Response__are_equal(const g1_interfaces__action__PlanMotion_SendGoal_Response * lhs, const g1_interfaces__action__PlanMotion_SendGoal_Response * rhs)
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
g1_interfaces__action__PlanMotion_SendGoal_Response__copy(
  const g1_interfaces__action__PlanMotion_SendGoal_Response * input,
  g1_interfaces__action__PlanMotion_SendGoal_Response * output)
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

g1_interfaces__action__PlanMotion_SendGoal_Response *
g1_interfaces__action__PlanMotion_SendGoal_Response__create()
{
  rcutils_allocator_t allocator = rcutils_get_default_allocator();
  g1_interfaces__action__PlanMotion_SendGoal_Response * msg = (g1_interfaces__action__PlanMotion_SendGoal_Response *)allocator.allocate(sizeof(g1_interfaces__action__PlanMotion_SendGoal_Response), allocator.state);
  if (!msg) {
    return NULL;
  }
  memset(msg, 0, sizeof(g1_interfaces__action__PlanMotion_SendGoal_Response));
  bool success = g1_interfaces__action__PlanMotion_SendGoal_Response__init(msg);
  if (!success) {
    allocator.deallocate(msg, allocator.state);
    return NULL;
  }
  return msg;
}

void
g1_interfaces__action__PlanMotion_SendGoal_Response__destroy(g1_interfaces__action__PlanMotion_SendGoal_Response * msg)
{
  rcutils_allocator_t allocator = rcutils_get_default_allocator();
  if (msg) {
    g1_interfaces__action__PlanMotion_SendGoal_Response__fini(msg);
  }
  allocator.deallocate(msg, allocator.state);
}


bool
g1_interfaces__action__PlanMotion_SendGoal_Response__Sequence__init(g1_interfaces__action__PlanMotion_SendGoal_Response__Sequence * array, size_t size)
{
  if (!array) {
    return false;
  }
  rcutils_allocator_t allocator = rcutils_get_default_allocator();
  g1_interfaces__action__PlanMotion_SendGoal_Response * data = NULL;

  if (size) {
    data = (g1_interfaces__action__PlanMotion_SendGoal_Response *)allocator.zero_allocate(size, sizeof(g1_interfaces__action__PlanMotion_SendGoal_Response), allocator.state);
    if (!data) {
      return false;
    }
    // initialize all array elements
    size_t i;
    for (i = 0; i < size; ++i) {
      bool success = g1_interfaces__action__PlanMotion_SendGoal_Response__init(&data[i]);
      if (!success) {
        break;
      }
    }
    if (i < size) {
      // if initialization failed finalize the already initialized array elements
      for (; i > 0; --i) {
        g1_interfaces__action__PlanMotion_SendGoal_Response__fini(&data[i - 1]);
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
g1_interfaces__action__PlanMotion_SendGoal_Response__Sequence__fini(g1_interfaces__action__PlanMotion_SendGoal_Response__Sequence * array)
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
      g1_interfaces__action__PlanMotion_SendGoal_Response__fini(&array->data[i]);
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

g1_interfaces__action__PlanMotion_SendGoal_Response__Sequence *
g1_interfaces__action__PlanMotion_SendGoal_Response__Sequence__create(size_t size)
{
  rcutils_allocator_t allocator = rcutils_get_default_allocator();
  g1_interfaces__action__PlanMotion_SendGoal_Response__Sequence * array = (g1_interfaces__action__PlanMotion_SendGoal_Response__Sequence *)allocator.allocate(sizeof(g1_interfaces__action__PlanMotion_SendGoal_Response__Sequence), allocator.state);
  if (!array) {
    return NULL;
  }
  bool success = g1_interfaces__action__PlanMotion_SendGoal_Response__Sequence__init(array, size);
  if (!success) {
    allocator.deallocate(array, allocator.state);
    return NULL;
  }
  return array;
}

void
g1_interfaces__action__PlanMotion_SendGoal_Response__Sequence__destroy(g1_interfaces__action__PlanMotion_SendGoal_Response__Sequence * array)
{
  rcutils_allocator_t allocator = rcutils_get_default_allocator();
  if (array) {
    g1_interfaces__action__PlanMotion_SendGoal_Response__Sequence__fini(array);
  }
  allocator.deallocate(array, allocator.state);
}

bool
g1_interfaces__action__PlanMotion_SendGoal_Response__Sequence__are_equal(const g1_interfaces__action__PlanMotion_SendGoal_Response__Sequence * lhs, const g1_interfaces__action__PlanMotion_SendGoal_Response__Sequence * rhs)
{
  if (!lhs || !rhs) {
    return false;
  }
  if (lhs->size != rhs->size) {
    return false;
  }
  for (size_t i = 0; i < lhs->size; ++i) {
    if (!g1_interfaces__action__PlanMotion_SendGoal_Response__are_equal(&(lhs->data[i]), &(rhs->data[i]))) {
      return false;
    }
  }
  return true;
}

bool
g1_interfaces__action__PlanMotion_SendGoal_Response__Sequence__copy(
  const g1_interfaces__action__PlanMotion_SendGoal_Response__Sequence * input,
  g1_interfaces__action__PlanMotion_SendGoal_Response__Sequence * output)
{
  if (!input || !output) {
    return false;
  }
  if (output->capacity < input->size) {
    const size_t allocation_size =
      input->size * sizeof(g1_interfaces__action__PlanMotion_SendGoal_Response);
    rcutils_allocator_t allocator = rcutils_get_default_allocator();
    g1_interfaces__action__PlanMotion_SendGoal_Response * data =
      (g1_interfaces__action__PlanMotion_SendGoal_Response *)allocator.reallocate(
      output->data, allocation_size, allocator.state);
    if (!data) {
      return false;
    }
    // If reallocation succeeded, memory may or may not have been moved
    // to fulfill the allocation request, invalidating output->data.
    output->data = data;
    for (size_t i = output->capacity; i < input->size; ++i) {
      if (!g1_interfaces__action__PlanMotion_SendGoal_Response__init(&output->data[i])) {
        // If initialization of any new item fails, roll back
        // all previously initialized items. Existing items
        // in output are to be left unmodified.
        for (; i-- > output->capacity; ) {
          g1_interfaces__action__PlanMotion_SendGoal_Response__fini(&output->data[i]);
        }
        return false;
      }
    }
    output->capacity = input->size;
  }
  output->size = input->size;
  for (size_t i = 0; i < input->size; ++i) {
    if (!g1_interfaces__action__PlanMotion_SendGoal_Response__copy(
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
g1_interfaces__action__PlanMotion_GetResult_Request__init(g1_interfaces__action__PlanMotion_GetResult_Request * msg)
{
  if (!msg) {
    return false;
  }
  // goal_id
  if (!unique_identifier_msgs__msg__UUID__init(&msg->goal_id)) {
    g1_interfaces__action__PlanMotion_GetResult_Request__fini(msg);
    return false;
  }
  return true;
}

void
g1_interfaces__action__PlanMotion_GetResult_Request__fini(g1_interfaces__action__PlanMotion_GetResult_Request * msg)
{
  if (!msg) {
    return;
  }
  // goal_id
  unique_identifier_msgs__msg__UUID__fini(&msg->goal_id);
}

bool
g1_interfaces__action__PlanMotion_GetResult_Request__are_equal(const g1_interfaces__action__PlanMotion_GetResult_Request * lhs, const g1_interfaces__action__PlanMotion_GetResult_Request * rhs)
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
g1_interfaces__action__PlanMotion_GetResult_Request__copy(
  const g1_interfaces__action__PlanMotion_GetResult_Request * input,
  g1_interfaces__action__PlanMotion_GetResult_Request * output)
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

g1_interfaces__action__PlanMotion_GetResult_Request *
g1_interfaces__action__PlanMotion_GetResult_Request__create()
{
  rcutils_allocator_t allocator = rcutils_get_default_allocator();
  g1_interfaces__action__PlanMotion_GetResult_Request * msg = (g1_interfaces__action__PlanMotion_GetResult_Request *)allocator.allocate(sizeof(g1_interfaces__action__PlanMotion_GetResult_Request), allocator.state);
  if (!msg) {
    return NULL;
  }
  memset(msg, 0, sizeof(g1_interfaces__action__PlanMotion_GetResult_Request));
  bool success = g1_interfaces__action__PlanMotion_GetResult_Request__init(msg);
  if (!success) {
    allocator.deallocate(msg, allocator.state);
    return NULL;
  }
  return msg;
}

void
g1_interfaces__action__PlanMotion_GetResult_Request__destroy(g1_interfaces__action__PlanMotion_GetResult_Request * msg)
{
  rcutils_allocator_t allocator = rcutils_get_default_allocator();
  if (msg) {
    g1_interfaces__action__PlanMotion_GetResult_Request__fini(msg);
  }
  allocator.deallocate(msg, allocator.state);
}


bool
g1_interfaces__action__PlanMotion_GetResult_Request__Sequence__init(g1_interfaces__action__PlanMotion_GetResult_Request__Sequence * array, size_t size)
{
  if (!array) {
    return false;
  }
  rcutils_allocator_t allocator = rcutils_get_default_allocator();
  g1_interfaces__action__PlanMotion_GetResult_Request * data = NULL;

  if (size) {
    data = (g1_interfaces__action__PlanMotion_GetResult_Request *)allocator.zero_allocate(size, sizeof(g1_interfaces__action__PlanMotion_GetResult_Request), allocator.state);
    if (!data) {
      return false;
    }
    // initialize all array elements
    size_t i;
    for (i = 0; i < size; ++i) {
      bool success = g1_interfaces__action__PlanMotion_GetResult_Request__init(&data[i]);
      if (!success) {
        break;
      }
    }
    if (i < size) {
      // if initialization failed finalize the already initialized array elements
      for (; i > 0; --i) {
        g1_interfaces__action__PlanMotion_GetResult_Request__fini(&data[i - 1]);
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
g1_interfaces__action__PlanMotion_GetResult_Request__Sequence__fini(g1_interfaces__action__PlanMotion_GetResult_Request__Sequence * array)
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
      g1_interfaces__action__PlanMotion_GetResult_Request__fini(&array->data[i]);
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

g1_interfaces__action__PlanMotion_GetResult_Request__Sequence *
g1_interfaces__action__PlanMotion_GetResult_Request__Sequence__create(size_t size)
{
  rcutils_allocator_t allocator = rcutils_get_default_allocator();
  g1_interfaces__action__PlanMotion_GetResult_Request__Sequence * array = (g1_interfaces__action__PlanMotion_GetResult_Request__Sequence *)allocator.allocate(sizeof(g1_interfaces__action__PlanMotion_GetResult_Request__Sequence), allocator.state);
  if (!array) {
    return NULL;
  }
  bool success = g1_interfaces__action__PlanMotion_GetResult_Request__Sequence__init(array, size);
  if (!success) {
    allocator.deallocate(array, allocator.state);
    return NULL;
  }
  return array;
}

void
g1_interfaces__action__PlanMotion_GetResult_Request__Sequence__destroy(g1_interfaces__action__PlanMotion_GetResult_Request__Sequence * array)
{
  rcutils_allocator_t allocator = rcutils_get_default_allocator();
  if (array) {
    g1_interfaces__action__PlanMotion_GetResult_Request__Sequence__fini(array);
  }
  allocator.deallocate(array, allocator.state);
}

bool
g1_interfaces__action__PlanMotion_GetResult_Request__Sequence__are_equal(const g1_interfaces__action__PlanMotion_GetResult_Request__Sequence * lhs, const g1_interfaces__action__PlanMotion_GetResult_Request__Sequence * rhs)
{
  if (!lhs || !rhs) {
    return false;
  }
  if (lhs->size != rhs->size) {
    return false;
  }
  for (size_t i = 0; i < lhs->size; ++i) {
    if (!g1_interfaces__action__PlanMotion_GetResult_Request__are_equal(&(lhs->data[i]), &(rhs->data[i]))) {
      return false;
    }
  }
  return true;
}

bool
g1_interfaces__action__PlanMotion_GetResult_Request__Sequence__copy(
  const g1_interfaces__action__PlanMotion_GetResult_Request__Sequence * input,
  g1_interfaces__action__PlanMotion_GetResult_Request__Sequence * output)
{
  if (!input || !output) {
    return false;
  }
  if (output->capacity < input->size) {
    const size_t allocation_size =
      input->size * sizeof(g1_interfaces__action__PlanMotion_GetResult_Request);
    rcutils_allocator_t allocator = rcutils_get_default_allocator();
    g1_interfaces__action__PlanMotion_GetResult_Request * data =
      (g1_interfaces__action__PlanMotion_GetResult_Request *)allocator.reallocate(
      output->data, allocation_size, allocator.state);
    if (!data) {
      return false;
    }
    // If reallocation succeeded, memory may or may not have been moved
    // to fulfill the allocation request, invalidating output->data.
    output->data = data;
    for (size_t i = output->capacity; i < input->size; ++i) {
      if (!g1_interfaces__action__PlanMotion_GetResult_Request__init(&output->data[i])) {
        // If initialization of any new item fails, roll back
        // all previously initialized items. Existing items
        // in output are to be left unmodified.
        for (; i-- > output->capacity; ) {
          g1_interfaces__action__PlanMotion_GetResult_Request__fini(&output->data[i]);
        }
        return false;
      }
    }
    output->capacity = input->size;
  }
  output->size = input->size;
  for (size_t i = 0; i < input->size; ++i) {
    if (!g1_interfaces__action__PlanMotion_GetResult_Request__copy(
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
// #include "g1_interfaces/action/detail/plan_motion__functions.h"

bool
g1_interfaces__action__PlanMotion_GetResult_Response__init(g1_interfaces__action__PlanMotion_GetResult_Response * msg)
{
  if (!msg) {
    return false;
  }
  // status
  // result
  if (!g1_interfaces__action__PlanMotion_Result__init(&msg->result)) {
    g1_interfaces__action__PlanMotion_GetResult_Response__fini(msg);
    return false;
  }
  return true;
}

void
g1_interfaces__action__PlanMotion_GetResult_Response__fini(g1_interfaces__action__PlanMotion_GetResult_Response * msg)
{
  if (!msg) {
    return;
  }
  // status
  // result
  g1_interfaces__action__PlanMotion_Result__fini(&msg->result);
}

bool
g1_interfaces__action__PlanMotion_GetResult_Response__are_equal(const g1_interfaces__action__PlanMotion_GetResult_Response * lhs, const g1_interfaces__action__PlanMotion_GetResult_Response * rhs)
{
  if (!lhs || !rhs) {
    return false;
  }
  // status
  if (lhs->status != rhs->status) {
    return false;
  }
  // result
  if (!g1_interfaces__action__PlanMotion_Result__are_equal(
      &(lhs->result), &(rhs->result)))
  {
    return false;
  }
  return true;
}

bool
g1_interfaces__action__PlanMotion_GetResult_Response__copy(
  const g1_interfaces__action__PlanMotion_GetResult_Response * input,
  g1_interfaces__action__PlanMotion_GetResult_Response * output)
{
  if (!input || !output) {
    return false;
  }
  // status
  output->status = input->status;
  // result
  if (!g1_interfaces__action__PlanMotion_Result__copy(
      &(input->result), &(output->result)))
  {
    return false;
  }
  return true;
}

g1_interfaces__action__PlanMotion_GetResult_Response *
g1_interfaces__action__PlanMotion_GetResult_Response__create()
{
  rcutils_allocator_t allocator = rcutils_get_default_allocator();
  g1_interfaces__action__PlanMotion_GetResult_Response * msg = (g1_interfaces__action__PlanMotion_GetResult_Response *)allocator.allocate(sizeof(g1_interfaces__action__PlanMotion_GetResult_Response), allocator.state);
  if (!msg) {
    return NULL;
  }
  memset(msg, 0, sizeof(g1_interfaces__action__PlanMotion_GetResult_Response));
  bool success = g1_interfaces__action__PlanMotion_GetResult_Response__init(msg);
  if (!success) {
    allocator.deallocate(msg, allocator.state);
    return NULL;
  }
  return msg;
}

void
g1_interfaces__action__PlanMotion_GetResult_Response__destroy(g1_interfaces__action__PlanMotion_GetResult_Response * msg)
{
  rcutils_allocator_t allocator = rcutils_get_default_allocator();
  if (msg) {
    g1_interfaces__action__PlanMotion_GetResult_Response__fini(msg);
  }
  allocator.deallocate(msg, allocator.state);
}


bool
g1_interfaces__action__PlanMotion_GetResult_Response__Sequence__init(g1_interfaces__action__PlanMotion_GetResult_Response__Sequence * array, size_t size)
{
  if (!array) {
    return false;
  }
  rcutils_allocator_t allocator = rcutils_get_default_allocator();
  g1_interfaces__action__PlanMotion_GetResult_Response * data = NULL;

  if (size) {
    data = (g1_interfaces__action__PlanMotion_GetResult_Response *)allocator.zero_allocate(size, sizeof(g1_interfaces__action__PlanMotion_GetResult_Response), allocator.state);
    if (!data) {
      return false;
    }
    // initialize all array elements
    size_t i;
    for (i = 0; i < size; ++i) {
      bool success = g1_interfaces__action__PlanMotion_GetResult_Response__init(&data[i]);
      if (!success) {
        break;
      }
    }
    if (i < size) {
      // if initialization failed finalize the already initialized array elements
      for (; i > 0; --i) {
        g1_interfaces__action__PlanMotion_GetResult_Response__fini(&data[i - 1]);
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
g1_interfaces__action__PlanMotion_GetResult_Response__Sequence__fini(g1_interfaces__action__PlanMotion_GetResult_Response__Sequence * array)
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
      g1_interfaces__action__PlanMotion_GetResult_Response__fini(&array->data[i]);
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

g1_interfaces__action__PlanMotion_GetResult_Response__Sequence *
g1_interfaces__action__PlanMotion_GetResult_Response__Sequence__create(size_t size)
{
  rcutils_allocator_t allocator = rcutils_get_default_allocator();
  g1_interfaces__action__PlanMotion_GetResult_Response__Sequence * array = (g1_interfaces__action__PlanMotion_GetResult_Response__Sequence *)allocator.allocate(sizeof(g1_interfaces__action__PlanMotion_GetResult_Response__Sequence), allocator.state);
  if (!array) {
    return NULL;
  }
  bool success = g1_interfaces__action__PlanMotion_GetResult_Response__Sequence__init(array, size);
  if (!success) {
    allocator.deallocate(array, allocator.state);
    return NULL;
  }
  return array;
}

void
g1_interfaces__action__PlanMotion_GetResult_Response__Sequence__destroy(g1_interfaces__action__PlanMotion_GetResult_Response__Sequence * array)
{
  rcutils_allocator_t allocator = rcutils_get_default_allocator();
  if (array) {
    g1_interfaces__action__PlanMotion_GetResult_Response__Sequence__fini(array);
  }
  allocator.deallocate(array, allocator.state);
}

bool
g1_interfaces__action__PlanMotion_GetResult_Response__Sequence__are_equal(const g1_interfaces__action__PlanMotion_GetResult_Response__Sequence * lhs, const g1_interfaces__action__PlanMotion_GetResult_Response__Sequence * rhs)
{
  if (!lhs || !rhs) {
    return false;
  }
  if (lhs->size != rhs->size) {
    return false;
  }
  for (size_t i = 0; i < lhs->size; ++i) {
    if (!g1_interfaces__action__PlanMotion_GetResult_Response__are_equal(&(lhs->data[i]), &(rhs->data[i]))) {
      return false;
    }
  }
  return true;
}

bool
g1_interfaces__action__PlanMotion_GetResult_Response__Sequence__copy(
  const g1_interfaces__action__PlanMotion_GetResult_Response__Sequence * input,
  g1_interfaces__action__PlanMotion_GetResult_Response__Sequence * output)
{
  if (!input || !output) {
    return false;
  }
  if (output->capacity < input->size) {
    const size_t allocation_size =
      input->size * sizeof(g1_interfaces__action__PlanMotion_GetResult_Response);
    rcutils_allocator_t allocator = rcutils_get_default_allocator();
    g1_interfaces__action__PlanMotion_GetResult_Response * data =
      (g1_interfaces__action__PlanMotion_GetResult_Response *)allocator.reallocate(
      output->data, allocation_size, allocator.state);
    if (!data) {
      return false;
    }
    // If reallocation succeeded, memory may or may not have been moved
    // to fulfill the allocation request, invalidating output->data.
    output->data = data;
    for (size_t i = output->capacity; i < input->size; ++i) {
      if (!g1_interfaces__action__PlanMotion_GetResult_Response__init(&output->data[i])) {
        // If initialization of any new item fails, roll back
        // all previously initialized items. Existing items
        // in output are to be left unmodified.
        for (; i-- > output->capacity; ) {
          g1_interfaces__action__PlanMotion_GetResult_Response__fini(&output->data[i]);
        }
        return false;
      }
    }
    output->capacity = input->size;
  }
  output->size = input->size;
  for (size_t i = 0; i < input->size; ++i) {
    if (!g1_interfaces__action__PlanMotion_GetResult_Response__copy(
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
// #include "g1_interfaces/action/detail/plan_motion__functions.h"

bool
g1_interfaces__action__PlanMotion_FeedbackMessage__init(g1_interfaces__action__PlanMotion_FeedbackMessage * msg)
{
  if (!msg) {
    return false;
  }
  // goal_id
  if (!unique_identifier_msgs__msg__UUID__init(&msg->goal_id)) {
    g1_interfaces__action__PlanMotion_FeedbackMessage__fini(msg);
    return false;
  }
  // feedback
  if (!g1_interfaces__action__PlanMotion_Feedback__init(&msg->feedback)) {
    g1_interfaces__action__PlanMotion_FeedbackMessage__fini(msg);
    return false;
  }
  return true;
}

void
g1_interfaces__action__PlanMotion_FeedbackMessage__fini(g1_interfaces__action__PlanMotion_FeedbackMessage * msg)
{
  if (!msg) {
    return;
  }
  // goal_id
  unique_identifier_msgs__msg__UUID__fini(&msg->goal_id);
  // feedback
  g1_interfaces__action__PlanMotion_Feedback__fini(&msg->feedback);
}

bool
g1_interfaces__action__PlanMotion_FeedbackMessage__are_equal(const g1_interfaces__action__PlanMotion_FeedbackMessage * lhs, const g1_interfaces__action__PlanMotion_FeedbackMessage * rhs)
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
  if (!g1_interfaces__action__PlanMotion_Feedback__are_equal(
      &(lhs->feedback), &(rhs->feedback)))
  {
    return false;
  }
  return true;
}

bool
g1_interfaces__action__PlanMotion_FeedbackMessage__copy(
  const g1_interfaces__action__PlanMotion_FeedbackMessage * input,
  g1_interfaces__action__PlanMotion_FeedbackMessage * output)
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
  if (!g1_interfaces__action__PlanMotion_Feedback__copy(
      &(input->feedback), &(output->feedback)))
  {
    return false;
  }
  return true;
}

g1_interfaces__action__PlanMotion_FeedbackMessage *
g1_interfaces__action__PlanMotion_FeedbackMessage__create()
{
  rcutils_allocator_t allocator = rcutils_get_default_allocator();
  g1_interfaces__action__PlanMotion_FeedbackMessage * msg = (g1_interfaces__action__PlanMotion_FeedbackMessage *)allocator.allocate(sizeof(g1_interfaces__action__PlanMotion_FeedbackMessage), allocator.state);
  if (!msg) {
    return NULL;
  }
  memset(msg, 0, sizeof(g1_interfaces__action__PlanMotion_FeedbackMessage));
  bool success = g1_interfaces__action__PlanMotion_FeedbackMessage__init(msg);
  if (!success) {
    allocator.deallocate(msg, allocator.state);
    return NULL;
  }
  return msg;
}

void
g1_interfaces__action__PlanMotion_FeedbackMessage__destroy(g1_interfaces__action__PlanMotion_FeedbackMessage * msg)
{
  rcutils_allocator_t allocator = rcutils_get_default_allocator();
  if (msg) {
    g1_interfaces__action__PlanMotion_FeedbackMessage__fini(msg);
  }
  allocator.deallocate(msg, allocator.state);
}


bool
g1_interfaces__action__PlanMotion_FeedbackMessage__Sequence__init(g1_interfaces__action__PlanMotion_FeedbackMessage__Sequence * array, size_t size)
{
  if (!array) {
    return false;
  }
  rcutils_allocator_t allocator = rcutils_get_default_allocator();
  g1_interfaces__action__PlanMotion_FeedbackMessage * data = NULL;

  if (size) {
    data = (g1_interfaces__action__PlanMotion_FeedbackMessage *)allocator.zero_allocate(size, sizeof(g1_interfaces__action__PlanMotion_FeedbackMessage), allocator.state);
    if (!data) {
      return false;
    }
    // initialize all array elements
    size_t i;
    for (i = 0; i < size; ++i) {
      bool success = g1_interfaces__action__PlanMotion_FeedbackMessage__init(&data[i]);
      if (!success) {
        break;
      }
    }
    if (i < size) {
      // if initialization failed finalize the already initialized array elements
      for (; i > 0; --i) {
        g1_interfaces__action__PlanMotion_FeedbackMessage__fini(&data[i - 1]);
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
g1_interfaces__action__PlanMotion_FeedbackMessage__Sequence__fini(g1_interfaces__action__PlanMotion_FeedbackMessage__Sequence * array)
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
      g1_interfaces__action__PlanMotion_FeedbackMessage__fini(&array->data[i]);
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

g1_interfaces__action__PlanMotion_FeedbackMessage__Sequence *
g1_interfaces__action__PlanMotion_FeedbackMessage__Sequence__create(size_t size)
{
  rcutils_allocator_t allocator = rcutils_get_default_allocator();
  g1_interfaces__action__PlanMotion_FeedbackMessage__Sequence * array = (g1_interfaces__action__PlanMotion_FeedbackMessage__Sequence *)allocator.allocate(sizeof(g1_interfaces__action__PlanMotion_FeedbackMessage__Sequence), allocator.state);
  if (!array) {
    return NULL;
  }
  bool success = g1_interfaces__action__PlanMotion_FeedbackMessage__Sequence__init(array, size);
  if (!success) {
    allocator.deallocate(array, allocator.state);
    return NULL;
  }
  return array;
}

void
g1_interfaces__action__PlanMotion_FeedbackMessage__Sequence__destroy(g1_interfaces__action__PlanMotion_FeedbackMessage__Sequence * array)
{
  rcutils_allocator_t allocator = rcutils_get_default_allocator();
  if (array) {
    g1_interfaces__action__PlanMotion_FeedbackMessage__Sequence__fini(array);
  }
  allocator.deallocate(array, allocator.state);
}

bool
g1_interfaces__action__PlanMotion_FeedbackMessage__Sequence__are_equal(const g1_interfaces__action__PlanMotion_FeedbackMessage__Sequence * lhs, const g1_interfaces__action__PlanMotion_FeedbackMessage__Sequence * rhs)
{
  if (!lhs || !rhs) {
    return false;
  }
  if (lhs->size != rhs->size) {
    return false;
  }
  for (size_t i = 0; i < lhs->size; ++i) {
    if (!g1_interfaces__action__PlanMotion_FeedbackMessage__are_equal(&(lhs->data[i]), &(rhs->data[i]))) {
      return false;
    }
  }
  return true;
}

bool
g1_interfaces__action__PlanMotion_FeedbackMessage__Sequence__copy(
  const g1_interfaces__action__PlanMotion_FeedbackMessage__Sequence * input,
  g1_interfaces__action__PlanMotion_FeedbackMessage__Sequence * output)
{
  if (!input || !output) {
    return false;
  }
  if (output->capacity < input->size) {
    const size_t allocation_size =
      input->size * sizeof(g1_interfaces__action__PlanMotion_FeedbackMessage);
    rcutils_allocator_t allocator = rcutils_get_default_allocator();
    g1_interfaces__action__PlanMotion_FeedbackMessage * data =
      (g1_interfaces__action__PlanMotion_FeedbackMessage *)allocator.reallocate(
      output->data, allocation_size, allocator.state);
    if (!data) {
      return false;
    }
    // If reallocation succeeded, memory may or may not have been moved
    // to fulfill the allocation request, invalidating output->data.
    output->data = data;
    for (size_t i = output->capacity; i < input->size; ++i) {
      if (!g1_interfaces__action__PlanMotion_FeedbackMessage__init(&output->data[i])) {
        // If initialization of any new item fails, roll back
        // all previously initialized items. Existing items
        // in output are to be left unmodified.
        for (; i-- > output->capacity; ) {
          g1_interfaces__action__PlanMotion_FeedbackMessage__fini(&output->data[i]);
        }
        return false;
      }
    }
    output->capacity = input->size;
  }
  output->size = input->size;
  for (size_t i = 0; i < input->size; ++i) {
    if (!g1_interfaces__action__PlanMotion_FeedbackMessage__copy(
        &(input->data[i]), &(output->data[i])))
    {
      return false;
    }
  }
  return true;
}
