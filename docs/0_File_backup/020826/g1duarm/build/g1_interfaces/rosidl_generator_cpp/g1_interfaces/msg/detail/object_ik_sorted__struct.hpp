// generated from rosidl_generator_cpp/resource/idl__struct.hpp.em
// with input from g1_interfaces:msg/ObjectIKSorted.idl
// generated code does not contain a copyright notice

#ifndef G1_INTERFACES__MSG__DETAIL__OBJECT_IK_SORTED__STRUCT_HPP_
#define G1_INTERFACES__MSG__DETAIL__OBJECT_IK_SORTED__STRUCT_HPP_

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
// Member 'ik_grasp_target_comp'
// Member 'ik_grasp_offset_comp'
// Member 'ik_place_target_comp'
// Member 'ik_place_offset_comp'
// Member 'ik_offset_comp'
// Member 'ik_target_comp'
#include "g1_interfaces/msg/detail/ik_joints_comp__struct.hpp"

#ifndef _WIN32
# define DEPRECATED__g1_interfaces__msg__ObjectIKSorted __attribute__((deprecated))
#else
# define DEPRECATED__g1_interfaces__msg__ObjectIKSorted __declspec(deprecated)
#endif

namespace g1_interfaces
{

namespace msg
{

// message struct
template<class ContainerAllocator>
struct ObjectIKSorted_
{
  using Type = ObjectIKSorted_<ContainerAllocator>;

  explicit ObjectIKSorted_(rosidl_runtime_cpp::MessageInitialization _init = rosidl_runtime_cpp::MessageInitialization::ALL)
  : object_info(_init),
    action_info(_init),
    action_comp(_init),
    ik_grasp_target_comp(_init),
    ik_grasp_offset_comp(_init),
    ik_place_target_comp(_init),
    ik_place_offset_comp(_init),
    ik_offset_comp(_init),
    ik_target_comp(_init)
  {
    if (rosidl_runtime_cpp::MessageInitialization::ALL == _init ||
      rosidl_runtime_cpp::MessageInitialization::ZERO == _init)
    {
      this->ik_success = false;
      this->q_sol_id = 0l;
      this->grasp_target_variant = "";
      this->grasp_offset_variant = "";
      this->grasp_total_cost = 0.0;
      this->place_target_variant = "";
      this->place_offset_variant = "";
      this->place_total_cost = 0.0;
      this->sort_cost = 0.0;
    }
  }

  explicit ObjectIKSorted_(const ContainerAllocator & _alloc, rosidl_runtime_cpp::MessageInitialization _init = rosidl_runtime_cpp::MessageInitialization::ALL)
  : object_info(_alloc, _init),
    action_info(_alloc, _init),
    action_comp(_alloc, _init),
    grasp_target_variant(_alloc),
    grasp_offset_variant(_alloc),
    ik_grasp_target_comp(_alloc, _init),
    ik_grasp_offset_comp(_alloc, _init),
    place_target_variant(_alloc),
    place_offset_variant(_alloc),
    ik_place_target_comp(_alloc, _init),
    ik_place_offset_comp(_alloc, _init),
    ik_offset_comp(_alloc, _init),
    ik_target_comp(_alloc, _init)
  {
    if (rosidl_runtime_cpp::MessageInitialization::ALL == _init ||
      rosidl_runtime_cpp::MessageInitialization::ZERO == _init)
    {
      this->ik_success = false;
      this->q_sol_id = 0l;
      this->grasp_target_variant = "";
      this->grasp_offset_variant = "";
      this->grasp_total_cost = 0.0;
      this->place_target_variant = "";
      this->place_offset_variant = "";
      this->place_total_cost = 0.0;
      this->sort_cost = 0.0;
    }
  }

