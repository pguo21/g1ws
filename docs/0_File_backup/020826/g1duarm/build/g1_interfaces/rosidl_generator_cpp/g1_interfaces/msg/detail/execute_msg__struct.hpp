// generated from rosidl_generator_cpp/resource/idl__struct.hpp.em
// with input from g1_interfaces:msg/ExecuteMsg.idl
// generated code does not contain a copyright notice

#ifndef G1_INTERFACES__MSG__DETAIL__EXECUTE_MSG__STRUCT_HPP_
#define G1_INTERFACES__MSG__DETAIL__EXECUTE_MSG__STRUCT_HPP_

#include <algorithm>
#include <array>
#include <cstdint>
#include <memory>
#include <string>
#include <vector>

#include "rosidl_runtime_cpp/bounded_vector.hpp"
#include "rosidl_runtime_cpp/message_initialization.hpp"


// Include directives for member types
// Member 'plan_info'
#include "g1_interfaces/msg/detail/plan_one_info__struct.hpp"

#ifndef _WIN32
# define DEPRECATED__g1_interfaces__msg__ExecuteMsg __attribute__((deprecated))
#else
# define DEPRECATED__g1_interfaces__msg__ExecuteMsg __declspec(deprecated)
#endif

namespace g1_interfaces
{

namespace msg
{

// message struct
template<class ContainerAllocator>
struct ExecuteMsg_
{
  using Type = ExecuteMsg_<ContainerAllocator>;

  explicit ExecuteMsg_(rosidl_runtime_cpp::MessageInitialization _init = rosidl_runtime_cpp::MessageInitialization::ALL)
  : plan_info(_init)
  {
    if (rosidl_runtime_cpp::MessageInitialization::ALL == _init ||
      rosidl_runtime_cpp::MessageInitialization::ZERO == _init)
    {
      this->success = false;
    }
  }

  explicit ExecuteMsg_(const ContainerAllocator & _alloc, rosidl_runtime_cpp::MessageInitialization _init = rosidl_runtime_cpp::MessageInitialization::ALL)
  : plan_info(_alloc, _init)
  {
    if (rosidl_runtime_cpp::MessageInitialization::ALL == _init ||
      rosidl_runtime_cpp::MessageInitialization::ZERO == _init)
    {
      this->success = false;
    }
  }

  // field types and members
  using _success_type =
    bool;
  _success_type success;
  using _plan_info_type =
    g1_interfaces::msg::PlanOneInfo_<ContainerAllocator>;
  _plan_info_type plan_info;

  // setters for named parameter idiom
  Type & set__success(
    const bool & _arg)
  {
    this->success = _arg;
    return *this;
  }
  Type & set__plan_info(
    const g1_interfaces::msg::PlanOneInfo_<ContainerAllocator> & _arg)
  {
    this->plan_info = _arg;
    return *this;
  }

  // constant declarations

  // pointer types
  using RawPtr =
    g1_interfaces::msg::ExecuteMsg_<ContainerAllocator> *;
  using ConstRawPtr =
    const g1_interfaces::msg::ExecuteMsg_<ContainerAllocator> *;
  using SharedPtr =
    std::shared_ptr<g1_interfaces::msg::ExecuteMsg_<ContainerAllocator>>;
  using ConstSharedPtr =
    std::shared_ptr<g1_interfaces::msg::ExecuteMsg_<ContainerAllocator> const>;

  template<typename Deleter = std::default_delete<
      g1_interfaces::msg::ExecuteMsg_<ContainerAllocator>>>
  using UniquePtrWithDeleter =
    std::unique_ptr<g1_interfaces::msg::ExecuteMsg_<ContainerAllocator>, Deleter>;

  using UniquePtr = UniquePtrWithDeleter<>;

  template<typename Deleter = std::default_delete<
      g1_interfaces::msg::ExecuteMsg_<ContainerAllocator>>>
  using ConstUniquePtrWithDeleter =
    std::unique_ptr<g1_interfaces::msg::ExecuteMsg_<ContainerAllocator> const, Deleter>;
  using ConstUniquePtr = ConstUniquePtrWithDeleter<>;

  using WeakPtr =
    std::weak_ptr<g1_interfaces::msg::ExecuteMsg_<ContainerAllocator>>;
  using ConstWeakPtr =
    std::weak_ptr<g1_interfaces::msg::ExecuteMsg_<ContainerAllocator> const>;

  // pointer types similar to ROS 1, use SharedPtr / ConstSharedPtr instead
  // NOTE: Can't use 'using' here because GNU C++ can't parse attributes properly
  typedef DEPRECATED__g1_interfaces__msg__ExecuteMsg
    std::shared_ptr<g1_interfaces::msg::ExecuteMsg_<ContainerAllocator>>
    Ptr;
  typedef DEPRECATED__g1_interfaces__msg__ExecuteMsg
    std::shared_ptr<g1_interfaces::msg::ExecuteMsg_<ContainerAllocator> const>
    ConstPtr;

  // comparison operators
  bool operator==(const ExecuteMsg_ & other) const
  {
    if (this->success != other.success) {
      return false;
    }
    if (this->plan_info != other.plan_info) {
      return false;
    }
    return true;
  }
  bool operator!=(const ExecuteMsg_ & other) const
  {
    return !this->operator==(other);
  }
};  // struct ExecuteMsg_

// alias to use template instance with default allocator
using ExecuteMsg =
  g1_interfaces::msg::ExecuteMsg_<std::allocator<void>>;

// constant definitions

}  // namespace msg

}  // namespace g1_interfaces

#endif  // G1_INTERFACES__MSG__DETAIL__EXECUTE_MSG__STRUCT_HPP_
