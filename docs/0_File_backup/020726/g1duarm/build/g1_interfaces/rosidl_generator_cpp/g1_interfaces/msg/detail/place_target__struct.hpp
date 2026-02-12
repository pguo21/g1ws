// generated from rosidl_generator_cpp/resource/idl__struct.hpp.em
// with input from g1_interfaces:msg/PlaceTarget.idl
// generated code does not contain a copyright notice

#ifndef G1_INTERFACES__MSG__DETAIL__PLACE_TARGET__STRUCT_HPP_
#define G1_INTERFACES__MSG__DETAIL__PLACE_TARGET__STRUCT_HPP_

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
// Member 'object_info'
#include "g1_interfaces/msg/detail/object_info__struct.hpp"
// Member 'place_pose'
#include "g1_interfaces/msg/detail/place_pose__struct.hpp"

#ifndef _WIN32
# define DEPRECATED__g1_interfaces__msg__PlaceTarget __attribute__((deprecated))
#else
# define DEPRECATED__g1_interfaces__msg__PlaceTarget __declspec(deprecated)
#endif

namespace g1_interfaces
{

namespace msg
{

// message struct
template<class ContainerAllocator>
struct PlaceTarget_
{
  using Type = PlaceTarget_<ContainerAllocator>;

  explicit PlaceTarget_(rosidl_runtime_cpp::MessageInitialization _init = rosidl_runtime_cpp::MessageInitialization::ALL)
  : header(_init),
    object_info(_init),
    place_pose(_init)
  {
    (void)_init;
  }

  explicit PlaceTarget_(const ContainerAllocator & _alloc, rosidl_runtime_cpp::MessageInitialization _init = rosidl_runtime_cpp::MessageInitialization::ALL)
  : header(_alloc, _init),
    object_info(_alloc, _init),
    place_pose(_alloc, _init)
  {
    (void)_init;
  }

  // field types and members
  using _header_type =
    std_msgs::msg::Header_<ContainerAllocator>;
  _header_type header;
  using _object_info_type =
    g1_interfaces::msg::ObjectInfo_<ContainerAllocator>;
  _object_info_type object_info;
  using _place_pose_type =
    g1_interfaces::msg::PlacePose_<ContainerAllocator>;
  _place_pose_type place_pose;

  // setters for named parameter idiom
  Type & set__header(
    const std_msgs::msg::Header_<ContainerAllocator> & _arg)
  {
    this->header = _arg;
    return *this;
  }
  Type & set__object_info(
    const g1_interfaces::msg::ObjectInfo_<ContainerAllocator> & _arg)
  {
    this->object_info = _arg;
    return *this;
  }
  Type & set__place_pose(
    const g1_interfaces::msg::PlacePose_<ContainerAllocator> & _arg)
  {
    this->place_pose = _arg;
    return *this;
  }

  // constant declarations

  // pointer types
  using RawPtr =
    g1_interfaces::msg::PlaceTarget_<ContainerAllocator> *;
  using ConstRawPtr =
    const g1_interfaces::msg::PlaceTarget_<ContainerAllocator> *;
  using SharedPtr =
    std::shared_ptr<g1_interfaces::msg::PlaceTarget_<ContainerAllocator>>;
  using ConstSharedPtr =
    std::shared_ptr<g1_interfaces::msg::PlaceTarget_<ContainerAllocator> const>;

  template<typename Deleter = std::default_delete<
      g1_interfaces::msg::PlaceTarget_<ContainerAllocator>>>
  using UniquePtrWithDeleter =
    std::unique_ptr<g1_interfaces::msg::PlaceTarget_<ContainerAllocator>, Deleter>;

  using UniquePtr = UniquePtrWithDeleter<>;

  template<typename Deleter = std::default_delete<
      g1_interfaces::msg::PlaceTarget_<ContainerAllocator>>>
  using ConstUniquePtrWithDeleter =
    std::unique_ptr<g1_interfaces::msg::PlaceTarget_<ContainerAllocator> const, Deleter>;
  using ConstUniquePtr = ConstUniquePtrWithDeleter<>;

  using WeakPtr =
    std::weak_ptr<g1_interfaces::msg::PlaceTarget_<ContainerAllocator>>;
  using ConstWeakPtr =
    std::weak_ptr<g1_interfaces::msg::PlaceTarget_<ContainerAllocator> const>;

  // pointer types similar to ROS 1, use SharedPtr / ConstSharedPtr instead
  // NOTE: Can't use 'using' here because GNU C++ can't parse attributes properly
  typedef DEPRECATED__g1_interfaces__msg__PlaceTarget
    std::shared_ptr<g1_interfaces::msg::PlaceTarget_<ContainerAllocator>>
    Ptr;
  typedef DEPRECATED__g1_interfaces__msg__PlaceTarget
    std::shared_ptr<g1_interfaces::msg::PlaceTarget_<ContainerAllocator> const>
    ConstPtr;

  // comparison operators
  bool operator==(const PlaceTarget_ & other) const
  {
    if (this->header != other.header) {
      return false;
    }
    if (this->object_info != other.object_info) {
      return false;
    }
    if (this->place_pose != other.place_pose) {
      return false;
    }
    return true;
  }
  bool operator!=(const PlaceTarget_ & other) const
  {
    return !this->operator==(other);
  }
};  // struct PlaceTarget_

// alias to use template instance with default allocator
using PlaceTarget =
  g1_interfaces::msg::PlaceTarget_<std::allocator<void>>;

// constant definitions

}  // namespace msg

}  // namespace g1_interfaces

#endif  // G1_INTERFACES__MSG__DETAIL__PLACE_TARGET__STRUCT_HPP_
