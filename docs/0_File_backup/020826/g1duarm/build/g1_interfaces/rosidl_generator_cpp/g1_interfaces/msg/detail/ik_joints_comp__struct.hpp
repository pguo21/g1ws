// generated from rosidl_generator_cpp/resource/idl__struct.hpp.em
// with input from g1_interfaces:msg/IKJointsComp.idl
// generated code does not contain a copyright notice

#ifndef G1_INTERFACES__MSG__DETAIL__IK_JOINTS_COMP__STRUCT_HPP_
#define G1_INTERFACES__MSG__DETAIL__IK_JOINTS_COMP__STRUCT_HPP_

#include <algorithm>
#include <array>
#include <cstdint>
#include <memory>
#include <string>
#include <vector>

#include "rosidl_runtime_cpp/bounded_vector.hpp"
#include "rosidl_runtime_cpp/message_initialization.hpp"


// Include directives for member types
// Member 'action_comp'
#include "g1_interfaces/msg/detail/action_comp__struct.hpp"

#ifndef _WIN32
# define DEPRECATED__g1_interfaces__msg__IKJointsComp __attribute__((deprecated))
#else
# define DEPRECATED__g1_interfaces__msg__IKJointsComp __declspec(deprecated)
#endif

namespace g1_interfaces
{

namespace msg
{

// message struct
template<class ContainerAllocator>
struct IKJointsComp_
{
  using Type = IKJointsComp_<ContainerAllocator>;

  explicit IKJointsComp_(rosidl_runtime_cpp::MessageInitialization _init = rosidl_runtime_cpp::MessageInitialization::ALL)
  : action_comp(_init)
  {
    if (rosidl_runtime_cpp::MessageInitialization::ALL == _init ||
      rosidl_runtime_cpp::MessageInitialization::ZERO == _init)
    {
      this->cost_displ = 0.0;
      this->cost_limit = 0.0;
      this->cost_manip = 0.0;
      this->cost_flip = 0.0;
      this->cost_total = 0.0;
    }
  }

  explicit IKJointsComp_(const ContainerAllocator & _alloc, rosidl_runtime_cpp::MessageInitialization _init = rosidl_runtime_cpp::MessageInitialization::ALL)
  : action_comp(_alloc, _init)
  {
    if (rosidl_runtime_cpp::MessageInitialization::ALL == _init ||
      rosidl_runtime_cpp::MessageInitialization::ZERO == _init)
    {
      this->cost_displ = 0.0;
      this->cost_limit = 0.0;
      this->cost_manip = 0.0;
      this->cost_flip = 0.0;
      this->cost_total = 0.0;
    }
  }

  // field types and members
  using _cost_displ_type =
    double;
  _cost_displ_type cost_displ;
  using _cost_limit_type =
    double;
  _cost_limit_type cost_limit;
  using _cost_manip_type =
    double;
  _cost_manip_type cost_manip;
  using _cost_flip_type =
    double;
  _cost_flip_type cost_flip;
  using _cost_total_type =
    double;
  _cost_total_type cost_total;
  using _action_comp_type =
    g1_interfaces::msg::ActionComp_<ContainerAllocator>;
  _action_comp_type action_comp;

  // setters for named parameter idiom
  Type & set__cost_displ(
    const double & _arg)
  {
    this->cost_displ = _arg;
    return *this;
  }
  Type & set__cost_limit(
    const double & _arg)
  {
    this->cost_limit = _arg;
    return *this;
  }
  Type & set__cost_manip(
    const double & _arg)
  {
    this->cost_manip = _arg;
    return *this;
  }
  Type & set__cost_flip(
    const double & _arg)
  {
    this->cost_flip = _arg;
    return *this;
  }
  Type & set__cost_total(
    const double & _arg)
  {
    this->cost_total = _arg;
    return *this;
  }
  Type & set__action_comp(
    const g1_interfaces::msg::ActionComp_<ContainerAllocator> & _arg)
  {
    this->action_comp = _arg;
    return *this;
  }

  // constant declarations

  // pointer types
  using RawPtr =
    g1_interfaces::msg::IKJointsComp_<ContainerAllocator> *;
  using ConstRawPtr =
    const g1_interfaces::msg::IKJointsComp_<ContainerAllocator> *;
  using SharedPtr =
    std::shared_ptr<g1_interfaces::msg::IKJointsComp_<ContainerAllocator>>;
  using ConstSharedPtr =
    std::shared_ptr<g1_interfaces::msg::IKJointsComp_<ContainerAllocator> const>;

  template<typename Deleter = std::default_delete<
      g1_interfaces::msg::IKJointsComp_<ContainerAllocator>>>
  using UniquePtrWithDeleter =
    std::unique_ptr<g1_interfaces::msg::IKJointsComp_<ContainerAllocator>, Deleter>;

  using UniquePtr = UniquePtrWithDeleter<>;

  template<typename Deleter = std::default_delete<
      g1_interfaces::msg::IKJointsComp_<ContainerAllocator>>>
  using ConstUniquePtrWithDeleter =
    std::unique_ptr<g1_interfaces::msg::IKJointsComp_<ContainerAllocator> const, Deleter>;
  using ConstUniquePtr = ConstUniquePtrWithDeleter<>;

  using WeakPtr =
    std::weak_ptr<g1_interfaces::msg::IKJointsComp_<ContainerAllocator>>;
  using ConstWeakPtr =
    std::weak_ptr<g1_interfaces::msg::IKJointsComp_<ContainerAllocator> const>;

  // pointer types similar to ROS 1, use SharedPtr / ConstSharedPtr instead
  // NOTE: Can't use 'using' here because GNU C++ can't parse attributes properly
  typedef DEPRECATED__g1_interfaces__msg__IKJointsComp
    std::shared_ptr<g1_interfaces::msg::IKJointsComp_<ContainerAllocator>>
    Ptr;
  typedef DEPRECATED__g1_interfaces__msg__IKJointsComp
    std::shared_ptr<g1_interfaces::msg::IKJointsComp_<ContainerAllocator> const>
    ConstPtr;

  // comparison operators
  bool operator==(const IKJointsComp_ & other) const
  {
    if (this->cost_displ != other.cost_displ) {
      return false;
    }
    if (this->cost_limit != other.cost_limit) {
      return false;
    }
    if (this->cost_manip != other.cost_manip) {
      return false;
    }
    if (this->cost_flip != other.cost_flip) {
      return false;
    }
    if (this->cost_total != other.cost_total) {
      return false;
    }
    if (this->action_comp != other.action_comp) {
      return false;
    }
    return true;
  }
  bool operator!=(const IKJointsComp_ & other) const
  {
    return !this->operator==(other);
  }
};  // struct IKJointsComp_

// alias to use template instance with default allocator
using IKJointsComp =
  g1_interfaces::msg::IKJointsComp_<std::allocator<void>>;

// constant definitions

}  // namespace msg

}  // namespace g1_interfaces

#endif  // G1_INTERFACES__MSG__DETAIL__IK_JOINTS_COMP__STRUCT_HPP_
