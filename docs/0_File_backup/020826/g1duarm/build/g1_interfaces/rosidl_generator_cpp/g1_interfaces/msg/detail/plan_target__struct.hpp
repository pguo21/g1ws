// generated from rosidl_generator_cpp/resource/idl__struct.hpp.em
// with input from g1_interfaces:msg/PlanTarget.idl
// generated code does not contain a copyright notice

#ifndef G1_INTERFACES__MSG__DETAIL__PLAN_TARGET__STRUCT_HPP_
#define G1_INTERFACES__MSG__DETAIL__PLAN_TARGET__STRUCT_HPP_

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
// Member 'object_pose'
#include "geometry_msgs/msg/detail/pose_stamped__struct.hpp"

#ifndef _WIN32
# define DEPRECATED__g1_interfaces__msg__PlanTarget __attribute__((deprecated))
#else
# define DEPRECATED__g1_interfaces__msg__PlanTarget __declspec(deprecated)
#endif

namespace g1_interfaces
{

namespace msg
{

// message struct
template<class ContainerAllocator>
struct PlanTarget_
{
  using Type = PlanTarget_<ContainerAllocator>;

  explicit PlanTarget_(rosidl_runtime_cpp::MessageInitialization _init = rosidl_runtime_cpp::MessageInitialization::ALL)
  : object_info(_init),
    object_pose(_init)
  {
    if (rosidl_runtime_cpp::MessageInitialization::ALL == _init ||
      rosidl_runtime_cpp::MessageInitialization::ZERO == _init)
    {
      this->pose_type = "";
      this->action_type = "";
      this->pose_variant = "";
      this->arm = "";
      this->h_offset_enable = false;
      this->h_offset_distance = 0.0;
    }
  }

  explicit PlanTarget_(const ContainerAllocator & _alloc, rosidl_runtime_cpp::MessageInitialization _init = rosidl_runtime_cpp::MessageInitialization::ALL)
  : object_info(_alloc, _init),
    object_pose(_alloc, _init),
    pose_type(_alloc),
    action_type(_alloc),
    pose_variant(_alloc),
    arm(_alloc)
  {
    if (rosidl_runtime_cpp::MessageInitialization::ALL == _init ||
      rosidl_runtime_cpp::MessageInitialization::ZERO == _init)
    {
      this->pose_type = "";
      this->action_type = "";
      this->pose_variant = "";
      this->arm = "";
      this->h_offset_enable = false;
      this->h_offset_distance = 0.0;
    }
  }

  // field types and members
  using _object_info_type =
    g1_interfaces::msg::ObjectInfo_<ContainerAllocator>;
  _object_info_type object_info;
  using _object_pose_type =
    geometry_msgs::msg::PoseStamped_<ContainerAllocator>;
  _object_pose_type object_pose;
  using _pose_type_type =
    std::basic_string<char, std::char_traits<char>, typename std::allocator_traits<ContainerAllocator>::template rebind_alloc<char>>;
  _pose_type_type pose_type;
  using _action_type_type =
    std::basic_string<char, std::char_traits<char>, typename std::allocator_traits<ContainerAllocator>::template rebind_alloc<char>>;
  _action_type_type action_type;
  using _pose_variant_type =
    std::basic_string<char, std::char_traits<char>, typename std::allocator_traits<ContainerAllocator>::template rebind_alloc<char>>;
  _pose_variant_type pose_variant;
  using _arm_type =
    std::basic_string<char, std::char_traits<char>, typename std::allocator_traits<ContainerAllocator>::template rebind_alloc<char>>;
  _arm_type arm;
  using _h_offset_enable_type =
    bool;
  _h_offset_enable_type h_offset_enable;
  using _h_offset_distance_type =
    double;
  _h_offset_distance_type h_offset_distance;

