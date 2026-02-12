// generated from rosidl_generator_cpp/resource/idl__struct.hpp.em
// with input from g1_interfaces:msg/PlanOneInfo.idl
// generated code does not contain a copyright notice

#ifndef G1_INTERFACES__MSG__DETAIL__PLAN_ONE_INFO__STRUCT_HPP_
#define G1_INTERFACES__MSG__DETAIL__PLAN_ONE_INFO__STRUCT_HPP_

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
# define DEPRECATED__g1_interfaces__msg__PlanOneInfo __attribute__((deprecated))
#else
# define DEPRECATED__g1_interfaces__msg__PlanOneInfo __declspec(deprecated)
#endif

namespace g1_interfaces
{

namespace msg
{

// message struct
template<class ContainerAllocator>
struct PlanOneInfo_
{
  using Type = PlanOneInfo_<ContainerAllocator>;

  explicit PlanOneInfo_(rosidl_runtime_cpp::MessageInitialization _init = rosidl_runtime_cpp::MessageInitialization::ALL)
  : object_info(_init),
    action_info(_init),
    action_comp(_init)
  {
    if (rosidl_runtime_cpp::MessageInitialization::ALL == _init ||
      rosidl_runtime_cpp::MessageInitialization::ZERO == _init)
    {
      this->traj_id = 0l;
      this->traj_planner = "";
      this->plan_time = 0.0;
      this->traj_distance = 0.0;
      this->traj_duration = 0.0;
      this->max_velocity = 0.0;
      this->avg_velocity = 0.0;
      this->max_acceleration = 0.0;
      this->avg_acceleration = 0.0;
      this->num_points = 0l;
    }
  }

