// generated from rosidl_generator_cpp/resource/idl__struct.hpp.em
// with input from g1_interfaces:msg/GraspPose.idl
// generated code does not contain a copyright notice

#ifndef G1_INTERFACES__MSG__DETAIL__GRASP_POSE__STRUCT_HPP_
#define G1_INTERFACES__MSG__DETAIL__GRASP_POSE__STRUCT_HPP_

#include <algorithm>
#include <array>
#include <cstdint>
#include <memory>
#include <string>
#include <vector>

#include "rosidl_runtime_cpp/bounded_vector.hpp"
#include "rosidl_runtime_cpp/message_initialization.hpp"


// Include directives for member types
// Member 'grasp_pose_stamped'
#include "geometry_msgs/msg/detail/pose_stamped__struct.hpp"
// Member 'grasp_comp'
#include "g1_interfaces/msg/detail/grasp_comp__struct.hpp"

#ifndef _WIN32
# define DEPRECATED__g1_interfaces__msg__GraspPose __attribute__((deprecated))
#else
# define DEPRECATED__g1_interfaces__msg__GraspPose __declspec(deprecated)
#endif

namespace g1_interfaces
{

namespace msg
{

// message struct
template<class ContainerAllocator>
struct GraspPose_
{
  using Type = GraspPose_<ContainerAllocator>;

  explicit GraspPose_(rosidl_runtime_cpp::MessageInitialization _init = rosidl_runtime_cpp::MessageInitialization::ALL)
  : grasp_pose_stamped(_init),
    grasp_comp(_init)
  {
    (void)_init;
  }

  explicit GraspPose_(const ContainerAllocator & _alloc, rosidl_runtime_cpp::MessageInitialization _init = rosidl_runtime_cpp::MessageInitialization::ALL)
  : grasp_pose_stamped(_alloc, _init),
    grasp_comp(_alloc, _init)
  {
    (void)_init;
  }

  // field types and members
  using _grasp_pose_stamped_type =
    geometry_msgs::msg::PoseStamped_<ContainerAllocator>;
  _grasp_pose_stamped_type grasp_pose_stamped;
  using _grasp_comp_type =
    g1_interfaces::msg::GraspCOMP_<ContainerAllocator>;
  _grasp_comp_type grasp_comp;

  // setters for named parameter idiom
  Type & set__grasp_pose_stamped(
    const geometry_msgs::msg::PoseStamped_<ContainerAllocator> & _arg)
  {
    this->grasp_pose_stamped = _arg;
    return *this;
  }
  Type & set__grasp_comp(
    const g1_interfaces::msg::GraspCOMP_<ContainerAllocator> & _arg)
  {
    this->grasp_comp = _arg;
    return *this;
  }

  // constant declarations

  // pointer types
  using RawPtr =
    g1_interfaces::msg::GraspPose_<ContainerAllocator> *;
  using ConstRawPtr =
    const g1_interfaces::msg::GraspPose_<ContainerAllocator> *;
  using SharedPtr =
    std::shared_ptr<g1_interfaces::msg::GraspPose_<ContainerAllocator>>;
  using ConstSharedPtr =
    std::shared_ptr<g1_interfaces::msg::GraspPose_<ContainerAllocator> const>;

  template<typename Deleter = std::default_delete<
      g1_interfaces::msg::GraspPose_<ContainerAllocator>>>
  using UniquePtrWithDeleter =
    std::unique_ptr<g1_interfaces::msg::GraspPose_<ContainerAllocator>, Deleter>;

  using UniquePtr = UniquePtrWithDeleter<>;

  template<typename Deleter = std::default_delete<
      g1_interfaces::msg::GraspPose_<ContainerAllocator>>>
  using ConstUniquePtrWithDeleter =
    std::unique_ptr<g1_interfaces::msg::GraspPose_<ContainerAllocator> const, Deleter>;
  using ConstUniquePtr = ConstUniquePtrWithDeleter<>;

  using WeakPtr =
    std::weak_ptr<g1_interfaces::msg::GraspPose_<ContainerAllocator>>;
  using ConstWeakPtr =
    std::weak_ptr<g1_interfaces::msg::GraspPose_<ContainerAllocator> const>;

  // pointer types similar to ROS 1, use SharedPtr / ConstSharedPtr instead
  // NOTE: Can't use 'using' here because GNU C++ can't parse attributes properly
  typedef DEPRECATED__g1_interfaces__msg__GraspPose
    std::shared_ptr<g1_interfaces::msg::GraspPose_<ContainerAllocator>>
    Ptr;
  typedef DEPRECATED__g1_interfaces__msg__GraspPose
    std::shared_ptr<g1_interfaces::msg::GraspPose_<ContainerAllocator> const>
    ConstPtr;

  // comparison operators
  bool operator==(const GraspPose_ & other) const
  {
    if (this->grasp_pose_stamped != other.grasp_pose_stamped) {
      return false;
    }
    if (this->grasp_comp != other.grasp_comp) {
      return false;
    }
    return true;
  }
  bool operator!=(const GraspPose_ & other) const
  {
    return !this->operator==(other);
  }
};  // struct GraspPose_

// alias to use template instance with default allocator
using GraspPose =
  g1_interfaces::msg::GraspPose_<std::allocator<void>>;

// constant definitions

}  // namespace msg

}  // namespace g1_interfaces

#endif  // G1_INTERFACES__MSG__DETAIL__GRASP_POSE__STRUCT_HPP_
