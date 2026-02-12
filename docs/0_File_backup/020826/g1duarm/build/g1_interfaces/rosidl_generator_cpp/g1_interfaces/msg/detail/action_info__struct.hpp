// generated from rosidl_generator_cpp/resource/idl__struct.hpp.em
// with input from g1_interfaces:msg/ActionInfo.idl
// generated code does not contain a copyright notice

#ifndef G1_INTERFACES__MSG__DETAIL__ACTION_INFO__STRUCT_HPP_
#define G1_INTERFACES__MSG__DETAIL__ACTION_INFO__STRUCT_HPP_

#include <algorithm>
#include <array>
#include <cstdint>
#include <memory>
#include <string>
#include <vector>

#include "rosidl_runtime_cpp/bounded_vector.hpp"
#include "rosidl_runtime_cpp/message_initialization.hpp"


#ifndef _WIN32
# define DEPRECATED__g1_interfaces__msg__ActionInfo __attribute__((deprecated))
#else
# define DEPRECATED__g1_interfaces__msg__ActionInfo __declspec(deprecated)
#endif

namespace g1_interfaces
{

namespace msg
{

// message struct
template<class ContainerAllocator>
struct ActionInfo_
{
  using Type = ActionInfo_<ContainerAllocator>;

  explicit ActionInfo_(rosidl_runtime_cpp::MessageInitialization _init = rosidl_runtime_cpp::MessageInitialization::ALL)
  {
    if (rosidl_runtime_cpp::MessageInitialization::ALL == _init ||
      rosidl_runtime_cpp::MessageInitialization::ZERO == _init)
    {
      this->scene_id = 0l;
      this->stage_id = 0l;
      this->op_id = 0l;
    }
  }

  explicit ActionInfo_(const ContainerAllocator & _alloc, rosidl_runtime_cpp::MessageInitialization _init = rosidl_runtime_cpp::MessageInitialization::ALL)
  {
    (void)_alloc;
    if (rosidl_runtime_cpp::MessageInitialization::ALL == _init ||
      rosidl_runtime_cpp::MessageInitialization::ZERO == _init)
    {
      this->scene_id = 0l;
      this->stage_id = 0l;
      this->op_id = 0l;
    }
  }

  // field types and members
  using _scene_id_type =
    int32_t;
  _scene_id_type scene_id;
  using _stage_id_type =
    int32_t;
  _stage_id_type stage_id;
  using _op_id_type =
    int32_t;
  _op_id_type op_id;

  // setters for named parameter idiom
  Type & set__scene_id(
    const int32_t & _arg)
  {
    this->scene_id = _arg;
    return *this;
  }
  Type & set__stage_id(
    const int32_t & _arg)
  {
    this->stage_id = _arg;
    return *this;
  }
  Type & set__op_id(
    const int32_t & _arg)
  {
    this->op_id = _arg;
    return *this;
  }

  // constant declarations

  // pointer types
  using RawPtr =
    g1_interfaces::msg::ActionInfo_<ContainerAllocator> *;
  using ConstRawPtr =
    const g1_interfaces::msg::ActionInfo_<ContainerAllocator> *;
  using SharedPtr =
    std::shared_ptr<g1_interfaces::msg::ActionInfo_<ContainerAllocator>>;
  using ConstSharedPtr =
    std::shared_ptr<g1_interfaces::msg::ActionInfo_<ContainerAllocator> const>;

  template<typename Deleter = std::default_delete<
      g1_interfaces::msg::ActionInfo_<ContainerAllocator>>>
  using UniquePtrWithDeleter =
    std::unique_ptr<g1_interfaces::msg::ActionInfo_<ContainerAllocator>, Deleter>;

  using UniquePtr = UniquePtrWithDeleter<>;

  template<typename Deleter = std::default_delete<
      g1_interfaces::msg::ActionInfo_<ContainerAllocator>>>
  using ConstUniquePtrWithDeleter =
    std::unique_ptr<g1_interfaces::msg::ActionInfo_<ContainerAllocator> const, Deleter>;
  using ConstUniquePtr = ConstUniquePtrWithDeleter<>;

  using WeakPtr =
    std::weak_ptr<g1_interfaces::msg::ActionInfo_<ContainerAllocator>>;
  using ConstWeakPtr =
    std::weak_ptr<g1_interfaces::msg::ActionInfo_<ContainerAllocator> const>;

  // pointer types similar to ROS 1, use SharedPtr / ConstSharedPtr instead
  // NOTE: Can't use 'using' here because GNU C++ can't parse attributes properly
  typedef DEPRECATED__g1_interfaces__msg__ActionInfo
    std::shared_ptr<g1_interfaces::msg::ActionInfo_<ContainerAllocator>>
    Ptr;
  typedef DEPRECATED__g1_interfaces__msg__ActionInfo
    std::shared_ptr<g1_interfaces::msg::ActionInfo_<ContainerAllocator> const>
    ConstPtr;

  // comparison operators
  bool operator==(const ActionInfo_ & other) const
  {
    if (this->scene_id != other.scene_id) {
      return false;
    }
    if (this->stage_id != other.stage_id) {
      return false;
    }
    if (this->op_id != other.op_id) {
      return false;
    }
    return true;
  }
  bool operator!=(const ActionInfo_ & other) const
  {
    return !this->operator==(other);
  }
};  // struct ActionInfo_

// alias to use template instance with default allocator
using ActionInfo =
  g1_interfaces::msg::ActionInfo_<std::allocator<void>>;

// constant definitions

}  // namespace msg

}  // namespace g1_interfaces

#endif  // G1_INTERFACES__MSG__DETAIL__ACTION_INFO__STRUCT_HPP_
