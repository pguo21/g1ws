// generated from rosidl_generator_cpp/resource/idl__struct.hpp.em
// with input from g1_interfaces:msg/TrajComp.idl
// generated code does not contain a copyright notice

#ifndef G1_INTERFACES__MSG__DETAIL__TRAJ_COMP__STRUCT_HPP_
#define G1_INTERFACES__MSG__DETAIL__TRAJ_COMP__STRUCT_HPP_

#include <algorithm>
#include <array>
#include <cstdint>
#include <memory>
#include <string>
#include <vector>

#include "rosidl_runtime_cpp/bounded_vector.hpp"
#include "rosidl_runtime_cpp/message_initialization.hpp"


// Include directives for member types
// Member 'traj_segment'
#include "g1_interfaces/msg/detail/traj_segment__struct.hpp"

#ifndef _WIN32
# define DEPRECATED__g1_interfaces__msg__TrajComp __attribute__((deprecated))
#else
# define DEPRECATED__g1_interfaces__msg__TrajComp __declspec(deprecated)
#endif

namespace g1_interfaces
{

namespace msg
{

// message struct
template<class ContainerAllocator>
struct TrajComp_
{
  using Type = TrajComp_<ContainerAllocator>;

  explicit TrajComp_(rosidl_runtime_cpp::MessageInitialization _init = rosidl_runtime_cpp::MessageInitialization::ALL)
  : traj_segment(_init)
  {
    if (rosidl_runtime_cpp::MessageInitialization::ALL == _init ||
      rosidl_runtime_cpp::MessageInitialization::ZERO == _init)
    {
      this->traj_planner = "";
      this->plan_time = 0.0;
      this->traj_distance = 0.0;
      this->traj_duration = 0.0;
      this->max_velocity = 0.0;
      this->avg_velocity = 0.0;
      this->max_acceleration = 0.0;
      this->avg_acceleration = 0.0;
      this->num_points = 0l;
      this->planning_stage = "";
      this->segment_name = "";
      this->is_stored = false;
    }
  }

  explicit TrajComp_(const ContainerAllocator & _alloc, rosidl_runtime_cpp::MessageInitialization _init = rosidl_runtime_cpp::MessageInitialization::ALL)
  : traj_planner(_alloc),
    planning_stage(_alloc),
    segment_name(_alloc),
    traj_segment(_alloc, _init)
  {
    if (rosidl_runtime_cpp::MessageInitialization::ALL == _init ||
      rosidl_runtime_cpp::MessageInitialization::ZERO == _init)
    {
      this->traj_planner = "";
      this->plan_time = 0.0;
      this->traj_distance = 0.0;
      this->traj_duration = 0.0;
      this->max_velocity = 0.0;
      this->avg_velocity = 0.0;
      this->max_acceleration = 0.0;
      this->avg_acceleration = 0.0;
      this->num_points = 0l;
      this->planning_stage = "";
      this->segment_name = "";
      this->is_stored = false;
    }
  }

  // field types and members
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
  using _planning_stage_type =
    std::basic_string<char, std::char_traits<char>, typename std::allocator_traits<ContainerAllocator>::template rebind_alloc<char>>;
  _planning_stage_type planning_stage;
  using _segment_name_type =
    std::basic_string<char, std::char_traits<char>, typename std::allocator_traits<ContainerAllocator>::template rebind_alloc<char>>;
  _segment_name_type segment_name;
  using _is_stored_type =
    bool;
  _is_stored_type is_stored;
  using _traj_segment_type =
    g1_interfaces::msg::TrajSegment_<ContainerAllocator>;
  _traj_segment_type traj_segment;

  // setters for named parameter idiom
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
  Type & set__planning_stage(
    const std::basic_string<char, std::char_traits<char>, typename std::allocator_traits<ContainerAllocator>::template rebind_alloc<char>> & _arg)
  {
    this->planning_stage = _arg;
    return *this;
  }
  Type & set__segment_name(
    const std::basic_string<char, std::char_traits<char>, typename std::allocator_traits<ContainerAllocator>::template rebind_alloc<char>> & _arg)
  {
    this->segment_name = _arg;
    return *this;
  }
  Type & set__is_stored(
    const bool & _arg)
  {
    this->is_stored = _arg;
    return *this;
  }
  Type & set__traj_segment(
    const g1_interfaces::msg::TrajSegment_<ContainerAllocator> & _arg)
  {
    this->traj_segment = _arg;
    return *this;
  }

  // constant declarations

  // pointer types
  using RawPtr =
    g1_interfaces::msg::TrajComp_<ContainerAllocator> *;
  using ConstRawPtr =
    const g1_interfaces::msg::TrajComp_<ContainerAllocator> *;
  using SharedPtr =
    std::shared_ptr<g1_interfaces::msg::TrajComp_<ContainerAllocator>>;
  using ConstSharedPtr =
    std::shared_ptr<g1_interfaces::msg::TrajComp_<ContainerAllocator> const>;

  template<typename Deleter = std::default_delete<
      g1_interfaces::msg::TrajComp_<ContainerAllocator>>>
  using UniquePtrWithDeleter =
    std::unique_ptr<g1_interfaces::msg::TrajComp_<ContainerAllocator>, Deleter>;

  using UniquePtr = UniquePtrWithDeleter<>;

  template<typename Deleter = std::default_delete<
      g1_interfaces::msg::TrajComp_<ContainerAllocator>>>
  using ConstUniquePtrWithDeleter =
    std::unique_ptr<g1_interfaces::msg::TrajComp_<ContainerAllocator> const, Deleter>;
  using ConstUniquePtr = ConstUniquePtrWithDeleter<>;

  using WeakPtr =
    std::weak_ptr<g1_interfaces::msg::TrajComp_<ContainerAllocator>>;
  using ConstWeakPtr =
    std::weak_ptr<g1_interfaces::msg::TrajComp_<ContainerAllocator> const>;

  // pointer types similar to ROS 1, use SharedPtr / ConstSharedPtr instead
  // NOTE: Can't use 'using' here because GNU C++ can't parse attributes properly
  typedef DEPRECATED__g1_interfaces__msg__TrajComp
    std::shared_ptr<g1_interfaces::msg::TrajComp_<ContainerAllocator>>
    Ptr;
  typedef DEPRECATED__g1_interfaces__msg__TrajComp
    std::shared_ptr<g1_interfaces::msg::TrajComp_<ContainerAllocator> const>
    ConstPtr;

  // comparison operators
  bool operator==(const TrajComp_ & other) const
  {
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
    if (this->planning_stage != other.planning_stage) {
      return false;
    }
    if (this->segment_name != other.segment_name) {
      return false;
    }
    if (this->is_stored != other.is_stored) {
      return false;
    }
    if (this->traj_segment != other.traj_segment) {
      return false;
    }
    return true;
  }
  bool operator!=(const TrajComp_ & other) const
  {
    return !this->operator==(other);
  }
};  // struct TrajComp_

// alias to use template instance with default allocator
using TrajComp =
  g1_interfaces::msg::TrajComp_<std::allocator<void>>;

// constant definitions

}  // namespace msg

}  // namespace g1_interfaces

#endif  // G1_INTERFACES__MSG__DETAIL__TRAJ_COMP__STRUCT_HPP_
