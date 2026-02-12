// generated from rosidl_generator_cpp/resource/idl__struct.hpp.em
// with input from g1_interfaces:msg/InterfaceOutput.idl
// generated code does not contain a copyright notice

#ifndef G1_INTERFACES__MSG__DETAIL__INTERFACE_OUTPUT__STRUCT_HPP_
#define G1_INTERFACES__MSG__DETAIL__INTERFACE_OUTPUT__STRUCT_HPP_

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
// Member 'grasp_targets'
#include "g1_interfaces/msg/detail/grasp_target__struct.hpp"
// Member 'place_targets'
#include "g1_interfaces/msg/detail/place_target__struct.hpp"

#ifndef _WIN32
# define DEPRECATED__g1_interfaces__msg__InterfaceOutput __attribute__((deprecated))
#else
# define DEPRECATED__g1_interfaces__msg__InterfaceOutput __declspec(deprecated)
#endif

namespace g1_interfaces
{

namespace msg
{

// message struct
template<class ContainerAllocator>
struct InterfaceOutput_
{
  using Type = InterfaceOutput_<ContainerAllocator>;

  explicit InterfaceOutput_(rosidl_runtime_cpp::MessageInitialization _init = rosidl_runtime_cpp::MessageInitialization::ALL)
  : header(_init)
  {
    if (rosidl_runtime_cpp::MessageInitialization::ALL == _init ||
      rosidl_runtime_cpp::MessageInitialization::ZERO == _init)
    {
      this->scene_id = 0l;
      this->task_type = "";
      this->arm_num = "";
    }
  }

  explicit InterfaceOutput_(const ContainerAllocator & _alloc, rosidl_runtime_cpp::MessageInitialization _init = rosidl_runtime_cpp::MessageInitialization::ALL)
  : header(_alloc, _init),
    task_type(_alloc),
    arm_num(_alloc)
  {
    if (rosidl_runtime_cpp::MessageInitialization::ALL == _init ||
      rosidl_runtime_cpp::MessageInitialization::ZERO == _init)
    {
      this->scene_id = 0l;
      this->task_type = "";
      this->arm_num = "";
    }
  }

  // field types and members
  using _header_type =
    std_msgs::msg::Header_<ContainerAllocator>;
  _header_type header;
  using _scene_id_type =
    int32_t;
  _scene_id_type scene_id;
  using _task_type_type =
    std::basic_string<char, std::char_traits<char>, typename std::allocator_traits<ContainerAllocator>::template rebind_alloc<char>>;
  _task_type_type task_type;
  using _arm_num_type =
    std::basic_string<char, std::char_traits<char>, typename std::allocator_traits<ContainerAllocator>::template rebind_alloc<char>>;
  _arm_num_type arm_num;
  using _grasp_targets_type =
    std::vector<g1_interfaces::msg::GraspTarget_<ContainerAllocator>, typename std::allocator_traits<ContainerAllocator>::template rebind_alloc<g1_interfaces::msg::GraspTarget_<ContainerAllocator>>>;
  _grasp_targets_type grasp_targets;
  using _place_targets_type =
    std::vector<g1_interfaces::msg::PlaceTarget_<ContainerAllocator>, typename std::allocator_traits<ContainerAllocator>::template rebind_alloc<g1_interfaces::msg::PlaceTarget_<ContainerAllocator>>>;
  _place_targets_type place_targets;

