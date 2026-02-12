// generated from rosidl_generator_c/resource/idl__functions.h.em
// with input from g1_interfaces:msg/PlanTargets.idl
// generated code does not contain a copyright notice

#ifndef G1_INTERFACES__MSG__DETAIL__PLAN_TARGETS__FUNCTIONS_H_
#define G1_INTERFACES__MSG__DETAIL__PLAN_TARGETS__FUNCTIONS_H_

#ifdef __cplusplus
extern "C"
{
#endif

#include <stdbool.h>
#include <stdlib.h>

#include "rosidl_runtime_c/visibility_control.h"
#include "g1_interfaces/msg/rosidl_generator_c__visibility_control.h"

#include "g1_interfaces/msg/detail/plan_targets__struct.h"

/// Initialize msg/PlanTargets message.
/**
 * If the init function is called twice for the same message without
 * calling fini inbetween previously allocated memory will be leaked.
 * \param[in,out] msg The previously allocated message pointer.
 * Fields without a default value will not be initialized by this function.
 * You might want to call memset(msg, 0, sizeof(
 * g1_interfaces__msg__PlanTargets
 * )) before or use
 * g1_interfaces__msg__PlanTargets__create()
 * to allocate and initialize the message.
 * \return true if initialization was successful, otherwise false
 */
ROSIDL_GENERATOR_C_PUBLIC_g1_interfaces
bool
g1_interfaces__msg__PlanTargets__init(g1_interfaces__msg__PlanTargets * msg);

/// Finalize msg/PlanTargets message.
/**
 * \param[in,out] msg The allocated message pointer.
 */
ROSIDL_GENERATOR_C_PUBLIC_g1_interfaces
void
g1_interfaces__msg__PlanTargets__fini(g1_interfaces__msg__PlanTargets * msg);

/// Create msg/PlanTargets message.
/**
 * It allocates the memory for the message, sets the memory to zero, and
 * calls
 * g1_interfaces__msg__PlanTargets__init().
 * \return The pointer to the initialized message if successful,
 * otherwise NULL
 */
ROSIDL_GENERATOR_C_PUBLIC_g1_interfaces
g1_interfaces__msg__PlanTargets *
g1_interfaces__msg__PlanTargets__create();

/// Destroy msg/PlanTargets message.
/**
 * It calls
 * g1_interfaces__msg__PlanTargets__fini()
 * and frees the memory of the message.
 * \param[in,out] msg The allocated message pointer.
 */
ROSIDL_GENERATOR_C_PUBLIC_g1_interfaces
void
g1_interfaces__msg__PlanTargets__destroy(g1_interfaces__msg__PlanTargets * msg);

/// Check for msg/PlanTargets message equality.
/**
 * \param[in] lhs The message on the left hand size of the equality operator.
 * \param[in] rhs The message on the right hand size of the equality operator.
 * \return true if messages are equal, otherwise false.
 */
ROSIDL_GENERATOR_C_PUBLIC_g1_interfaces
bool
g1_interfaces__msg__PlanTargets__are_equal(const g1_interfaces__msg__PlanTargets * lhs, const g1_interfaces__msg__PlanTargets * rhs);

/// Copy a msg/PlanTargets message.
/**
 * This functions performs a deep copy, as opposed to the shallow copy that
 * plain assignment yields.
 *
 * \param[in] input The source message pointer.
 * \param[out] output The target message pointer, which must
 *   have been initialized before calling this function.
 * \return true if successful, or false if either pointer is null
 *   or memory allocation fails.
 */
ROSIDL_GENERATOR_C_PUBLIC_g1_interfaces
bool
g1_interfaces__msg__PlanTargets__copy(
  const g1_interfaces__msg__PlanTargets * input,
  g1_interfaces__msg__PlanTargets * output);

/// Initialize array of msg/PlanTargets messages.
/**
 * It allocates the memory for the number of elements and calls
 * g1_interfaces__msg__PlanTargets__init()
 * for each element of the array.
 * \param[in,out] array The allocated array pointer.
 * \param[in] size The size / capacity of the array.
 * \return true if initialization was successful, otherwise false
 * If the array pointer is valid and the size is zero it is guaranteed
 # to return true.
 */
ROSIDL_GENERATOR_C_PUBLIC_g1_interfaces
bool
g1_interfaces__msg__PlanTargets__Sequence__init(g1_interfaces__msg__PlanTargets__Sequence * array, size_t size);

/// Finalize array of msg/PlanTargets messages.
/**
 * It calls
 * g1_interfaces__msg__PlanTargets__fini()
 * for each element of the array and frees the memory for the number of
 * elements.
 * \param[in,out] array The initialized array pointer.
 */
ROSIDL_GENERATOR_C_PUBLIC_g1_interfaces
void
g1_interfaces__msg__PlanTargets__Sequence__fini(g1_interfaces__msg__PlanTargets__Sequence * array);

/// Create array of msg/PlanTargets messages.
/**
 * It allocates the memory for the array and calls
 * g1_interfaces__msg__PlanTargets__Sequence__init().
 * \param[in] size The size / capacity of the array.
 * \return The pointer to the initialized array if successful, otherwise NULL
 */
ROSIDL_GENERATOR_C_PUBLIC_g1_interfaces
g1_interfaces__msg__PlanTargets__Sequence *
g1_interfaces__msg__PlanTargets__Sequence__create(size_t size);

/// Destroy array of msg/PlanTargets messages.
/**
 * It calls
 * g1_interfaces__msg__PlanTargets__Sequence__fini()
 * on the array,
 * and frees the memory of the array.
 * \param[in,out] array The initialized array pointer.
 */
ROSIDL_GENERATOR_C_PUBLIC_g1_interfaces
void
g1_interfaces__msg__PlanTargets__Sequence__destroy(g1_interfaces__msg__PlanTargets__Sequence * array);

/// Check for msg/PlanTargets message array equality.
/**
 * \param[in] lhs The message array on the left hand size of the equality operator.
 * \param[in] rhs The message array on the right hand size of the equality operator.
 * \return true if message arrays are equal in size and content, otherwise false.
 */
ROSIDL_GENERATOR_C_PUBLIC_g1_interfaces
bool
g1_interfaces__msg__PlanTargets__Sequence__are_equal(const g1_interfaces__msg__PlanTargets__Sequence * lhs, const g1_interfaces__msg__PlanTargets__Sequence * rhs);

/// Copy an array of msg/PlanTargets messages.
/**
 * This functions performs a deep copy, as opposed to the shallow copy that
 * plain assignment yields.
 *
 * \param[in] input The source array pointer.
 * \param[out] output The target array pointer, which must
 *   have been initialized before calling this function.
 * \return true if successful, or false if either pointer
 *   is null or memory allocation fails.
 */
ROSIDL_GENERATOR_C_PUBLIC_g1_interfaces
bool
g1_interfaces__msg__PlanTargets__Sequence__copy(
  const g1_interfaces__msg__PlanTargets__Sequence * input,
  g1_interfaces__msg__PlanTargets__Sequence * output);

#ifdef __cplusplus
}
#endif

#endif  // G1_INTERFACES__MSG__DETAIL__PLAN_TARGETS__FUNCTIONS_H_
