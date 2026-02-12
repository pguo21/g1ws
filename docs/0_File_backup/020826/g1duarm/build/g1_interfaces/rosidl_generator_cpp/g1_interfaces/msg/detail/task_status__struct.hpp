// generated from rosidl_generator_cpp/resource/idl__struct.hpp.em
// with input from g1_interfaces:msg/TaskStatus.idl
// generated code does not contain a copyright notice

#ifndef G1_INTERFACES__MSG__DETAIL__TASK_STATUS__STRUCT_HPP_
#define G1_INTERFACES__MSG__DETAIL__TASK_STATUS__STRUCT_HPP_

#include <algorithm>
#include <array>
#include <cstdint>
#include <memory>
#include <string>
#include <vector>

#include "rosidl_runtime_cpp/bounded_vector.hpp"
#include "rosidl_runtime_cpp/message_initialization.hpp"


#ifndef _WIN32
# define DEPRECATED__g1_interfaces__msg__TaskStatus __attribute__((deprecated))
#else
# define DEPRECATED__g1_interfaces__msg__TaskStatus __declspec(deprecated)
#endif

namespace g1_interfaces
{

namespace msg
{

// message struct
template<class ContainerAllocator>
struct TaskStatus_
{
  using Type = TaskStatus_<ContainerAllocator>;

  explicit TaskStatus_(rosidl_runtime_cpp::MessageInitialization _init = rosidl_runtime_cpp::MessageInitialization::ALL)
  {
    if (rosidl_runtime_cpp::MessageInitialization::ALL == _init ||
      rosidl_runtime_cpp::MessageInitialization::ZERO == _init)
    {
      this->process_time = 0.0f;
      this->object_completed = 0l;
      this->objects_total = 0l;
      this->status_msg = "";
    }
  }

  explicit TaskStatus_(const ContainerAllocator & _alloc, rosidl_runtime_cpp::MessageInitialization _init = rosidl_runtime_cpp::MessageInitialization::ALL)
  : status_msg(_alloc)
  {
    if (rosidl_runtime_cpp::MessageInitialization::ALL == _init ||
      rosidl_runtime_cpp::MessageInitialization::ZERO == _init)
    {
      this->process_time = 0.0f;
      this->object_completed = 0l;
      this->objects_total = 0l;
      this->status_msg = "";
    }
  }

  // field types and members
  using _process_time_type =
    float;
  _process_time_type process_time;
  using _object_completed_type =
    int32_t;
  _object_completed_type object_completed;
  using _objects_total_type =
    int32_t;
  _objects_total_type objects_total;
  using _status_msg_type =
    std::basic_string<char, std::char_traits<char>, typename std::allocator_traits<ContainerAllocator>::template rebind_alloc<char>>;
  _status_msg_type status_msg;

  // setters for named parameter idiom
  Type & set__process_time(
    const float & _arg)
  {
    this->process_time = _arg;
    return *this;
  }
  Type & set__object_completed(
    const int32_t & _arg)
  {
    this->object_completed = _arg;
    return *this;
  }
  Type & set__objects_total(
    const int32_t & _arg)
  {
    this->objects_total = _arg;
    return *this;
  }
  Type & set__status_msg(
    const std::basic_string<char, std::char_traits<char>, typename std::allocator_traits<ContainerAllocator>::template rebind_alloc<char>> & _arg)
  {
    this->status_msg = _arg;
    return *this;
  }

  // constant declarations

  // pointer types
  using RawPtr =
    g1_interfaces::msg::TaskStatus_<ContainerAllocator> *;
  using ConstRawPtr =
    const g1_interfaces::msg::TaskStatus_<ContainerAllocator> *;
  using SharedPtr =
    std::shared_ptr<g1_interfaces::msg::TaskStatus_<ContainerAllocator>>;
  using ConstSharedPtr =
    std::shared_ptr<g1_interfaces::msg::TaskStatus_<ContainerAllocator> const>;

  template<typename Deleter = std::default_delete<
      g1_interfaces::msg::TaskStatus_<ContainerAllocator>>>
  using UniquePtrWithDeleter =
    std::unique_ptr<g1_interfaces::msg::TaskStatus_<ContainerAllocator>, Deleter>;

  using UniquePtr = UniquePtrWithDeleter<>;

  template<typename Deleter = std::default_delete<
      g1_interfaces::msg::TaskStatus_<ContainerAllocator>>>
  using ConstUniquePtrWithDeleter =
    std::unique_ptr<g1_interfaces::msg::TaskStatus_<ContainerAllocator> const, Deleter>;
  using ConstUniquePtr = ConstUniquePtrWithDeleter<>;

  using WeakPtr =
    std::weak_ptr<g1_interfaces::msg::TaskStatus_<ContainerAllocator>>;
  using ConstWeakPtr =
    std::weak_ptr<g1_interfaces::msg::TaskStatus_<ContainerAllocator> const>;

  // pointer types similar to ROS 1, use SharedPtr / ConstSharedPtr instead
  // NOTE: Can't use 'using' here because GNU C++ can't parse attributes properly
  typedef DEPRECATED__g1_interfaces__msg__TaskStatus
    std::shared_ptr<g1_interfaces::msg::TaskStatus_<ContainerAllocator>>
    Ptr;
  typedef DEPRECATED__g1_interfaces__msg__TaskStatus
    std::shared_ptr<g1_interfaces::msg::TaskStatus_<ContainerAllocator> const>
    ConstPtr;

  // comparison operators
  bool operator==(const TaskStatus_ & other) const
  {
    if (this->process_time != other.process_time) {
      return false;
    }
    if (this->object_completed != other.object_completed) {
      return false;
    }
    if (this->objects_total != other.objects_total) {
      return false;
    }
    if (this->status_msg != other.status_msg) {
      return false;
    }
    return true;
  }
  bool operator!=(const TaskStatus_ & other) const
  {
    return !this->operator==(other);
  }
};  // struct TaskStatus_

// alias to use template instance with default allocator
using TaskStatus =
  g1_interfaces::msg::TaskStatus_<std::allocator<void>>;

// constant definitions

}  // namespace msg

}  // namespace g1_interfaces

#endif  // G1_INTERFACES__MSG__DETAIL__TASK_STATUS__STRUCT_HPP_