  // field types and members
  using _ik_success_type =
    bool;
  _ik_success_type ik_success;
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
  using _grasp_target_variant_type =
    std::basic_string<char, std::char_traits<char>, typename std::allocator_traits<ContainerAllocator>::template rebind_alloc<char>>;
  _grasp_target_variant_type grasp_target_variant;
  using _grasp_offset_variant_type =
    std::basic_string<char, std::char_traits<char>, typename std::allocator_traits<ContainerAllocator>::template rebind_alloc<char>>;
  _grasp_offset_variant_type grasp_offset_variant;
  using _q_grasp_target_type =
    std::vector<double, typename std::allocator_traits<ContainerAllocator>::template rebind_alloc<double>>;
  _q_grasp_target_type q_grasp_target;
  using _q_grasp_offset_type =
    std::vector<double, typename std::allocator_traits<ContainerAllocator>::template rebind_alloc<double>>;
  _q_grasp_offset_type q_grasp_offset;
  using _ik_grasp_target_comp_type =
    g1_interfaces::msg::IKJointsComp_<ContainerAllocator>;
  _ik_grasp_target_comp_type ik_grasp_target_comp;
  using _ik_grasp_offset_comp_type =
    g1_interfaces::msg::IKJointsComp_<ContainerAllocator>;
  _ik_grasp_offset_comp_type ik_grasp_offset_comp;
  using _grasp_total_cost_type =
    double;
  _grasp_total_cost_type grasp_total_cost;
  using _place_target_variant_type =
    std::basic_string<char, std::char_traits<char>, typename std::allocator_traits<ContainerAllocator>::template rebind_alloc<char>>;
  _place_target_variant_type place_target_variant;
  using _place_offset_variant_type =
    std::basic_string<char, std::char_traits<char>, typename std::allocator_traits<ContainerAllocator>::template rebind_alloc<char>>;
  _place_offset_variant_type place_offset_variant;
  using _q_place_target_type =
    std::vector<double, typename std::allocator_traits<ContainerAllocator>::template rebind_alloc<double>>;
  _q_place_target_type q_place_target;
  using _q_place_offset_type =
    std::vector<double, typename std::allocator_traits<ContainerAllocator>::template rebind_alloc<double>>;
  _q_place_offset_type q_place_offset;
  using _ik_place_target_comp_type =
    g1_interfaces::msg::IKJointsComp_<ContainerAllocator>;
  _ik_place_target_comp_type ik_place_target_comp;
  using _ik_place_offset_comp_type =
    g1_interfaces::msg::IKJointsComp_<ContainerAllocator>;
  _ik_place_offset_comp_type ik_place_offset_comp;
  using _place_total_cost_type =
    double;
  _place_total_cost_type place_total_cost;
  using _q_offset_type =
    std::vector<double, typename std::allocator_traits<ContainerAllocator>::template rebind_alloc<double>>;
  _q_offset_type q_offset;
  using _q_target_type =
    std::vector<double, typename std::allocator_traits<ContainerAllocator>::template rebind_alloc<double>>;
  _q_target_type q_target;
  using _ik_offset_comp_type =
    g1_interfaces::msg::IKJointsComp_<ContainerAllocator>;
  _ik_offset_comp_type ik_offset_comp;
  using _ik_target_comp_type =
    g1_interfaces::msg::IKJointsComp_<ContainerAllocator>;
  _ik_target_comp_type ik_target_comp;
  using _sort_cost_type =
    double;
  _sort_cost_type sort_cost;