  // setters for named parameter idiom
  Type & set__header(
    const std_msgs::msg::Header_<ContainerAllocator> & _arg)
  {
    this->header = _arg;
    return *this;
  }
  Type & set__scene_id(
    const int32_t & _arg)
  {
    this->scene_id = _arg;
    return *this;
  }
  Type & set__task_type(
    const std::basic_string<char, std::char_traits<char>, typename std::allocator_traits<ContainerAllocator>::template rebind_alloc<char>> & _arg)
  {
    this->task_type = _arg;
    return *this;
  }
  Type & set__arm_num(
    const std::basic_string<char, std::char_traits<char>, typename std::allocator_traits<ContainerAllocator>::template rebind_alloc<char>> & _arg)
  {
    this->arm_num = _arg;
    return *this;
  }
  Type & set__grasp_targets(
    const std::vector<g1_interfaces::msg::GraspTarget_<ContainerAllocator>, typename std::allocator_traits<ContainerAllocator>::template rebind_alloc<g1_interfaces::msg::GraspTarget_<ContainerAllocator>>> & _arg)
  {
    this->grasp_targets = _arg;
    return *this;
  }
  Type & set__place_targets(
    const std::vector<g1_interfaces::msg::PlaceTarget_<ContainerAllocator>, typename std::allocator_traits<ContainerAllocator>::template rebind_alloc<g1_interfaces::msg::PlaceTarget_<ContainerAllocator>>> & _arg)
  {
    this->place_targets = _arg;
    return *this;
  }

  // constant declarations

  // pointer types
  using RawPtr =
    g1_interfaces::msg::InterfaceOutput_<ContainerAllocator> *;
  using ConstRawPtr =
    const g1_interfaces::msg::InterfaceOutput_<ContainerAllocator> *;
  using SharedPtr =
    std::shared_ptr<g1_interfaces::msg::InterfaceOutput_<ContainerAllocator>>;
  using ConstSharedPtr =
    std::shared_ptr<g1_interfaces::msg::InterfaceOutput_<ContainerAllocator> const>;

  template<typename Deleter = std::default_delete<
      g1_interfaces::msg::InterfaceOutput_<ContainerAllocator>>>
  using UniquePtrWithDeleter =
    std::unique_ptr<g1_interfaces::msg::InterfaceOutput_<ContainerAllocator>, Deleter>;

  using UniquePtr = UniquePtrWithDeleter<>;

  template<typename Deleter = std::default_delete<
      g1_interfaces::msg::InterfaceOutput_<ContainerAllocator>>>
  using ConstUniquePtrWithDeleter =
    std::unique_ptr<g1_interfaces::msg::InterfaceOutput_<ContainerAllocator> const, Deleter>;
  using ConstUniquePtr = ConstUniquePtrWithDeleter<>;

  using WeakPtr =
    std::weak_ptr<g1_interfaces::msg::InterfaceOutput_<ContainerAllocator>>;
  using ConstWeakPtr =
    std::weak_ptr<g1_interfaces::msg::InterfaceOutput_<ContainerAllocator> const>;

  // pointer types similar to ROS 1, use SharedPtr / ConstSharedPtr instead
  // NOTE: Can't use 'using' here because GNU C++ can't parse attributes properly
  typedef DEPRECATED__g1_interfaces__msg__InterfaceOutput
    std::shared_ptr<g1_interfaces::msg::InterfaceOutput_<ContainerAllocator>>
    Ptr;
  typedef DEPRECATED__g1_interfaces__msg__InterfaceOutput
    std::shared_ptr<g1_interfaces::msg::InterfaceOutput_<ContainerAllocator> const>
    ConstPtr;

  // comparison operators
  bool operator==(const InterfaceOutput_ & other) const
  {
    if (this->header != other.header) {
      return false;
    }
    if (this->scene_id != other.scene_id) {
      return false;
    }
    if (this->task_type != other.task_type) {
      return false;
    }
    if (this->arm_num != other.arm_num) {
      return false;
    }
    if (this->grasp_targets != other.grasp_targets) {
      return false;
    }
    if (this->place_targets != other.place_targets) {
      return false;
    }
    return true;
  }
  bool operator!=(const InterfaceOutput_ & other) const
  {
    return !this->operator==(other);
  }
};  // struct InterfaceOutput_

// alias to use template instance with default allocator
using InterfaceOutput =
  g1_interfaces::msg::InterfaceOutput_<std::allocator<void>>;

// constant definitions

}  // namespace msg

}  // namespace g1_interfaces

#endif  // G1_INTERFACES__MSG__DETAIL__INTERFACE_OUTPUT__STRUCT_HPP_
