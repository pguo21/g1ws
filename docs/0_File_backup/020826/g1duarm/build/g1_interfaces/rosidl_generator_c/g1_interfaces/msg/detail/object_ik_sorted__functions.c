// generated from rosidl_generator_c/resource/idl__functions.c.em
// with input from g1_interfaces:msg/ObjectIKSorted.idl
// generated code does not contain a copyright notice
#include "g1_interfaces/msg/detail/object_ik_sorted__functions.h"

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
// Member `grasp_target_variant`
// Member `grasp_offset_variant`
// Member `place_target_variant`
// Member `place_offset_variant`
#include "rosidl_runtime_c/string_functions.h"
// Member `q_grasp_target`
// Member `q_grasp_offset`
// Member `q_place_target`
// Member `q_place_offset`
// Member `q_offset`
// Member `q_target`
#include "rosidl_runtime_c/primitives_sequence_functions.h"
// Member `ik_grasp_target_comp`
// Member `ik_grasp_offset_comp`
// Member `ik_place_target_comp`
// Member `ik_place_offset_comp`
// Member `ik_offset_comp`
// Member `ik_target_comp`
#include "g1_interfaces/msg/detail/ik_joints_comp__functions.h"

bool
g1_interfaces__msg__ObjectIKSorted__init(g1_interfaces__msg__ObjectIKSorted * msg)
{
  if (!msg) {
    return false;
  }
  // ik_success
  // object_info
  if (!g1_interfaces__msg__ObjectInfo__init(&msg->object_info)) {
    g1_interfaces__msg__ObjectIKSorted__fini(msg);
    return false;
  }
  // action_info
  if (!g1_interfaces__msg__ActionInfo__init(&msg->action_info)) {
    g1_interfaces__msg__ObjectIKSorted__fini(msg);
    return false;
  }
  // action_comp
  if (!g1_interfaces__msg__ActionComp__init(&msg->action_comp)) {
    g1_interfaces__msg__ObjectIKSorted__fini(msg);
    return false;
  }
  // q_sol_id
  // grasp_target_variant
  if (!rosidl_runtime_c__String__init(&msg->grasp_target_variant)) {
    g1_interfaces__msg__ObjectIKSorted__fini(msg);
    return false;
  }
  // grasp_offset_variant
  if (!rosidl_runtime_c__String__init(&msg->grasp_offset_variant)) {
    g1_interfaces__msg__ObjectIKSorted__fini(msg);
    return false;
  }
  // q_grasp_target
  if (!rosidl_runtime_c__double__Sequence__init(&msg->q_grasp_target, 0)) {
    g1_interfaces__msg__ObjectIKSorted__fini(msg);
    return false;
  }
  // q_grasp_offset
  if (!rosidl_runtime_c__double__Sequence__init(&msg->q_grasp_offset, 0)) {
    g1_interfaces__msg__ObjectIKSorted__fini(msg);
    return false;
  }
  // ik_grasp_target_comp
  if (!g1_interfaces__msg__IKJointsComp__init(&msg->ik_grasp_target_comp)) {
    g1_interfaces__msg__ObjectIKSorted__fini(msg);
    return false;
  }
  // ik_grasp_offset_comp
  if (!g1_interfaces__msg__IKJointsComp__init(&msg->ik_grasp_offset_comp)) {
    g1_interfaces__msg__ObjectIKSorted__fini(msg);
    return false;
  }
  // grasp_total_cost
  // place_target_variant
  if (!rosidl_runtime_c__String__init(&msg->place_target_variant)) {
    g1_interfaces__msg__ObjectIKSorted__fini(msg);
    return false;
  }
  // place_offset_variant
  if (!rosidl_runtime_c__String__init(&msg->place_offset_variant)) {
    g1_interfaces__msg__ObjectIKSorted__fini(msg);
    return false;
  }
  // q_place_target
  if (!rosidl_runtime_c__double__Sequence__init(&msg->q_place_target, 0)) {
    g1_interfaces__msg__ObjectIKSorted__fini(msg);
    return false;
  }
  // q_place_offset
  if (!rosidl_runtime_c__double__Sequence__init(&msg->q_place_offset, 0)) {
    g1_interfaces__msg__ObjectIKSorted__fini(msg);
    return false;
  }
  // ik_place_target_comp
  if (!g1_interfaces__msg__IKJointsComp__init(&msg->ik_place_target_comp)) {
    g1_interfaces__msg__ObjectIKSorted__fini(msg);
    return false;
  }
  // ik_place_offset_comp
  if (!g1_interfaces__msg__IKJointsComp__init(&msg->ik_place_offset_comp)) {
    g1_interfaces__msg__ObjectIKSorted__fini(msg);
    return false;
  }
  // place_total_cost
  // q_offset
  if (!rosidl_runtime_c__double__Sequence__init(&msg->q_offset, 0)) {
    g1_interfaces__msg__ObjectIKSorted__fini(msg);
    return false;
  }
  // q_target
  if (!rosidl_runtime_c__double__Sequence__init(&msg->q_target, 0)) {
    g1_interfaces__msg__ObjectIKSorted__fini(msg);
    return false;
  }
  // ik_offset_comp
  if (!g1_interfaces__msg__IKJointsComp__init(&msg->ik_offset_comp)) {
    g1_interfaces__msg__ObjectIKSorted__fini(msg);
    return false;
  }
  // ik_target_comp
  if (!g1_interfaces__msg__IKJointsComp__init(&msg->ik_target_comp)) {
    g1_interfaces__msg__ObjectIKSorted__fini(msg);
    return false;
  }
  // sort_cost
  return true;
}

