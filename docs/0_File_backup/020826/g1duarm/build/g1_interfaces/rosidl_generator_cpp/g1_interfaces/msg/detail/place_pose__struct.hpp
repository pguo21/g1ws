// generated from rosidl_generator_cpp/resource/idl__struct.hpp.em
// with input from g1_interfaces:msg/PlacePose.idl
// generated code does not contain a copyright notice

#ifndef G1_INTERFACES__MSG__DETAIL__PLACE_POSE__STRUCT_HPP_
#define G1_INTERFACES__MSG__DETAIL__PLACE_POSE__STRUCT_HPP_

#include <algorithm>
#include <array>
#include <cstdint>
#include <memory>
#include <string>
#include <vector>

#include "rosidl_runtime_cpp/bounded_vector.hpp"
#include "rosidl_runtime_cpp/message_initialization.hpp"


// Include directives for member types
// Member 'place_pose_stamped'
#include "geometry_msgs/msg/detail/pose_stamped__struct.hpp"
// Member 'place_comp'
#include "g1_interfaces/msg/detail/place_comp__struct.hpp"

#ifndef _WIN32
# define DEPRECATED__g1_interfaces__msg__PlacePose __attribute__((deprecated))
#else
# define DEPRECATED__g1_interfaces__msg__PlacePose __declspec(deprecated)
#endif

namespace g1_interfaces
{

namespace msg
{

// message struct
template<class ContainerAllocator>
struct PlacePose_
{
  using Type = PlacePose_<ContainerAllocator>;

  explicit PlacePose_(rosidl_runtime_cpp::MessageInitialization _init = rosidl_runtime_cpp::MessageInitialization::ALL)
  : place_pose_stamped(_init),
    place_comp(_init)
  {
    (void)_init;
  }

  explicit PlacePose_(const ContainerAllocator & _alloc, rosidl_runtime_cpp::MessageInitialization _init = rosidl_runtime_cpp::MessageInitialization::ALL)
  : place_pose_stamped(_alloc, _init),
    place_comp(_alloc, _init)
  {
    (void)_init;
  }

  // field types and members
  using _place_pose_stamped_type =
    geometry_msgs::msg::PoseStamped_<ContainerAllocator>;
  _place_pose_stamped_type place_pose_stamped;
  using _place_comp_type =
    g1_interfaces::msg::PlaceCOMP_<ContainerAllocator>;
  _place_comp_type place_comp;

  // setters for named parameter idiom
  Type & set__place_pose_stamped(
    const geometry_msgs::msg::PoseStamped_<ContainerAllocator> & _arg)
  {
    this->place_pose_stamped = _arg;
    return *this;
  }
  Type & set__place_comp(
    const g1_interfaces::msg::PlaceCOMP_<ContainerAllocator> & _arg)
  {
    this->place_comp = _arg;
    return *this;
  }

  // constant declarations

  // pointer types
  using RawPtr =
    g1_interfaces::msg::PlacePose_<ContainerAllocator> *;
  using ConstRawPtr =
    const g1_interfaces::msg::PlacePose_<ContainerAllocator> *;
  using SharedPtr =
    std::shared_ptr<g1_interfaces::msg::PlacePose_<ContainerAllocator>>;
  using ConstSharedPtr =
    std::shared_ptr<g1_interfaces::msg::PlacePose_<ContainerAllocator> const>;

  template<typename Deleter = std::default_delete<
      g1_interfaces::msg::PlacePose_<ContainerAllocator>>>
  using UniquePtrWithDeleter =
    std::unique_ptr<g1_interfaces::msg::PlacePose_<ContainerAllocator>, Deleter>;

  using UniquePtr = UniquePtrWithDeleter<>;

  template<typename Deleter = std::default_delete<
      g1_interfaces::msg::PlacePose_<ContainerAllocator>>>
  using ConstUniquePtrWithDeleter =
    std::unique_ptr<g1_interfaces::msg::PlacePose_<ContainerAllocator> const, Deleter>;
  using ConstUniquePtr = ConstUniquePtrWithDeleter<>;

  using WeakPtr =
    std::weak_ptr<g1_interfaces::msg::PlacePose_<ContainerAllocator>>;
  using ConstWeakPtr =
    std::weak_ptr<g1_interfaces::msg::PlacePose_<ContainerAllocator> const>;

  // pointer types similar to ROS 1, use SharedPtr / ConstSharedPtr instead
  // NOTE: Can't use 'using' here because GNU C++ can't parse attributes properly
  typedef DEPRECATED__g1_interfaces__msg__PlacePose
    std::shared_ptr<g1_interfaces::msg::PlacePose_<ContainerAllocator>>
    Ptr;
  typedef DEPRECATED__g1_interfaces__msg__PlacePose
    std::shared_ptr<g1_interfaces::msg::PlacePose_<ContainerAllocator> const>
    ConstPtr;

  // comparison operators
  bool operator==(const PlacePose_ & other) const
  {
    if (this->place_pose_stamped != other.place_pose_stamped) {
      return false;
    }
    if (this->place_comp != other.place_comp) {
      return false;
    }
    return true;
  }
  bool operator!=(const PlacePose_ & other) const
  {
    return !this->operator==(other);
  }
};  // struct PlacePose_

// alias to use template instance with default allocator
using PlacePose =
  g1_interfaces::msg::PlacePose_<std::allocator<void>>;

// constant definitions

}  // namespace msg

}  // namespace g1_interfaces

#endif  // G1_INTERFACES__MSG__DETAIL__PLACE_POSE__STRUCT_HPP_
