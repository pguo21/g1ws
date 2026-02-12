// generated from rosidl_generator_cpp/resource/idl__struct.hpp.em
// with input from g1_interfaces:msg/PlanMsg.idl
// generated code does not contain a copyright notice

#ifndef G1_INTERFACES__MSG__DETAIL__PLAN_MSG__STRUCT_HPP_
#define G1_INTERFACES__MSG__DETAIL__PLAN_MSG__STRUCT_HPP_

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
// Member 'traj_comp'
#include "g1_interfaces/msg/detail/traj_comp__struct.hpp"

#ifndef _WIN32
# define DEPRECATED__g1_interfaces__msg__PlanMsg __attribute__((deprecated))
#else
# define DEPRECATED__g1_interfaces__msg__PlanMsg __declspec(deprecated)
#endif

namespace g1_interfaces
{

namespace msg
{

// message struct
template<class ContainerAllocator>
struct PlanMsg_
{
  using Type = PlanMsg_<ContainerAllocator>;

  explicit PlanMsg_(rosidl_runtime_cpp::MessageInitialization _init = rosidl_runtime_cpp::MessageInitialization::ALL)
  : object_info(_init),
    action_info(_init),
    action_comp(_init),
    traj_comp(_init)
  {
    if (rosidl_runtime_cpp::MessageInitialization::ALL == _init ||
      rosidl_runtime_cpp::MessageInitialization::ZERO == _init)
    {
      this->success = false;
      this->err_code = 0l;
      this->error_msg = "";
      this->traj_id = 0l;
    }
  }

  explicit PlanMsg_(const ContainerAllocator & _alloc, rosidl_runtime_cpp::MessageInitialization _init = rosidl_runtime_cpp::MessageInitialization::ALL)
  : error_msg(_alloc),
    object_info(_alloc, _init),
    action_info(_alloc, _init),
    action_comp(_alloc, _init),
    traj_comp(_alloc, _init)
  {
    if (rosidl_runtime_cpp::MessageInitialization::ALL == _init ||
      rosidl_runtime_cpp::MessageInitialization::ZERO == _init)
    {
      this->success = false;
      this->err_code = 0l;
      this->error_msg = "";
      this->traj_id = 0l;
    }
  }

  // field types and members
  using _success_type =
    bool;
  _success_type success;
  using _err_code_type =
    int32_t;
  _err_code_type err_code;
  using _error_msg_type =
    std::basic_string<char, std::char_traits<char>, typename std::allocator_traits<ContainerAllocator>::template rebind_alloc<char>>;
  _error_msg_type error_msg;
  using _object_info_type =
    g1_interfaces::msg::ObjectInfo_<ContainerAllocator>;
  _object_info_type object_info;
  using _action_info_type =
    g1_interfaces::msg::ActionInfo_<ContainerAllocator>;
  _action_info_type action_info;
  using _action_comp_type =
    g1_interfaces::msg::ActionComp_<ContainerAllocator>;
  _action_comp_type action_comp;
  using _traj_id_type =
    int32_t;
  _traj_id_type traj_id;
  using _traj_comp_type =
    g1_interfaces::msg::TrajComp_<ContainerAllocator>;
  _traj_comp_type traj_comp;

  // setters for named parameter idiom
  Type & set__success(
    const bool & _arg)
  {
    this->success = _arg;
    return *this;
  }
  Type & set__err_code(
    const int32_t & _arg)
  {
    this->err_code = _arg;
    return *this;
  }
  Type & set__error_msg(
    const std::basic_string<char, std::char_traits<char>, typename std::allocator_traits<ContainerAllocator>::template rebind_alloc<char>> & _arg)
  {
    this->error_msg = _arg;
    return *this;
  }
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
  Type & set__traj_id(
    const int32_t & _arg)
  {
    this->traj_id = _arg;
    return *this;
  }
  Type & set__traj_comp(
    const g1_interfaces::msg::TrajComp_<ContainerAllocator> & _arg)
  {
    this->traj_comp = _arg;
    return *this;
  }

  // constant declarations

  // pointer types
  using RawPtr =
    g1_interfaces::msg::PlanMsg_<ContainerAllocator> *;
  using ConstRawPtr =
    const g1_interfaces::msg::PlanMsg_<ContainerAllocator> *;
  using SharedPtr =
    std::shared_ptr<g1_interfaces::msg::PlanMsg_<ContainerAllocator>>;
  using ConstSharedPtr =
    std::shared_ptr<g1_interfaces::msg::PlanMsg_<ContainerAllocator> const>;

  template<typename Deleter = std::default_delete<
      g1_interfaces::msg::PlanMsg_<ContainerAllocator>>>
  using UniquePtrWithDeleter =
    std::unique_ptr<g1_interfaces::msg::PlanMsg_<ContainerAllocator>, Deleter>;

  using UniquePtr = UniquePtrWithDeleter<>;

  template<typename Deleter = std::default_delete<
      g1_interfaces::msg::PlanMsg_<ContainerAllocator>>>
  using ConstUniquePtrWithDeleter =
    std::unique_ptr<g1_interfaces::msg::PlanMsg_<ContainerAllocator> const, Deleter>;
  using ConstUniquePtr = ConstUniquePtrWithDeleter<>;

  using WeakPtr =
    std::weak_ptr<g1_interfaces::msg::PlanMsg_<ContainerAllocator>>;
  using ConstWeakPtr =
    std::weak_ptr<g1_interfaces::msg::PlanMsg_<ContainerAllocator> const>;

  // pointer types similar to ROS 1, use SharedPtr / ConstSharedPtr instead
  // NOTE: Can't use 'using' here because GNU C++ can't parse attributes properly
  typedef DEPRECATED__g1_interfaces__msg__PlanMsg
    std::shared_ptr<g1_interfaces::msg::PlanMsg_<ContainerAllocator>>
    Ptr;
  typedef DEPRECATED__g1_interfaces__msg__PlanMsg
    std::shared_ptr<g1_interfaces::msg::PlanMsg_<ContainerAllocator> const>
    ConstPtr;

  // comparison operators
  bool operator==(const PlanMsg_ & other) const
  {
    if (this->success != other.success) {
      return false;
    }
    if (this->err_code != other.err_code) {
      return false;
    }
    if (this->error_msg != other.error_msg) {
      return false;
    }
    if (this->object_info != other.object_info) {
      return false;
    }
    if (this->action_info != other.action_info) {
      return false;
    }
    if (this->action_comp != other.action_comp) {
      return false;
    }
    if (this->traj_id != other.traj_id) {
      return false;
    }
    if (this->traj_comp != other.traj_comp) {
      return false;
    }
    return true;
  }
  bool operator!=(const PlanMsg_ & other) const
  {
    return !this->operator==(other);
  }
};  // struct PlanMsg_

// alias to use template instance with default allocator
using PlanMsg =
  g1_interfaces::msg::PlanMsg_<std::allocator<void>>;

// constant definitions

}  // namespace msg

}  // namespace g1_interfaces

#endif  // G1_INTERFACES__MSG__DETAIL__PLAN_MSG__STRUCT_HPP_
