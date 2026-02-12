// generated from rosidl_generator_cpp/resource/idl__struct.hpp.em
// with input from g1_interfaces:msg/ExecuteStatus.idl
// generated code does not contain a copyright notice

#ifndef G1_INTERFACES__MSG__DETAIL__EXECUTE_STATUS__STRUCT_HPP_
#define G1_INTERFACES__MSG__DETAIL__EXECUTE_STATUS__STRUCT_HPP_

#include <algorithm>
#include <array>
#include <cstdint>
#include <memory>
#include <string>
#include <vector>

#include "rosidl_runtime_cpp/bounded_vector.hpp"
#include "rosidl_runtime_cpp/message_initialization.hpp"


// Include directives for member types
// Member 'object_info'
#include "g1_interfaces/msg/detail/object_info__struct.hpp"
// Member 'err'
#include "g1_interfaces/msg/detail/err_msg__struct.hpp"
// Member 'arm_states'
#include "g1_interfaces/msg/detail/arm_states__struct.hpp"

#ifndef _WIN32
# define DEPRECATED__g1_interfaces__msg__ExecuteStatus __attribute__((deprecated))
#else
# define DEPRECATED__g1_interfaces__msg__ExecuteStatus __declspec(deprecated)
#endif

namespace g1_interfaces
{

namespace msg
{

// message struct
template<class ContainerAllocator>
struct ExecuteStatus_
{
  using Type = ExecuteStatus_<ContainerAllocator>;

  explicit ExecuteStatus_(rosidl_runtime_cpp::MessageInitialization _init = rosidl_runtime_cpp::MessageInitialization::ALL)
  : object_info(_init),
    err(_init),
    arm_states(_init)
  {
    if (rosidl_runtime_cpp::MessageInitialization::ALL == _init ||
      rosidl_runtime_cpp::MessageInitialization::ZERO == _init)
    {
      this->time_use = 0.0f;
      this->info = "";
      this->current_phase = 0;
      this->success = false;
      this->retryable = "";
    }
  }

  explicit ExecuteStatus_(const ContainerAllocator & _alloc, rosidl_runtime_cpp::MessageInitialization _init = rosidl_runtime_cpp::MessageInitialization::ALL)
  : object_info(_alloc, _init),
    info(_alloc),
    err(_alloc, _init),
    arm_states(_alloc, _init),
    retryable(_alloc)
  {
    if (rosidl_runtime_cpp::MessageInitialization::ALL == _init ||
      rosidl_runtime_cpp::MessageInitialization::ZERO == _init)
    {
      this->time_use = 0.0f;
      this->info = "";
      this->current_phase = 0;
      this->success = false;
      this->retryable = "";
    }
  }

  // field types and members
  using _object_info_type =
    g1_interfaces::msg::ObjectInfo_<ContainerAllocator>;
  _object_info_type object_info;
  using _time_use_type =
    float;
  _time_use_type time_use;
  using _info_type =
    std::basic_string<char, std::char_traits<char>, typename std::allocator_traits<ContainerAllocator>::template rebind_alloc<char>>;
  _info_type info;
  using _current_phase_type =
    uint8_t;
  _current_phase_type current_phase;
  using _success_type =
    bool;
  _success_type success;
  using _err_type =
    g1_interfaces::msg::ErrMsg_<ContainerAllocator>;
  _err_type err;
  using _arm_states_type =
    g1_interfaces::msg::ArmStates_<ContainerAllocator>;
  _arm_states_type arm_states;
  using _retryable_type =
    std::basic_string<char, std::char_traits<char>, typename std::allocator_traits<ContainerAllocator>::template rebind_alloc<char>>;
  _retryable_type retryable;

  // setters for named parameter idiom
  Type & set__object_info(
    const g1_interfaces::msg::ObjectInfo_<ContainerAllocator> & _arg)
  {
    this->object_info = _arg;
    return *this;
  }
  Type & set__time_use(
    const float & _arg)
  {
    this->time_use = _arg;
    return *this;
  }
  Type & set__info(
    const std::basic_string<char, std::char_traits<char>, typename std::allocator_traits<ContainerAllocator>::template rebind_alloc<char>> & _arg)
  {
    this->info = _arg;
    return *this;
  }
  Type & set__current_phase(
    const uint8_t & _arg)
  {
    this->current_phase = _arg;
    return *this;
  }
  Type & set__success(
    const bool & _arg)
  {
    this->success = _arg;
    return *this;
  }
  Type & set__err(
    const g1_interfaces::msg::ErrMsg_<ContainerAllocator> & _arg)
  {
    this->err = _arg;
    return *this;
  }
  Type & set__arm_states(
    const g1_interfaces::msg::ArmStates_<ContainerAllocator> & _arg)
  {
    this->arm_states = _arg;
    return *this;
  }
  Type & set__retryable(
    const std::basic_string<char, std::char_traits<char>, typename std::allocator_traits<ContainerAllocator>::template rebind_alloc<char>> & _arg)
  {
    this->retryable = _arg;
    return *this;
  }

  // constant declarations
  static constexpr uint8_t PHASE_IDLE =
    0u;
  static constexpr uint8_t PHASE_1_GRASP_APPROACH =
    1u;
  static constexpr uint8_t PHASE_2_GRIPPER_CLOSE =
    2u;
  static constexpr uint8_t PHASE_3_RETREAT_APPROACH =
    3u;
  static constexpr uint8_t PHASE_4_GRIPPER_OPEN =
    4u;
  static constexpr uint8_t PHASE_5_PLACE_RETREAT =
    5u;
  static constexpr uint8_t PHASE_COMPLETE =
    6u;