void
g1_interfaces__msg__ObjectIKSorted__fini(g1_interfaces__msg__ObjectIKSorted * msg)
{
  if (!msg) {
    return;
  }
  // ik_success
  // object_info
  g1_interfaces__msg__ObjectInfo__fini(&msg->object_info);
  // action_info
  g1_interfaces__msg__ActionInfo__fini(&msg->action_info);
  // action_comp
  g1_interfaces__msg__ActionComp__fini(&msg->action_comp);
  // q_sol_id
  // grasp_target_variant
  rosidl_runtime_c__String__fini(&msg->grasp_target_variant);
  // grasp_offset_variant
  rosidl_runtime_c__String__fini(&msg->grasp_offset_variant);
  // q_grasp_target
  rosidl_runtime_c__double__Sequence__fini(&msg->q_grasp_target);
  // q_grasp_offset
  rosidl_runtime_c__double__Sequence__fini(&msg->q_grasp_offset);
  // ik_grasp_target_comp
  g1_interfaces__msg__IKJointsComp__fini(&msg->ik_grasp_target_comp);
  // ik_grasp_offset_comp
  g1_interfaces__msg__IKJointsComp__fini(&msg->ik_grasp_offset_comp);
  // grasp_total_cost
  // place_target_variant
  rosidl_runtime_c__String__fini(&msg->place_target_variant);
  // place_offset_variant
  rosidl_runtime_c__String__fini(&msg->place_offset_variant);
  // q_place_target
  rosidl_runtime_c__double__Sequence__fini(&msg->q_place_target);
  // q_place_offset
  rosidl_runtime_c__double__Sequence__fini(&msg->q_place_offset);
  // ik_place_target_comp
  g1_interfaces__msg__IKJointsComp__fini(&msg->ik_place_target_comp);
  // ik_place_offset_comp
  g1_interfaces__msg__IKJointsComp__fini(&msg->ik_place_offset_comp);
  // place_total_cost
  // q_offset
  rosidl_runtime_c__double__Sequence__fini(&msg->q_offset);
  // q_target
  rosidl_runtime_c__double__Sequence__fini(&msg->q_target);
  // ik_offset_comp
  g1_interfaces__msg__IKJointsComp__fini(&msg->ik_offset_comp);
  // ik_target_comp
  g1_interfaces__msg__IKJointsComp__fini(&msg->ik_target_comp);
  // sort_cost
}

