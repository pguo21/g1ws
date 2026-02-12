// generated from rosidl_generator_cpp/resource/idl__struct.hpp.em
// with input from g1_interfaces:msg/ObjectIKInfo.idl
// generated code does not contain a copyright notice

#ifndef G1_INTERFACES__MSG__DETAIL__OBJECT_IK_INFO__STRUCT_HPP_
#define G1_INTERFACES__MSG__DETAIL__OBJECT_IK_INFO__STRUCT_HPP_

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
// Member 'action_info'
#include "g1_interfaces/msg/detail/action_info__struct.hpp"
// Member 'action_comp'
#include "g1_interfaces/msg/detail/action_comp__struct.hpp"

#ifndef _WIN32
# define DEPRECATED__g1_interfaces__msg__ObjectIKInfo __attribute__((deprecated))
#else
# define DEPRECATED__g1_interfaces__msg__ObjectIKInfo __declspec(deprecated)
#endif

namespace g1_interfaces
{

namespace msg
{

// message struct
template<class ContainerAllocator>
struct ObjectIKInfo_
{
  using Type = ObjectIKInfo_<ContainerAllocator>;

  explicit ObjectIKInfo_(rosidl_runtime_cpp::MessageInitialization _init = rosidl_runtime_cpp::MessageInitialization::ALL)
  : object_info(_init),
    action_info(_init),
    action_comp(_init)
  {
    if (rosidl_runtime_cpp::MessageInitialization::ALL == _init ||
      rosidl_runtime_cpp::MessageInitialization::ZERO == _init)
    {
      this->q_sol_id = 0l;
      this->cost_total = 0.0;
    }
  }

  explicit ObjectIKInfo_(const ContainerAllocator & _alloc, rosidl_runtime_cpp::MessageInitialization _init = rosidl_runtime_cpp::MessageInitialization::ALL)
  : object_info(_alloc, _init),
    action_info(_alloc, _init),
    action_comp(_alloc, _init)
  {
    if (rosidl_runtime_cpp::MessageInitialization::ALL == _init ||
      rosidl_runtime_cpp::MessageInitialization::ZERO == _init)
    {
      this->q_sol_id = 0l;
      this->cost_total = 0.0;
    }
  }

  // field types and members
  using _object_info_type =
    g1_interfaces::msg::ObjectInfo_<ContainerAllocator>;
  _object_info_type object_info;
  using _action_info_type =
    g1_interfaces::msg::ActionInfo_<ContainerAllocator>;
  _action_info_type action_info;
  using _action_comp_type =
    g1_interfaces::msg::ActionComp_<ContainerAllocator>;
  _action_comp_type action_comp;
  using _q_sol_id_type =
    int32_t;
  _q_sol_id_type q_sol_id;
  using _cost_total_type =
    double;
  _cost_total_type cost_total;

  // setters for named parameter idiom
  Type & set__object_info(
    const g1_interfaces::msg::ObjectInfo_<ContainerAllocator> & _arg)
  {
    this->object_info = _arg;
    return *this;
  }
  Type & set__action_info(
    const g1_interfaces::msg::ActionInfo_<ContainerAllocator> & _arg)
  {
    this->action_info = _arg;
    return *this;
  }
  Type & set__action_comp(
    const g1_interfaces::msg::ActionComp_<ContainerAllocator> & _arg)
  {
    this->action_comp = _arg;
    return *this;
  }
  Type & set__q_sol_id(
    const int32_t & _arg)
  {
    this->q_sol_id = _arg;
    return *this;
  }
  Type & set__cost_total(
    const double & _arg)
  {
    this->cost_total = _arg;
    return *this;
  }

  // constant declarations

  // pointer types
  using RawPtr =
    g1_interfaces::msg::ObjectIKInfo_<ContainerAllocator> *;
  using ConstRawPtr =
    const g1_interfaces::msg::ObjectIKInfo_<ContainerAllocator> *;
  using SharedPtr =
    std::shared_ptr<g1_interfaces::msg::ObjectIKInfo_<ContainerAllocator>>;
  using ConstSharedPtr =
    std::shared_ptr<g1_interfaces::msg::ObjectIKInfo_<ContainerAllocator> const>;

  template<typename Deleter = std::default_delete<
      g1_interfaces::msg::ObjectIKInfo_<ContainerAllocator>>>
  using UniquePtrWithDeleter =
    std::unique_ptr<g1_interfaces::msg::ObjectIKInfo_<ContainerAllocator>, Deleter>;

  using UniquePtr = UniquePtrWithDeleter<>;

  template<typename Deleter = std::default_delete<
      g1_interfaces::msg::ObjectIKInfo_<ContainerAllocator>>>
  using ConstUniquePtrWithDeleter =
    std::unique_ptr<g1_interfaces::msg::ObjectIKInfo_<ContainerAllocator> const, Deleter>;
  using ConstUniquePtr = ConstUniquePtrWithDeleter<>;

  using WeakPtr =
    std::weak_ptr<g1_interfaces::msg::ObjectIKInfo_<ContainerAllocator>>;
  using ConstWeakPtr =
    std::weak_ptr<g1_interfaces::msg::ObjectIKInfo_<ContainerAllocator> const>;

  // pointer types similar to ROS 1, use SharedPtr / ConstSharedPtr instead
  // NOTE: Can't use 'using' here because GNU C++ can't parse attributes properly
  typedef DEPRECATED__g1_interfaces__msg__ObjectIKInfo
    std::shared_ptr<g1_interfaces::msg::ObjectIKInfo_<ContainerAllocator>>
    Ptr;
  typedef DEPRECATED__g1_interfaces__msg__ObjectIKInfo
    std::shared_ptr<g1_interfaces::msg::ObjectIKInfo_<ContainerAllocator> const>
    ConstPtr;

  // comparison operators
  bool operator==(const ObjectIKInfo_ & other) const
  {
    if (this->object_info != other.object_info) {
      return false;
    }
    if (this->action_info != other.action_info) {
      return false;
    }
    if (this->action_comp != other.action_comp) {
      return false;
    }
    if (this->q_sol_id != other.q_sol_id) {
      return false;
    }
    if (this->cost_total != other.cost_total) {
      return false;
    }
    return true;
  }
  bool operator!=(const ObjectIKInfo_ & other) const
  {
    return !this->operator==(other);
  }
};  // struct ObjectIKInfo_

// alias to use template instance with default allocator
using ObjectIKInfo =
  g1_interfaces::msg::ObjectIKInfo_<std::allocator<void>>;

// constant definitions

}  // namespace msg

}  // namespace g1_interfaces

#endif  // G1_INTERFACES__MSG__DETAIL__OBJECT_IK_INFO__STRUCT_HPP_