  // pointer types
  using RawPtr =
    g1_interfaces::msg::ExecuteStatus_<ContainerAllocator> *;
  using ConstRawPtr =
    const g1_interfaces::msg::ExecuteStatus_<ContainerAllocator> *;
  using SharedPtr =
    std::shared_ptr<g1_interfaces::msg::ExecuteStatus_<ContainerAllocator>>;
  using ConstSharedPtr =
    std::shared_ptr<g1_interfaces::msg::ExecuteStatus_<ContainerAllocator> const>;

  template<typename Deleter = std::default_delete<
      g1_interfaces::msg::ExecuteStatus_<ContainerAllocator>>>
  using UniquePtrWithDeleter =
    std::unique_ptr<g1_interfaces::msg::ExecuteStatus_<ContainerAllocator>, Deleter>;

  using UniquePtr = UniquePtrWithDeleter<>;

  template<typename Deleter = std::default_delete<
      g1_interfaces::msg::ExecuteStatus_<ContainerAllocator>>>
  using ConstUniquePtrWithDeleter =
    std::unique_ptr<g1_interfaces::msg::ExecuteStatus_<ContainerAllocator> const, Deleter>;
  using ConstUniquePtr = ConstUniquePtrWithDeleter<>;

  using WeakPtr =
    std::weak_ptr<g1_interfaces::msg::ExecuteStatus_<ContainerAllocator>>;
  using ConstWeakPtr =
    std::weak_ptr<g1_interfaces::msg::ExecuteStatus_<ContainerAllocator> const>;

  // pointer types similar to ROS 1, use SharedPtr / ConstSharedPtr instead
  // NOTE: Can't use 'using' here because GNU C++ can't parse attributes properly
  typedef DEPRECATED__g1_interfaces__msg__ExecuteStatus
    std::shared_ptr<g1_interfaces::msg::ExecuteStatus_<ContainerAllocator>>
    Ptr;
  typedef DEPRECATED__g1_interfaces__msg__ExecuteStatus
    std::shared_ptr<g1_interfaces::msg::ExecuteStatus_<ContainerAllocator> const>
    ConstPtr;

  // comparison operators
  bool operator==(const ExecuteStatus_ & other) const
  {
    if (this->object_info != other.object_info) {
      return false;
    }
    if (this->time_use != other.time_use) {
      return false;
    }
    if (this->info != other.info) {
      return false;
    }
    if (this->current_phase != other.current_phase) {
      return false;
    }
    if (this->success != other.success) {
      return false;
    }
    if (this->err != other.err) {
      return false;
    }
    if (this->arm_states != other.arm_states) {
      return false;
    }
    if (this->retryable != other.retryable) {
      return false;
    }
    return true;
  }
  bool operator!=(const ExecuteStatus_ & other) const
  {
    return !this->operator==(other);
  }
};  // struct ExecuteStatus_

// alias to use template instance with default allocator
using ExecuteStatus =
  g1_interfaces::msg::ExecuteStatus_<std::allocator<void>>;

// constant definitions
#if __cplusplus < 201703L
// static constexpr member variable definitions are only needed in C++14 and below, deprecated in C++17
template<typename ContainerAllocator>
constexpr uint8_t ExecuteStatus_<ContainerAllocator>::PHASE_IDLE;
#endif  // __cplusplus < 201703L
#if __cplusplus < 201703L
// static constexpr member variable definitions are only needed in C++14 and below, deprecated in C++17
template<typename ContainerAllocator>
constexpr uint8_t ExecuteStatus_<ContainerAllocator>::PHASE_1_GRASP_APPROACH;
#endif  // __cplusplus < 201703L
#if __cplusplus < 201703L
// static constexpr member variable definitions are only needed in C++14 and below, deprecated in C++17
template<typename ContainerAllocator>
constexpr uint8_t ExecuteStatus_<ContainerAllocator>::PHASE_2_GRIPPER_CLOSE;
#endif  // __cplusplus < 201703L
#if __cplusplus < 201703L
// static constexpr member variable definitions are only needed in C++14 and below, deprecated in C++17
template<typename ContainerAllocator>
constexpr uint8_t ExecuteStatus_<ContainerAllocator>::PHASE_3_RETREAT_APPROACH;
#endif  // __cplusplus < 201703L
#if __cplusplus < 201703L
// static constexpr member variable definitions are only needed in C++14 and below, deprecated in C++17
template<typename ContainerAllocator>
constexpr uint8_t ExecuteStatus_<ContainerAllocator>::PHASE_4_GRIPPER_OPEN;
#endif  // __cplusplus < 201703L
#if __cplusplus < 201703L
// static constexpr member variable definitions are only needed in C++14 and below, deprecated in C++17
template<typename ContainerAllocator>
constexpr uint8_t ExecuteStatus_<ContainerAllocator>::PHASE_5_PLACE_RETREAT;
#endif  // __cplusplus < 201703L
#if __cplusplus < 201703L
// static constexpr member variable definitions are only needed in C++14 and below, deprecated in C++17
template<typename ContainerAllocator>
constexpr uint8_t ExecuteStatus_<ContainerAllocator>::PHASE_COMPLETE;
#endif  // __cplusplus < 201703L

}  // namespace msg

}  // namespace g1_interfaces

#endif  // G1_INTERFACES__MSG__DETAIL__EXECUTE_STATUS__STRUCT_HPP_