  // setters for named parameter idiom
  Type & set__object_info(
    const g1_interfaces::msg::ObjectInfo_<ContainerAllocator> & _arg)
  {
    this->object_info = _arg;
    return *this;
  }
  Type & set__object_pose(
    const geometry_msgs::msg::PoseStamped_<ContainerAllocator> & _arg)
  {
    this->object_pose = _arg;
    return *this;
  }
  Type & set__pose_type(
    const std::basic_string<char, std::char_traits<char>, typename std::allocator_traits<ContainerAllocator>::template rebind_alloc<char>> & _arg)
  {
    this->pose_type = _arg;
    return *this;
  }
  Type & set__action_type(
    const std::basic_string<char, std::char_traits<char>, typename std::allocator_traits<ContainerAllocator>::template rebind_alloc<char>> & _arg)
  {
    this->action_type = _arg;
    return *this;
  }
  Type & set__pose_variant(
    const std::basic_string<char, std::char_traits<char>, typename std::allocator_traits<ContainerAllocator>::template rebind_alloc<char>> & _arg)
  {
    this->pose_variant = _arg;
    return *this;
  }
  Type & set__arm(
    const std::basic_string<char, std::char_traits<char>, typename std::allocator_traits<ContainerAllocator>::template rebind_alloc<char>> & _arg)
  {
    this->arm = _arg;
    return *this;
  }
  Type & set__h_offset_enable(
    const bool & _arg)
  {
    this->h_offset_enable = _arg;
    return *this;
  }
  Type & set__h_offset_distance(
    const double & _arg)
  {
    this->h_offset_distance = _arg;
    return *this;
  }

  // constant declarations

  // pointer types
  using RawPtr =
    g1_interfaces::msg::PlanTarget_<ContainerAllocator> *;
  using ConstRawPtr =
    const g1_interfaces::msg::PlanTarget_<ContainerAllocator> *;
  using SharedPtr =
    std::shared_ptr<g1_interfaces::msg::PlanTarget_<ContainerAllocator>>;
  using ConstSharedPtr =
    std::shared_ptr<g1_interfaces::msg::PlanTarget_<ContainerAllocator> const>;

  template<typename Deleter = std::default_delete<
      g1_interfaces::msg::PlanTarget_<ContainerAllocator>>>
  using UniquePtrWithDeleter =
    std::unique_ptr<g1_interfaces::msg::PlanTarget_<ContainerAllocator>, Deleter>;

  using UniquePtr = UniquePtrWithDeleter<>;

  template<typename Deleter = std::default_delete<
      g1_interfaces::msg::PlanTarget_<ContainerAllocator>>>
  using ConstUniquePtrWithDeleter =
    std::unique_ptr<g1_interfaces::msg::PlanTarget_<ContainerAllocator> const, Deleter>;
  using ConstUniquePtr = ConstUniquePtrWithDeleter<>;

  using WeakPtr =
    std::weak_ptr<g1_interfaces::msg::PlanTarget_<ContainerAllocator>>;
  using ConstWeakPtr =
    std::weak_ptr<g1_interfaces::msg::PlanTarget_<ContainerAllocator> const>;

  // pointer types similar to ROS 1, use SharedPtr / ConstSharedPtr instead
  // NOTE: Can't use 'using' here because GNU C++ can't parse attributes properly
  typedef DEPRECATED__g1_interfaces__msg__PlanTarget
    std::shared_ptr<g1_interfaces::msg::PlanTarget_<ContainerAllocator>>
    Ptr;
  typedef DEPRECATED__g1_interfaces__msg__PlanTarget
    std::shared_ptr<g1_interfaces::msg::PlanTarget_<ContainerAllocator> const>
    ConstPtr;

  // comparison operators
  bool operator==(const PlanTarget_ & other) const
  {
    if (this->object_info != other.object_info) {
      return false;
    }
    if (this->object_pose != other.object_pose) {
      return false;
    }
    if (this->pose_type != other.pose_type) {
      return false;
    }
    if (this->action_type != other.action_type) {
      return false;
    }
    if (this->pose_variant != other.pose_variant) {
      return false;
    }
    if (this->arm != other.arm) {
      return false;
    }
    if (this->h_offset_enable != other.h_offset_enable) {
      return false;
    }
    if (this->h_offset_distance != other.h_offset_distance) {
      return false;
    }
    return true;
  }
  bool operator!=(const PlanTarget_ & other) const
  {
    return !this->operator==(other);
  }
};  // struct PlanTarget_

// alias to use template instance with default allocator
using PlanTarget =
  g1_interfaces::msg::PlanTarget_<std::allocator<void>>;

// constant definitions

}  // namespace msg

}  // namespace g1_interfaces

#endif  // G1_INTERFACES__MSG__DETAIL__PLAN_TARGET__STRUCT_HPP_