  explicit PlanOneInfo_(const ContainerAllocator & _alloc, rosidl_runtime_cpp::MessageInitialization _init = rosidl_runtime_cpp::MessageInitialization::ALL)
  : object_info(_alloc, _init),
    action_info(_alloc, _init),
    action_comp(_alloc, _init),
    traj_planner(_alloc)
  {
    if (rosidl_runtime_cpp::MessageInitialization::ALL == _init ||
      rosidl_runtime_cpp::MessageInitialization::ZERO == _init)
    {
      this->traj_id = 0l;
      this->traj_planner = "";
      this->plan_time = 0.0;
      this->traj_distance = 0.0;
      this->traj_duration = 0.0;
      this->max_velocity = 0.0;
      this->avg_velocity = 0.0;
      this->max_acceleration = 0.0;
      this->avg_acceleration = 0.0;
      this->num_points = 0l;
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
  using _traj_id_type =
    int32_t;
  _traj_id_type traj_id;
  using _traj_planner_type =
    std::basic_string<char, std::char_traits<char>, typename std::allocator_traits<ContainerAllocator>::template rebind_alloc<char>>;
  _traj_planner_type traj_planner;
  using _plan_time_type =
    double;
  _plan_time_type plan_time;
  using _traj_distance_type =
    double;
  _traj_distance_type traj_distance;
  using _traj_duration_type =
    double;
  _traj_duration_type traj_duration;
  using _max_velocity_type =
    double;
  _max_velocity_type max_velocity;
  using _avg_velocity_type =
    double;
  _avg_velocity_type avg_velocity;
  using _max_acceleration_type =
    double;
  _max_acceleration_type max_acceleration;
  using _avg_acceleration_type =
    double;
  _avg_acceleration_type avg_acceleration;
  using _num_points_type =
    int32_t;
  _num_points_type num_points;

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
  Type & set__traj_id(
    const int32_t & _arg)
  {
    this->traj_id = _arg;
    return *this;
  }
  Type & set__traj_planner(
    const std::basic_string<char, std::char_traits<char>, typename std::allocator_traits<ContainerAllocator>::template rebind_alloc<char>> & _arg)
  {
    this->traj_planner = _arg;
    return *this;
  }
  Type & set__plan_time(
    const double & _arg)
  {
    this->plan_time = _arg;
    return *this;
  }
  Type & set__traj_distance(
    const double & _arg)
  {
    this->traj_distance = _arg;
    return *this;
  }
  Type & set__traj_duration(
    const double & _arg)
  {
    this->traj_duration = _arg;
    return *this;
  }
  Type & set__max_velocity(
    const double & _arg)
  {
    this->max_velocity = _arg;
    return *this;
  }
  Type & set__avg_velocity(
    const double & _arg)
  {
    this->avg_velocity = _arg;
    return *this;
  }
  Type & set__max_acceleration(
    const double & _arg)
  {
    this->max_acceleration = _arg;
    return *this;
  }
  Type & set__avg_acceleration(
    const double & _arg)
  {
    this->avg_acceleration = _arg;
    return *this;
  }
  Type & set__num_points(
    const int32_t & _arg)
  {
    this->num_points = _arg;
    return *this;
  }

  // constant declarations

  // pointer types
  using RawPtr =
    g1_interfaces::msg::PlanOneInfo_<ContainerAllocator> *;
  using ConstRawPtr =
    const g1_interfaces::msg::PlanOneInfo_<ContainerAllocator> *;
  using SharedPtr =
    std::shared_ptr<g1_interfaces::msg::PlanOneInfo_<ContainerAllocator>>;
  using ConstSharedPtr =
    std::shared_ptr<g1_interfaces::msg::PlanOneInfo_<ContainerAllocator> const>;

  template<typename Deleter = std::default_delete<
      g1_interfaces::msg::PlanOneInfo_<ContainerAllocator>>>
  using UniquePtrWithDeleter =
    std::unique_ptr<g1_interfaces::msg::PlanOneInfo_<ContainerAllocator>, Deleter>;

  using UniquePtr = UniquePtrWithDeleter<>;

  template<typename Deleter = std::default_delete<
      g1_interfaces::msg::PlanOneInfo_<ContainerAllocator>>>
  using ConstUniquePtrWithDeleter =
    std::unique_ptr<g1_interfaces::msg::PlanOneInfo_<ContainerAllocator> const, Deleter>;
  using ConstUniquePtr = ConstUniquePtrWithDeleter<>;

  using WeakPtr =
    std::weak_ptr<g1_interfaces::msg::PlanOneInfo_<ContainerAllocator>>;
  using ConstWeakPtr =
    std::weak_ptr<g1_interfaces::msg::PlanOneInfo_<ContainerAllocator> const>;

  // pointer types similar to ROS 1, use SharedPtr / ConstSharedPtr instead
  // NOTE: Can't use 'using' here because GNU C++ can't parse attributes properly
  typedef DEPRECATED__g1_interfaces__msg__PlanOneInfo
    std::shared_ptr<g1_interfaces::msg::PlanOneInfo_<ContainerAllocator>>
    Ptr;
  typedef DEPRECATED__g1_interfaces__msg__PlanOneInfo
    std::shared_ptr<g1_interfaces::msg::PlanOneInfo_<ContainerAllocator> const>
    ConstPtr;

  // comparison operators
  bool operator==(const PlanOneInfo_ & other) const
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
    if (this->traj_id != other.traj_id) {
      return false;
    }
    if (this->traj_planner != other.traj_planner) {
      return false;
    }
    if (this->plan_time != other.plan_time) {
      return false;
    }
    if (this->traj_distance != other.traj_distance) {
      return false;
    }
    if (this->traj_duration != other.traj_duration) {
      return false;
    }
    if (this->max_velocity != other.max_velocity) {
      return false;
    }
    if (this->avg_velocity != other.avg_velocity) {
      return false;
    }
    if (this->max_acceleration != other.max_acceleration) {
      return false;
    }
    if (this->avg_acceleration != other.avg_acceleration) {
      return false;
    }
    if (this->num_points != other.num_points) {
      return false;
    }
    return true;
  }
  bool operator!=(const PlanOneInfo_ & other) const
  {
    return !this->operator==(other);
  }
};  // struct PlanOneInfo_

// alias to use template instance with default allocator
using PlanOneInfo =
  g1_interfaces::msg::PlanOneInfo_<std::allocator<void>>;

// constant definitions

}  // namespace msg

}  // namespace g1_interfaces

#endif  // G1_INTERFACES__MSG__DETAIL__PLAN_ONE_INFO__STRUCT_HPP_
