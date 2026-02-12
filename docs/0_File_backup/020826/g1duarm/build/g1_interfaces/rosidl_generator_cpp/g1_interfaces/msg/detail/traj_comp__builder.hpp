// generated from rosidl_generator_cpp/resource/idl__builder.hpp.em
// with input from g1_interfaces:msg/TrajComp.idl
// generated code does not contain a copyright notice

#ifndef G1_INTERFACES__MSG__DETAIL__TRAJ_COMP__BUILDER_HPP_
#define G1_INTERFACES__MSG__DETAIL__TRAJ_COMP__BUILDER_HPP_

#include <algorithm>
#include <utility>

#include "g1_interfaces/msg/detail/traj_comp__struct.hpp"
#include "rosidl_runtime_cpp/message_initialization.hpp"


namespace g1_interfaces
{

namespace msg
{

namespace builder
{

class Init_TrajComp_traj_segment
{
public:
  explicit Init_TrajComp_traj_segment(::g1_interfaces::msg::TrajComp & msg)
  : msg_(msg)
  {}
  ::g1_interfaces::msg::TrajComp traj_segment(::g1_interfaces::msg::TrajComp::_traj_segment_type arg)
  {
    msg_.traj_segment = std::move(arg);
    return std::move(msg_);
  }

private:
  ::g1_interfaces::msg::TrajComp msg_;
};

class Init_TrajComp_is_stored
{
public:
  explicit Init_TrajComp_is_stored(::g1_interfaces::msg::TrajComp & msg)
  : msg_(msg)
  {}
  Init_TrajComp_traj_segment is_stored(::g1_interfaces::msg::TrajComp::_is_stored_type arg)
  {
    msg_.is_stored = std::move(arg);
    return Init_TrajComp_traj_segment(msg_);
  }

private:
  ::g1_interfaces::msg::TrajComp msg_;
};

class Init_TrajComp_segment_name
{
public:
  explicit Init_TrajComp_segment_name(::g1_interfaces::msg::TrajComp & msg)
  : msg_(msg)
  {}
  Init_TrajComp_is_stored segment_name(::g1_interfaces::msg::TrajComp::_segment_name_type arg)
  {
    msg_.segment_name = std::move(arg);
    return Init_TrajComp_is_stored(msg_);
  }

private:
  ::g1_interfaces::msg::TrajComp msg_;
};

class Init_TrajComp_planning_stage
{
public:
  explicit Init_TrajComp_planning_stage(::g1_interfaces::msg::TrajComp & msg)
  : msg_(msg)
  {}
  Init_TrajComp_segment_name planning_stage(::g1_interfaces::msg::TrajComp::_planning_stage_type arg)
  {
    msg_.planning_stage = std::move(arg);
    return Init_TrajComp_segment_name(msg_);
  }

private:
  ::g1_interfaces::msg::TrajComp msg_;
};

class Init_TrajComp_num_points
{
public:
  explicit Init_TrajComp_num_points(::g1_interfaces::msg::TrajComp & msg)
  : msg_(msg)
  {}
  Init_TrajComp_planning_stage num_points(::g1_interfaces::msg::TrajComp::_num_points_type arg)
  {
    msg_.num_points = std::move(arg);
    return Init_TrajComp_planning_stage(msg_);
  }

private:
  ::g1_interfaces::msg::TrajComp msg_;
};

class Init_TrajComp_avg_acceleration
{
public:
  explicit Init_TrajComp_avg_acceleration(::g1_interfaces::msg::TrajComp & msg)
  : msg_(msg)
  {}
  Init_TrajComp_num_points avg_acceleration(::g1_interfaces::msg::TrajComp::_avg_acceleration_type arg)
  {
    msg_.avg_acceleration = std::move(arg);
    return Init_TrajComp_num_points(msg_);
  }

private:
  ::g1_interfaces::msg::TrajComp msg_;
};

class Init_TrajComp_max_acceleration
{
public:
  explicit Init_TrajComp_max_acceleration(::g1_interfaces::msg::TrajComp & msg)
  : msg_(msg)
  {}
  Init_TrajComp_avg_acceleration max_acceleration(::g1_interfaces::msg::TrajComp::_max_acceleration_type arg)
  {
    msg_.max_acceleration = std::move(arg);
    return Init_TrajComp_avg_acceleration(msg_);
  }

private:
  ::g1_interfaces::msg::TrajComp msg_;
};

class Init_TrajComp_avg_velocity
{
public:
  explicit Init_TrajComp_avg_velocity(::g1_interfaces::msg::TrajComp & msg)
  : msg_(msg)
  {}
  Init_TrajComp_max_acceleration avg_velocity(::g1_interfaces::msg::TrajComp::_avg_velocity_type arg)
  {
    msg_.avg_velocity = std::move(arg);
    return Init_TrajComp_max_acceleration(msg_);
  }

private:
  ::g1_interfaces::msg::TrajComp msg_;
};

class Init_TrajComp_max_velocity
{
public:
  explicit Init_TrajComp_max_velocity(::g1_interfaces::msg::TrajComp & msg)
  : msg_(msg)
  {}
  Init_TrajComp_avg_velocity max_velocity(::g1_interfaces::msg::TrajComp::_max_velocity_type arg)
  {
    msg_.max_velocity = std::move(arg);
    return Init_TrajComp_avg_velocity(msg_);
  }

private:
  ::g1_interfaces::msg::TrajComp msg_;
};

class Init_TrajComp_traj_duration
{
public:
  explicit Init_TrajComp_traj_duration(::g1_interfaces::msg::TrajComp & msg)
  : msg_(msg)
  {}
  Init_TrajComp_max_velocity traj_duration(::g1_interfaces::msg::TrajComp::_traj_duration_type arg)
  {
    msg_.traj_duration = std::move(arg);
    return Init_TrajComp_max_velocity(msg_);
  }

private:
  ::g1_interfaces::msg::TrajComp msg_;
};

class Init_TrajComp_traj_distance
{
public:
  explicit Init_TrajComp_traj_distance(::g1_interfaces::msg::TrajComp & msg)
  : msg_(msg)
  {}
  Init_TrajComp_traj_duration traj_distance(::g1_interfaces::msg::TrajComp::_traj_distance_type arg)
  {
    msg_.traj_distance = std::move(arg);
    return Init_TrajComp_traj_duration(msg_);
  }

private:
  ::g1_interfaces::msg::TrajComp msg_;
};

class Init_TrajComp_plan_time
{
public:
  explicit Init_TrajComp_plan_time(::g1_interfaces::msg::TrajComp & msg)
  : msg_(msg)
  {}
  Init_TrajComp_traj_distance plan_time(::g1_interfaces::msg::TrajComp::_plan_time_type arg)
  {
    msg_.plan_time = std::move(arg);
    return Init_TrajComp_traj_distance(msg_);
  }

private:
  ::g1_interfaces::msg::TrajComp msg_;
};

class Init_TrajComp_traj_planner
{
public:
  Init_TrajComp_traj_planner()
  : msg_(::rosidl_runtime_cpp::MessageInitialization::SKIP)
  {}
  Init_TrajComp_plan_time traj_planner(::g1_interfaces::msg::TrajComp::_traj_planner_type arg)
  {
    msg_.traj_planner = std::move(arg);
    return Init_TrajComp_plan_time(msg_);
  }

private:
  ::g1_interfaces::msg::TrajComp msg_;
};

}  // namespace builder

}  // namespace msg

template<typename MessageType>
auto build();

template<>
inline
auto build<::g1_interfaces::msg::TrajComp>()
{
  return g1_interfaces::msg::builder::Init_TrajComp_traj_planner();
}

}  // namespace g1_interfaces

#endif  // G1_INTERFACES__MSG__DETAIL__TRAJ_COMP__BUILDER_HPP_
