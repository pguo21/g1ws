// generated from rosidl_generator_cpp/resource/idl__struct.hpp.em
// with input from g1_interfaces:msg/TrajStatus.idl
// generated code does not contain a copyright notice

#ifndef G1_INTERFACES__MSG__DETAIL__TRAJ_STATUS__STRUCT_HPP_
#define G1_INTERFACES__MSG__DETAIL__TRAJ_STATUS__STRUCT_HPP_

#include <algorithm>
#include <array>
#include <cstdint>
#include <memory>
#include <string>
#include <vector>

#include "rosidl_runtime_cpp/bounded_vector.hpp"
#include "rosidl_runtime_cpp/message_initialization.hpp"


// Include directives for member types
// Member 'time_use'
#include "builtin_interfaces/msg/detail/duration__struct.hpp"
// Member 'joint_actual'
// Member 'joint_desired'
// Member 'joint_error'
#include "g1_interfaces/msg/detail/joint_quantity__struct.hpp"

#ifndef _WIN32
# define DEPRECATED__g1_interfaces__msg__TrajStatus __attribute__((deprecated))
#else
# define DEPRECATED__g1_interfaces__msg__TrajStatus __declspec(deprecated)
#endif

namespace g1_interfaces
{

namespace msg
{

// message struct
template<class ContainerAllocator>
struct TrajStatus_
{
  using Type = TrajStatus_<ContainerAllocator>;

  explicit TrajStatus_(rosidl_runtime_cpp::MessageInitialization _init = rosidl_runtime_cpp::MessageInitialization::ALL)
  : time_use(_init)
  {
    (void)_init;
  }

  explicit TrajStatus_(const ContainerAllocator & _alloc, rosidl_runtime_cpp::MessageInitialization _init = rosidl_runtime_cpp::MessageInitialization::ALL)
  : time_use(_alloc, _init)
  {
    (void)_init;
  }

  // field types and members
  using _time_use_type =
    builtin_interfaces::msg::Duration_<ContainerAllocator>;
  _time_use_type time_use;
  using _joint_names_type =
    std::vector<std::basic_string<char, std::char_traits<char>, typename std::allocator_traits<ContainerAllocator>::template rebind_alloc<char>>, typename std::allocator_traits<ContainerAllocator>::template rebind_alloc<std::basic_string<char, std::char_traits<char>, typename std::allocator_traits<ContainerAllocator>::template rebind_alloc<char>>>>;
  _joint_names_type joint_names;
  using _joint_actual_type =
    std::vector<g1_interfaces::msg::JointQuantity_<ContainerAllocator>, typename std::allocator_traits<ContainerAllocator>::template rebind_alloc<g1_interfaces::msg::JointQuantity_<ContainerAllocator>>>;
  _joint_actual_type joint_actual;
  using _joint_desired_type =
    std::vector<g1_interfaces::msg::JointQuantity_<ContainerAllocator>, typename std::allocator_traits<ContainerAllocator>::template rebind_alloc<g1_interfaces::msg::JointQuantity_<ContainerAllocator>>>;
  _joint_desired_type joint_desired;
  using _joint_error_type =
    std::vector<g1_interfaces::msg::JointQuantity_<ContainerAllocator>, typename std::allocator_traits<ContainerAllocator>::template rebind_alloc<g1_interfaces::msg::JointQuantity_<ContainerAllocator>>>;
  _joint_error_type joint_error;