  // setters for named parameter idiom
  Type & set__ik_success(
    const bool & _arg)
  {
    this->ik_success = _arg;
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
  Type & set__q_sol_id(
    const int32_t & _arg)
  {
    this->q_sol_id = _arg;
    return *this;
  }
  Type & set__grasp_target_variant(
    const std::basic_string<char, std::char_traits<char>, typename std::allocator_traits<ContainerAllocator>::template rebind_alloc<char>> & _arg)
  {
    this->grasp_target_variant = _arg;
    return *this;
  }
  Type & set__grasp_offset_variant(
    const std::basic_string<char, std::char_traits<char>, typename std::allocator_traits<ContainerAllocator>::template rebind_alloc<char>> & _arg)
  {
    this->grasp_offset_variant = _arg;
    return *this;
  }
  Type & set__q_grasp_target(
    const std::vector<double, typename std::allocator_traits<ContainerAllocator>::template rebind_alloc<double>> & _arg)
  {
    this->q_grasp_target = _arg;
    return *this;
  }
  Type & set__q_grasp_offset(
    const std::vector<double, typename std::allocator_traits<ContainerAllocator>::template rebind_alloc<double>> & _arg)
  {
    this->q_grasp_offset = _arg;
    return *this;
  }
  Type & set__ik_grasp_target_comp(
    const g1_interfaces::msg::IKJointsComp_<ContainerAllocator> & _arg)
  {
    this->ik_grasp_target_comp = _arg;
    return *this;
  }
  Type & set__ik_grasp_offset_comp(
    const g1_interfaces::msg::IKJointsComp_<ContainerAllocator> & _arg)
  {
    this->ik_grasp_offset_comp = _arg;
    return *this;
  }
  Type & set__grasp_total_cost(
    const double & _arg)
  {
    this->grasp_total_cost = _arg;
    return *this;
  }
  Type & set__place_target_variant(
    const std::basic_string<char, std::char_traits<char>, typename std::allocator_traits<ContainerAllocator>::template rebind_alloc<char>> & _arg)
  {
    this->place_target_variant = _arg;
    return *this;
  }
  Type & set__place_offset_variant(
    const std::basic_string<char, std::char_traits<char>, typename std::allocator_traits<ContainerAllocator>::template rebind_alloc<char>> & _arg)
  {
    this->place_offset_variant = _arg;
    return *this;
  }
  Type & set__q_place_target(
    const std::vector<double, typename std::allocator_traits<ContainerAllocator>::template rebind_alloc<double>> & _arg)
  {
    this->q_place_target = _arg;
    return *this;
  }
  Type & set__q_place_offset(
    const std::vector<double, typename std::allocator_traits<ContainerAllocator>::template rebind_alloc<double>> & _arg)
  {
    this->q_place_offset = _arg;
    return *this;
  }
  Type & set__ik_place_target_comp(
    const g1_interfaces::msg::IKJointsComp_<ContainerAllocator> & _arg)
  {
    this->ik_place_target_comp = _arg;
    return *this;
  }
  Type & set__ik_place_offset_comp(
    const g1_interfaces::msg::IKJointsComp_<ContainerAllocator> & _arg)
  {
    this->ik_place_offset_comp = _arg;
    return *this;
  }
  Type & set__place_total_cost(
    const double & _arg)
  {
    this->place_total_cost = _arg;
    return *this;
  }
  Type & set__q_offset(
    const std::vector<double, typename std::allocator_traits<ContainerAllocator>::template rebind_alloc<double>> & _arg)
  {
    this->q_offset = _arg;
    return *this;
  }
  Type & set__q_target(
    const std::vector<double, typename std::allocator_traits<ContainerAllocator>::template rebind_alloc<double>> & _arg)
  {
    this->q_target = _arg;
    return *this;
  }
  Type & set__ik_offset_comp(
    const g1_interfaces::msg::IKJointsComp_<ContainerAllocator> & _arg)
  {
    this->ik_offset_comp = _arg;
    return *this;
  }
  Type & set__ik_target_comp(
    const g1_interfaces::msg::IKJointsComp_<ContainerAllocator> & _arg)
  {
    this->ik_target_comp = _arg;
    return *this;
  }
  Type & set__sort_cost(
    const double & _arg)
  {
    this->sort_cost = _arg;
    return *this;
  }

  // constant declarations

  // pointer types
  using RawPtr =
    g1_interfaces::msg::ObjectIKSorted_<ContainerAllocator> *;
  using ConstRawPtr =
    const g1_interfaces::msg::ObjectIKSorted_<ContainerAllocator> *;
  using SharedPtr =
    std::shared_ptr<g1_interfaces::msg::ObjectIKSorted_<ContainerAllocator>>;
  using ConstSharedPtr =
    std::shared_ptr<g1_interfaces::msg::ObjectIKSorted_<ContainerAllocator> const>;

  template<typename Deleter = std::default_delete<
      g1_interfaces::msg::ObjectIKSorted_<ContainerAllocator>>>
  using UniquePtrWithDeleter =
    std::unique_ptr<g1_interfaces::msg::ObjectIKSorted_<ContainerAllocator>, Deleter>;

  using UniquePtr = UniquePtrWithDeleter<>;

  template<typename Deleter = std::default_delete<
      g1_interfaces::msg::ObjectIKSorted_<ContainerAllocator>>>
  using ConstUniquePtrWithDeleter =
    std::unique_ptr<g1_interfaces::msg::ObjectIKSorted_<ContainerAllocator> const, Deleter>;
  using ConstUniquePtr = ConstUniquePtrWithDeleter<>;

  using WeakPtr =
    std::weak_ptr<g1_interfaces::msg::ObjectIKSorted_<ContainerAllocator>>;
  using ConstWeakPtr =
    std::weak_ptr<g1_interfaces::msg::ObjectIKSorted_<ContainerAllocator> const>;

  // pointer types similar to ROS 1, use SharedPtr / ConstSharedPtr instead
  // NOTE: Can't use 'using' here because GNU C++ can't parse attributes properly
  typedef DEPRECATED__g1_interfaces__msg__ObjectIKSorted
    std::shared_ptr<g1_interfaces::msg::ObjectIKSorted_<ContainerAllocator>>
    Ptr;
  typedef DEPRECATED__g1_interfaces__msg__ObjectIKSorted
    std::shared_ptr<g1_interfaces::msg::ObjectIKSorted_<ContainerAllocator> const>
    ConstPtr;

  // comparison operators
  bool operator==(const ObjectIKSorted_ & other) const
  {
    if (this->ik_success != other.ik_success) {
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
    if (this->q_sol_id != other.q_sol_id) {
      return false;
    }
    if (this->grasp_target_variant != other.grasp_target_variant) {
      return false;
    }
    if (this->grasp_offset_variant != other.grasp_offset_variant) {
      return false;
    }
    if (this->q_grasp_target != other.q_grasp_target) {
      return false;
    }
    if (this->q_grasp_offset != other.q_grasp_offset) {
      return false;
    }
    if (this->ik_grasp_target_comp != other.ik_grasp_target_comp) {
      return false;
    }
    if (this->ik_grasp_offset_comp != other.ik_grasp_offset_comp) {
      return false;
    }
    if (this->grasp_total_cost != other.grasp_total_cost) {
      return false;
    }
    if (this->place_target_variant != other.place_target_variant) {
      return false;
    }
    if (this->place_offset_variant != other.place_offset_variant) {
      return false;
    }
    if (this->q_place_target != other.q_place_target) {
      return false;
    }
    if (this->q_place_offset != other.q_place_offset) {
      return false;
    }
    if (this->ik_place_target_comp != other.ik_place_target_comp) {
      return false;
    }
    if (this->ik_place_offset_comp != other.ik_place_offset_comp) {
      return false;
    }
    if (this->place_total_cost != other.place_total_cost) {
      return false;
    }
    if (this->q_offset != other.q_offset) {
      return false;
    }
    if (this->q_target != other.q_target) {
      return false;
    }
    if (this->ik_offset_comp != other.ik_offset_comp) {
      return false;
    }
    if (this->ik_target_comp != other.ik_target_comp) {
      return false;
    }
    if (this->sort_cost != other.sort_cost) {
      return false;
    }
    return true;
  }
  bool operator!=(const ObjectIKSorted_ & other) const
  {
    return !this->operator==(other);
  }
};  // struct ObjectIKSorted_

// alias to use template instance with default allocator
using ObjectIKSorted =
  g1_interfaces::msg::ObjectIKSorted_<std::allocator<void>>;

// constant definitions

}  // namespace msg

}  // namespace g1_interfaces

#endif  // G1_INTERFACES__MSG__DETAIL__OBJECT_IK_SORTED__STRUCT_HPP_
