// generated from rosidl_generator_c/resource/idl__functions.h.em
// with input from g1_interfaces:msg/PlanTarget.idl
// generated code does not contain a copyright notice

#ifndef G1_INTERFACES__MSG__DETAIL__PLAN_TARGET__FUNCTIONS_H_
#define G1_INTERFACES__MSG__DETAIL__PLAN_TARGET__FUNCTIONS_H_

#ifdef __cplusplus
extern "C"
{
#endif

#include <stdbool.h>
#include <stdlib.h>

#include "rosidl_runtime_c/visibility_control.h"
#include "g1_interfaces/msg/rosidl_generator_c__visibility_control.h"

#include "g1_interfaces/msg/detail/plan_target__struct.h"

/// Initialize msg/PlanTarget message.
/**
 * If the init function is called twice for the same message without
 * calling fini inbetween previously allocated memory will be leaked.
 * \param[in,out] msg The previously allocated message pointer.
 * Fields without a default value will not be initialized by this function.
 * You might want to call memset(msg, 0, sizeof(
 * g1_interfaces__msg__PlanTarget
 * )) before or use
 * g1_interfaces__msg__PlanTarget__create()
 * to allocate and initialize the message.
 * \return true if initialization was successful, otherwise false
 */
ROSIDL_GENERATOR_C_PUBLIC_g1_interfaces
bool
g1_interfaces__msg__PlanTarget__init(g1_interfaces__msg__PlanTarget * msg);

/// Finalize msg/PlanTarget message.
/**
 * \param[in,out] msg The allocated message pointer.
 */
ROSIDL_GENERATOR_C_PUBLIC_g1_interfaces
void
g1_interfaces__msg__PlanTarget__fini(g1_interfaces__msg__PlanTarget * msg);

/// Create msg/PlanTarget message.
/**
 * It allocates the memory for the message, sets the memory to zero, and
 * calls
 * g1_interfaces__msg__PlanTarget__init().
 * \return The pointer to the initialized message if successful,
 * otherwise NULL
 */
ROSIDL_GENERATOR_C_PUBLIC_g1_interfaces
g1_interfaces__msg__PlanTarget *
g1_interfaces__msg__PlanTarget__create();

/// Destroy msg/PlanTarget message.
/**
 * It calls
 * g1_interfaces__msg__PlanTarget__fini()
 * and frees the memory of the message.
 * \param[in,out] msg The allocated message pointer.
 */
ROSIDL_GENERATOR_C_PUBLIC_g1_interfaces
void
g1_interfaces__msg__PlanTarget__destroy(g1_interfaces__msg__PlanTarget * msg);

/// Check for msg/PlanTarget message equality.
/**
 * \param[in] lhs The message on the left hand size of the equality operator.
 * \param[in] rhs The message on the right hand size of the equality operator.
 * \return true if messages are equal, otherwise false.
 */
ROSIDL_GENERATOR_C_PUBLIC_g1_interfaces
bool
g1_interfaces__msg__PlanTarget__are_equal(const g1_interfaces__msg__PlanTarget * lhs, const g1_interfaces__msg__PlanTarget * rhs);

/// Copy a msg/PlanTarget message.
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
g1_interfaces__msg__PlanTarget__copy(
  const g1_interfaces__msg__PlanTarget * input,
  g1_interfaces__msg__PlanTarget * output);

/// Initialize array of msg/PlanTarget messages.
/**
 * It allocates the memory for the number of elements and calls
 * g1_interfaces__msg__PlanTarget__init()
 * for each element of the array.
 * \param[in,out] array The allocated array pointer.
 * \param[in] size The size / capacity of the array.
 * \return true if initialization was successful, otherwise false
 * If the array pointer is valid and the size is zero it is guaranteed
 # to return true.
 */
ROSIDL_GENERATOR_C_PUBLIC_g1_interfaces
bool
g1_interfaces__msg__PlanTarget__Sequence__init(g1_interfaces__msg__PlanTarget__Sequence * array, size_t size);

/// Finalize array of msg/PlanTarget messages.
/**
 * It calls
 * g1_interfaces__msg__PlanTarget__fini()
 * for each element of the array and frees the memory for the number of
 * elements.
 * \param[in,out] array The initialized array pointer.
 */
ROSIDL_GENERATOR_C_PUBLIC_g1_interfaces
void
g1_interfaces__msg__PlanTarget__Sequence__fini(g1_interfaces__msg__PlanTarget__Sequence * array);

/// Create array of msg/PlanTarget messages.
/**
 * It allocates the memory for the array and calls
 * g1_interfaces__msg__PlanTarget__Sequence__init().
 * \param[in] size The size / capacity of the array.
 * \return The pointer to the initialized array if successful, otherwise NULL
 */
ROSIDL_GENERATOR_C_PUBLIC_g1_interfaces
g1_interfaces__msg__PlanTarget__Sequence *
g1_interfaces__msg__PlanTarget__Sequence__create(size_t size);

/// Destroy array of msg/PlanTarget messages.
/**
 * It calls
 * g1_interfaces__msg__PlanTarget__Sequence__fini()
 * on the array,
 * and frees the memory of the array.
 * \param[in,out] array The initialized array pointer.
 */
ROSIDL_GENERATOR_C_PUBLIC_g1_interfaces
void
g1_interfaces__msg__PlanTarget__Sequence__destroy(g1_interfaces__msg__PlanTarget__Sequence * array);

/// Check for msg/PlanTarget message array equality.
/**
 * \param[in] lhs The message array on the left hand size of the equality operator.
 * \param[in] rhs The message array on the right hand size of the equality operator.
 * \return true if message arrays are equal in size and content, otherwise false.
 */
ROSIDL_GENERATOR_C_PUBLIC_g1_interfaces
bool
g1_interfaces__msg__PlanTarget__Sequence__are_equal(const g1_interfaces__msg__PlanTarget__Sequence * lhs, const g1_interfaces__msg__PlanTarget__Sequence * rhs);

/// Copy an array of msg/PlanTarget messages.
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
g1_interfaces__msg__PlanTarget__Sequence__copy(
  const g1_interfaces__msg__PlanTarget__Sequence * input,
  g1_interfaces__msg__PlanTarget__Sequence * output);

#ifdef __cplusplus
}
#endif

#endif  // G1_INTERFACES__MSG__DETAIL__PLAN_TARGET__FUNCTIONS_H_