  // setters for named parameter idiom
  Type & set__time_use(
    const builtin_interfaces::msg::Duration_<ContainerAllocator> & _arg)
  {
    this->time_use = _arg;
    return *this;
  }
  Type & set__joint_names(
    const std::vector<std::basic_string<char, std::char_traits<char>, typename std::allocator_traits<ContainerAllocator>::template rebind_alloc<char>>, typename std::allocator_traits<ContainerAllocator>::template rebind_alloc<std::basic_string<char, std::char_traits<char>, typename std::allocator_traits<ContainerAllocator>::template rebind_alloc<char>>>> & _arg)
  {
    this->joint_names = _arg;
    return *this;
  }
  Type & set__joint_actual(
    const std::vector<g1_interfaces::msg::JointQuantity_<ContainerAllocator>, typename std::allocator_traits<ContainerAllocator>::template rebind_alloc<g1_interfaces::msg::JointQuantity_<ContainerAllocator>>> & _arg)
  {
    this->joint_actual = _arg;
    return *this;
  }
  Type & set__joint_desired(
    const std::vector<g1_interfaces::msg::JointQuantity_<ContainerAllocator>, typename std::allocator_traits<ContainerAllocator>::template rebind_alloc<g1_interfaces::msg::JointQuantity_<ContainerAllocator>>> & _arg)
  {
    this->joint_desired = _arg;
    return *this;
  }
  Type & set__joint_error(
    const std::vector<g1_interfaces::msg::JointQuantity_<ContainerAllocator>, typename std::allocator_traits<ContainerAllocator>::template rebind_alloc<g1_interfaces::msg::JointQuantity_<ContainerAllocator>>> & _arg)
  {
    this->joint_error = _arg;
    return *this;
  }

  // constant declarations

  // pointer types
  using RawPtr =
    g1_interfaces::msg::TrajStatus_<ContainerAllocator> *;
  using ConstRawPtr =
    const g1_interfaces::msg::TrajStatus_<ContainerAllocator> *;
  using SharedPtr =
    std::shared_ptr<g1_interfaces::msg::TrajStatus_<ContainerAllocator>>;
  using ConstSharedPtr =
    std::shared_ptr<g1_interfaces::msg::TrajStatus_<ContainerAllocator> const>;

  template<typename Deleter = std::default_delete<
      g1_interfaces::msg::TrajStatus_<ContainerAllocator>>>
  using UniquePtrWithDeleter =
    std::unique_ptr<g1_interfaces::msg::TrajStatus_<ContainerAllocator>, Deleter>;

  using UniquePtr = UniquePtrWithDeleter<>;

  template<typename Deleter = std::default_delete<
      g1_interfaces::msg::TrajStatus_<ContainerAllocator>>>
  using ConstUniquePtrWithDeleter =
    std::unique_ptr<g1_interfaces::msg::TrajStatus_<ContainerAllocator> const, Deleter>;
  using ConstUniquePtr = ConstUniquePtrWithDeleter<>;

  using WeakPtr =
    std::weak_ptr<g1_interfaces::msg::TrajStatus_<ContainerAllocator>>;
  using ConstWeakPtr =
    std::weak_ptr<g1_interfaces::msg::TrajStatus_<ContainerAllocator> const>;

  // pointer types similar to ROS 1, use SharedPtr / ConstSharedPtr instead
  // NOTE: Can't use 'using' here because GNU C++ can't parse attributes properly
  typedef DEPRECATED__g1_interfaces__msg__TrajStatus
    std::shared_ptr<g1_interfaces::msg::TrajStatus_<ContainerAllocator>>
    Ptr;
  typedef DEPRECATED__g1_interfaces__msg__TrajStatus
    std::shared_ptr<g1_interfaces::msg::TrajStatus_<ContainerAllocator> const>
    ConstPtr;

  // comparison operators
  bool operator==(const TrajStatus_ & other) const
  {
    if (this->time_use != other.time_use) {
      return false;
    }
    if (this->joint_names != other.joint_names) {
      return false;
    }
    if (this->joint_actual != other.joint_actual) {
      return false;
    }
    if (this->joint_desired != other.joint_desired) {
      return false;
    }
    if (this->joint_error != other.joint_error) {
      return false;
    }
    return true;
  }
  bool operator!=(const TrajStatus_ & other) const
  {
    return !this->operator==(other);
  }
};  // struct TrajStatus_

// alias to use template instance with default allocator
using TrajStatus =
  g1_interfaces::msg::TrajStatus_<std::allocator<void>>;

// constant definitions

}  // namespace msg

}  // namespace g1_interfaces

#endif  // G1_INTERFACES__MSG__DETAIL__TRAJ_STATUS__STRUCT_HPP_