bool
g1_interfaces__msg__ObjectIKSorted__are_equal(const g1_interfaces__msg__ObjectIKSorted * lhs, const g1_interfaces__msg__ObjectIKSorted * rhs)
{
  if (!lhs || !rhs) {
    return false;
  }
  // ik_success
  if (lhs->ik_success != rhs->ik_success) {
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
  // grasp_target_variant
  if (!rosidl_runtime_c__String__are_equal(
      &(lhs->grasp_target_variant), &(rhs->grasp_target_variant)))
  {
    return false;
  }
  // grasp_offset_variant
  if (!rosidl_runtime_c__String__are_equal(
      &(lhs->grasp_offset_variant), &(rhs->grasp_offset_variant)))
  {
    return false;
  }
  // q_grasp_target
  if (!rosidl_runtime_c__double__Sequence__are_equal(
      &(lhs->q_grasp_target), &(rhs->q_grasp_target)))
  {
    return false;
  }
  // q_grasp_offset
  if (!rosidl_runtime_c__double__Sequence__are_equal(
      &(lhs->q_grasp_offset), &(rhs->q_grasp_offset)))
  {
    return false;
  }
  // ik_grasp_target_comp
  if (!g1_interfaces__msg__IKJointsComp__are_equal(
      &(lhs->ik_grasp_target_comp), &(rhs->ik_grasp_target_comp)))
  {
    return false;
  }
  // ik_grasp_offset_comp
  if (!g1_interfaces__msg__IKJointsComp__are_equal(
      &(lhs->ik_grasp_offset_comp), &(rhs->ik_grasp_offset_comp)))
  {
    return false;
  }
  // grasp_total_cost
  if (lhs->grasp_total_cost != rhs->grasp_total_cost) {
    return false;
  }
  // place_target_variant
  if (!rosidl_runtime_c__String__are_equal(
      &(lhs->place_target_variant), &(rhs->place_target_variant)))
  {
    return false;
  }
  // place_offset_variant
  if (!rosidl_runtime_c__String__are_equal(
      &(lhs->place_offset_variant), &(rhs->place_offset_variant)))
  {
    return false;
  }
  // q_place_target
  if (!rosidl_runtime_c__double__Sequence__are_equal(
      &(lhs->q_place_target), &(rhs->q_place_target)))
  {
    return false;
  }
  // q_place_offset
  if (!rosidl_runtime_c__double__Sequence__are_equal(
      &(lhs->q_place_offset), &(rhs->q_place_offset)))
  {
    return false;
  }
  // ik_place_target_comp
  if (!g1_interfaces__msg__IKJointsComp__are_equal(
      &(lhs->ik_place_target_comp), &(rhs->ik_place_target_comp)))
  {
    return false;
  }
  // ik_place_offset_comp
  if (!g1_interfaces__msg__IKJointsComp__are_equal(
      &(lhs->ik_place_offset_comp), &(rhs->ik_place_offset_comp)))
  {
    return false;
  }
  // place_total_cost
  if (lhs->place_total_cost != rhs->place_total_cost) {
    return false;
  }
  // q_offset
  if (!rosidl_runtime_c__double__Sequence__are_equal(
      &(lhs->q_offset), &(rhs->q_offset)))
  {
    return false;
  }
  // q_target
  if (!rosidl_runtime_c__double__Sequence__are_equal(
      &(lhs->q_target), &(rhs->q_target)))
  {
    return false;
  }
  // ik_offset_comp
  if (!g1_interfaces__msg__IKJointsComp__are_equal(
      &(lhs->ik_offset_comp), &(rhs->ik_offset_comp)))
  {
    return false;
  }
  // ik_target_comp
  if (!g1_interfaces__msg__IKJointsComp__are_equal(
      &(lhs->ik_target_comp), &(rhs->ik_target_comp)))
  {
    return false;
  }
  // sort_cost
  if (lhs->sort_cost != rhs->sort_cost) {
    return false;
  }
  return true;
}

bool
g1_interfaces__msg__ObjectIKSorted__copy(
  const g1_interfaces__msg__ObjectIKSorted * input,
  g1_interfaces__msg__ObjectIKSorted * output)
{
  if (!input || !output) {
    return false;
  }
  // ik_success
  output->ik_success = input->ik_success;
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
  // grasp_target_variant
  if (!rosidl_runtime_c__String__copy(
      &(input->grasp_target_variant), &(output->grasp_target_variant)))
  {
    return false;
  }
  // grasp_offset_variant
  if (!rosidl_runtime_c__String__copy(
      &(input->grasp_offset_variant), &(output->grasp_offset_variant)))
  {
    return false;
  }
  // q_grasp_target
  if (!rosidl_runtime_c__double__Sequence__copy(
      &(input->q_grasp_target), &(output->q_grasp_target)))
  {
    return false;
  }
  // q_grasp_offset
  if (!rosidl_runtime_c__double__Sequence__copy(
      &(input->q_grasp_offset), &(output->q_grasp_offset)))
  {
    return false;
  }
  // ik_grasp_target_comp
  if (!g1_interfaces__msg__IKJointsComp__copy(
      &(input->ik_grasp_target_comp), &(output->ik_grasp_target_comp)))
  {
    return false;
  }
  // ik_grasp_offset_comp
  if (!g1_interfaces__msg__IKJointsComp__copy(
      &(input->ik_grasp_offset_comp), &(output->ik_grasp_offset_comp)))
  {
    return false;
  }
  // grasp_total_cost
  output->grasp_total_cost = input->grasp_total_cost;
  // place_target_variant
  if (!rosidl_runtime_c__String__copy(
      &(input->place_target_variant), &(output->place_target_variant)))
  {
    return false;
  }
  // place_offset_variant
  if (!rosidl_runtime_c__String__copy(
      &(input->place_offset_variant), &(output->place_offset_variant)))
  {
    return false;
  }
  // q_place_target
  if (!rosidl_runtime_c__double__Sequence__copy(
      &(input->q_place_target), &(output->q_place_target)))
  {
    return false;
  }
  // q_place_offset
  if (!rosidl_runtime_c__double__Sequence__copy(
      &(input->q_place_offset), &(output->q_place_offset)))
  {
    return false;
  }
  // ik_place_target_comp
  if (!g1_interfaces__msg__IKJointsComp__copy(
      &(input->ik_place_target_comp), &(output->ik_place_target_comp)))
  {
    return false;
  }
  // ik_place_offset_comp
  if (!g1_interfaces__msg__IKJointsComp__copy(
      &(input->ik_place_offset_comp), &(output->ik_place_offset_comp)))
  {
    return false;
  }
  // place_total_cost
  output->place_total_cost = input->place_total_cost;
  // q_offset
  if (!rosidl_runtime_c__double__Sequence__copy(
      &(input->q_offset), &(output->q_offset)))
  {
    return false;
  }
  // q_target
  if (!rosidl_runtime_c__double__Sequence__copy(
      &(input->q_target), &(output->q_target)))
  {
    return false;
  }
  // ik_offset_comp
  if (!g1_interfaces__msg__IKJointsComp__copy(
      &(input->ik_offset_comp), &(output->ik_offset_comp)))
  {
    return false;
  }
  // ik_target_comp
  if (!g1_interfaces__msg__IKJointsComp__copy(
      &(input->ik_target_comp), &(output->ik_target_comp)))
  {
    return false;
  }
  // sort_cost
  output->sort_cost = input->sort_cost;
  return true;
}

g1_interfaces__msg__ObjectIKSorted *
g1_interfaces__msg__ObjectIKSorted__create()
{
  rcutils_allocator_t allocator = rcutils_get_default_allocator();
  g1_interfaces__msg__ObjectIKSorted * msg = (g1_interfaces__msg__ObjectIKSorted *)allocator.allocate(sizeof(g1_interfaces__msg__ObjectIKSorted), allocator.state);
  if (!msg) {
    return NULL;
  }
  memset(msg, 0, sizeof(g1_interfaces__msg__ObjectIKSorted));
  bool success = g1_interfaces__msg__ObjectIKSorted__init(msg);
  if (!success) {
    allocator.deallocate(msg, allocator.state);
    return NULL;
  }
  return msg;
}

void
g1_interfaces__msg__ObjectIKSorted__destroy(g1_interfaces__msg__ObjectIKSorted * msg)
{
  rcutils_allocator_t allocator = rcutils_get_default_allocator();
  if (msg) {
    g1_interfaces__msg__ObjectIKSorted__fini(msg);
  }
  allocator.deallocate(msg, allocator.state);
}


bool
g1_interfaces__msg__ObjectIKSorted__Sequence__init(g1_interfaces__msg__ObjectIKSorted__Sequence * array, size_t size)
{
  if (!array) {
    return false;
  }
  rcutils_allocator_t allocator = rcutils_get_default_allocator();
  g1_interfaces__msg__ObjectIKSorted * data = NULL;

  if (size) {
    data = (g1_interfaces__msg__ObjectIKSorted *)allocator.zero_allocate(size, sizeof(g1_interfaces__msg__ObjectIKSorted), allocator.state);
    if (!data) {
      return false;
    }
    // initialize all array elements
    size_t i;
    for (i = 0; i < size; ++i) {
      bool success = g1_interfaces__msg__ObjectIKSorted__init(&data[i]);
      if (!success) {
        break;
      }
    }
    if (i < size) {
      // if initialization failed finalize the already initialized array elements
      for (; i > 0; --i) {
        g1_interfaces__msg__ObjectIKSorted__fini(&data[i - 1]);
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
g1_interfaces__msg__ObjectIKSorted__Sequence__fini(g1_interfaces__msg__ObjectIKSorted__Sequence * array)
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
      g1_interfaces__msg__ObjectIKSorted__fini(&array->data[i]);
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

g1_interfaces__msg__ObjectIKSorted__Sequence *
g1_interfaces__msg__ObjectIKSorted__Sequence__create(size_t size)
{
  rcutils_allocator_t allocator = rcutils_get_default_allocator();
  g1_interfaces__msg__ObjectIKSorted__Sequence * array = (g1_interfaces__msg__ObjectIKSorted__Sequence *)allocator.allocate(sizeof(g1_interfaces__msg__ObjectIKSorted__Sequence), allocator.state);
  if (!array) {
    return NULL;
  }
  bool success = g1_interfaces__msg__ObjectIKSorted__Sequence__init(array, size);
  if (!success) {
    allocator.deallocate(array, allocator.state);
    return NULL;
  }
  return array;
}

void
g1_interfaces__msg__ObjectIKSorted__Sequence__destroy(g1_interfaces__msg__ObjectIKSorted__Sequence * array)
{
  rcutils_allocator_t allocator = rcutils_get_default_allocator();
  if (array) {
    g1_interfaces__msg__ObjectIKSorted__Sequence__fini(array);
  }
  allocator.deallocate(array, allocator.state);
}

bool
g1_interfaces__msg__ObjectIKSorted__Sequence__are_equal(const g1_interfaces__msg__ObjectIKSorted__Sequence * lhs, const g1_interfaces__msg__ObjectIKSorted__Sequence * rhs)
{
  if (!lhs || !rhs) {
    return false;
  }
  if (lhs->size != rhs->size) {
    return false;
  }
  for (size_t i = 0; i < lhs->size; ++i) {
    if (!g1_interfaces__msg__ObjectIKSorted__are_equal(&(lhs->data[i]), &(rhs->data[i]))) {
      return false;
    }
  }
  return true;
}

bool
g1_interfaces__msg__ObjectIKSorted__Sequence__copy(
  const g1_interfaces__msg__ObjectIKSorted__Sequence * input,
  g1_interfaces__msg__ObjectIKSorted__Sequence * output)
{
  if (!input || !output) {
    return false;
  }
  if (output->capacity < input->size) {
    const size_t allocation_size =
      input->size * sizeof(g1_interfaces__msg__ObjectIKSorted);
    rcutils_allocator_t allocator = rcutils_get_default_allocator();
    g1_interfaces__msg__ObjectIKSorted * data =
      (g1_interfaces__msg__ObjectIKSorted *)allocator.reallocate(
      output->data, allocation_size, allocator.state);
    if (!data) {
      return false;
    }
    // If reallocation succeeded, memory may or may not have been moved
    // to fulfill the allocation request, invalidating output->data.
    output->data = data;
    for (size_t i = output->capacity; i < input->size; ++i) {
      if (!g1_interfaces__msg__ObjectIKSorted__init(&output->data[i])) {
        // If initialization of any new item fails, roll back
        // all previously initialized items. Existing items
        // in output are to be left unmodified.
        for (; i-- > output->capacity; ) {
          g1_interfaces__msg__ObjectIKSorted__fini(&output->data[i]);
        }
        return false;
      }
    }
    output->capacity = input->size;
  }
  output->size = input->size;
  for (size_t i = 0; i < input->size; ++i) {
    if (!g1_interfaces__msg__ObjectIKSorted__copy(
        &(input->data[i]), &(output->data[i])))
    {
      return false;
    }
  }
  return true;
}
