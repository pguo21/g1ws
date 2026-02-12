// generated from rosidl_generator_cpp/resource/idl__struct.hpp.em
// with input from g1_interfaces:msg/ArmStates.idl
// generated code does not contain a copyright notice

#ifndef G1_INTERFACES__MSG__DETAIL__ARM_STATES__STRUCT_HPP_
#define G1_INTERFACES__MSG__DETAIL__ARM_STATES__STRUCT_HPP_

#include <algorithm>
#include <array>
#include <cstdint>
#include <memory>
#include <string>
#include <vector>

#include "rosidl_runtime_cpp/bounded_vector.hpp"
#include "rosidl_runtime_cpp/message_initialization.hpp"


// Include directives for member types
// Member 'header'
#include "std_msgs/msg/detail/header__struct.hpp"
// Member 'arm_status'
#include "g1_interfaces/msg/detail/arm_status__struct.hpp"

#ifndef _WIN32
# define DEPRECATED__g1_interfaces__msg__ArmStates __attribute__((deprecated))
#else
# define DEPRECATED__g1_interfaces__msg__ArmStates __declspec(deprecated)
#endif

namespace g1_interfaces
{

namespace msg
{

// message struct
template<class ContainerAllocator>
struct ArmStates_
{
  using Type = ArmStates_<ContainerAllocator>;

  explicit ArmStates_(rosidl_runtime_cpp::MessageInitialization _init = rosidl_runtime_cpp::MessageInitialization::ALL)
  : header(_init),
    arm_status(_init)
  {
    if (rosidl_runtime_cpp::MessageInitialization::ALL == _init ||
      rosidl_runtime_cpp::MessageInitialization::ZERO == _init)
    {
      this->arm_model = "";
    }
  }

  explicit ArmStates_(const ContainerAllocator & _alloc, rosidl_runtime_cpp::MessageInitialization _init = rosidl_runtime_cpp::MessageInitialization::ALL)
  : header(_alloc, _init),
    arm_model(_alloc),
    arm_status(_alloc, _init)
  {
    if (rosidl_runtime_cpp::MessageInitialization::ALL == _init ||
      rosidl_runtime_cpp::MessageInitialization::ZERO == _init)
    {
      this->arm_model = "";
    }
  }

  // field types and members
  using _header_type =
    std_msgs::msg::Header_<ContainerAllocator>;
  _header_type header;
  using _arm_model_type =
    std::basic_string<char, std::char_traits<char>, typename std::allocator_traits<ContainerAllocator>::template rebind_alloc<char>>;
  _arm_model_type arm_model;
  using _arm_status_type =
    g1_interfaces::msg::ArmStatus_<ContainerAllocator>;
  _arm_status_type arm_status;

  // setters for named parameter idiom
  Type & set__header(
    const std_msgs::msg::Header_<ContainerAllocator> & _arg)
  {
    this->header = _arg;
    return *this;
  }
  Type & set__arm_model(
    const std::basic_string<char, std::char_traits<char>, typename std::allocator_traits<ContainerAllocator>::template rebind_alloc<char>> & _arg)
  {
    this->arm_model = _arg;
    return *this;
  }
  Type & set__arm_status(
    const g1_interfaces::msg::ArmStatus_<ContainerAllocator> & _arg)
  {
    this->arm_status = _arg;
    return *this;
  }

  // constant declarations

  // pointer types
  using RawPtr =
    g1_interfaces::msg::ArmStates_<ContainerAllocator> *;
  using ConstRawPtr =
    const g1_interfaces::msg::ArmStates_<ContainerAllocator> *;
  using SharedPtr =
    std::shared_ptr<g1_interfaces::msg::ArmStates_<ContainerAllocator>>;
  using ConstSharedPtr =
    std::shared_ptr<g1_interfaces::msg::ArmStates_<ContainerAllocator> const>;

  template<typename Deleter = std::default_delete<
      g1_interfaces::msg::ArmStates_<ContainerAllocator>>>
  using UniquePtrWithDeleter =
    std::unique_ptr<g1_interfaces::msg::ArmStates_<ContainerAllocator>, Deleter>;

  using UniquePtr = UniquePtrWithDeleter<>;

  template<typename Deleter = std::default_delete<
      g1_interfaces::msg::ArmStates_<ContainerAllocator>>>
  using ConstUniquePtrWithDeleter =
    std::unique_ptr<g1_interfaces::msg::ArmStates_<ContainerAllocator> const, Deleter>;
  using ConstUniquePtr = ConstUniquePtrWithDeleter<>;

  using WeakPtr =
    std::weak_ptr<g1_interfaces::msg::ArmStates_<ContainerAllocator>>;
  using ConstWeakPtr =
    std::weak_ptr<g1_interfaces::msg::ArmStates_<ContainerAllocator> const>;

  // pointer types similar to ROS 1, use SharedPtr / ConstSharedPtr instead
  // NOTE: Can't use 'using' here because GNU C++ can't parse attributes properly
  typedef DEPRECATED__g1_interfaces__msg__ArmStates
    std::shared_ptr<g1_interfaces::msg::ArmStates_<ContainerAllocator>>
    Ptr;
  typedef DEPRECATED__g1_interfaces__msg__ArmStates
    std::shared_ptr<g1_interfaces::msg::ArmStates_<ContainerAllocator> const>
    ConstPtr;

  // comparison operators
  bool operator==(const ArmStates_ & other) const
  {
    if (this->header != other.header) {
      return false;
    }
    if (this->arm_model != other.arm_model) {
      return false;
    }
    if (this->arm_status != other.arm_status) {
      return false;
    }
    return true;
  }
  bool operator!=(const ArmStates_ & other) const
  {
    return !this->operator==(other);
  }
};  // struct ArmStates_

// alias to use template instance with default allocator
using ArmStates =
  g1_interfaces::msg::ArmStates_<std::allocator<void>>;

// constant definitions

}  // namespace msg

}  // namespace g1_interfaces

#endif  // G1_INTERFACES__MSG__DETAIL__ARM_STATES__STRUCT_HPP_
