// generated from rosidl_generator_cpp/resource/idl__builder.hpp.em
// with input from g1_interfaces:msg/PlanOneInfo.idl
// generated code does not contain a copyright notice

#ifndef G1_INTERFACES__MSG__DETAIL__PLAN_ONE_INFO__BUILDER_HPP_
#define G1_INTERFACES__MSG__DETAIL__PLAN_ONE_INFO__BUILDER_HPP_

#include <algorithm>
#include <utility>

#include "g1_interfaces/msg/detail/plan_one_info__struct.hpp"
#include "rosidl_runtime_cpp/message_initialization.hpp"


namespace g1_interfaces
{

namespace msg
{

namespace builder
{

class Init_PlanOneInfo_num_points
{
public:
  explicit Init_PlanOneInfo_num_points(::g1_interfaces::msg::PlanOneInfo & msg)
  : msg_(msg)
  {}
  ::g1_interfaces::msg::PlanOneInfo num_points(::g1_interfaces::msg::PlanOneInfo::_num_points_type arg)
  {
    msg_.num_points = std::move(arg);
    return std::move(msg_);
  }

private:
  ::g1_interfaces::msg::PlanOneInfo msg_;
};

class Init_PlanOneInfo_avg_acceleration
{
public:
  explicit Init_PlanOneInfo_avg_acceleration(::g1_interfaces::msg::PlanOneInfo & msg)
  : msg_(msg)
  {}
  Init_PlanOneInfo_num_points avg_acceleration(::g1_interfaces::msg::PlanOneInfo::_avg_acceleration_type arg)
  {
    msg_.avg_acceleration = std::move(arg);
    return Init_PlanOneInfo_num_points(msg_);
  }

private:
  ::g1_interfaces::msg::PlanOneInfo msg_;
};

class Init_PlanOneInfo_max_acceleration
{
public:
  explicit Init_PlanOneInfo_max_acceleration(::g1_interfaces::msg::PlanOneInfo & msg)
  : msg_(msg)
  {}
  Init_PlanOneInfo_avg_acceleration max_acceleration(::g1_interfaces::msg::PlanOneInfo::_max_acceleration_type arg)
  {
    msg_.max_acceleration = std::move(arg);
    return Init_PlanOneInfo_avg_acceleration(msg_);
  }

private:
  ::g1_interfaces::msg::PlanOneInfo msg_;
};

class Init_PlanOneInfo_avg_velocity
{
public:
  explicit Init_PlanOneInfo_avg_velocity(::g1_interfaces::msg::PlanOneInfo & msg)
  : msg_(msg)
  {}
  Init_PlanOneInfo_max_acceleration avg_velocity(::g1_interfaces::msg::PlanOneInfo::_avg_velocity_type arg)
  {
    msg_.avg_velocity = std::move(arg);
    return Init_PlanOneInfo_max_acceleration(msg_);
  }

private:
  ::g1_interfaces::msg::PlanOneInfo msg_;
};

class Init_PlanOneInfo_max_velocity
{
public:
  explicit Init_PlanOneInfo_max_velocity(::g1_interfaces::msg::PlanOneInfo & msg)
  : msg_(msg)
  {}
  Init_PlanOneInfo_avg_velocity max_velocity(::g1_interfaces::msg::PlanOneInfo::_max_velocity_type arg)
  {
    msg_.max_velocity = std::move(arg);
    return Init_PlanOneInfo_avg_velocity(msg_);
  }

private:
  ::g1_interfaces::msg::PlanOneInfo msg_;
};

class Init_PlanOneInfo_traj_duration
{
public:
  explicit Init_PlanOneInfo_traj_duration(::g1_interfaces::msg::PlanOneInfo & msg)
  : msg_(msg)
  {}
  Init_PlanOneInfo_max_velocity traj_duration(::g1_interfaces::msg::PlanOneInfo::_traj_duration_type arg)
  {
    msg_.traj_duration = std::move(arg);
    return Init_PlanOneInfo_max_velocity(msg_);
  }

private:
  ::g1_interfaces::msg::PlanOneInfo msg_;
};

class Init_PlanOneInfo_traj_distance
{
public:
  explicit Init_PlanOneInfo_traj_distance(::g1_interfaces::msg::PlanOneInfo & msg)
  : msg_(msg)
  {}
  Init_PlanOneInfo_traj_duration traj_distance(::g1_interfaces::msg::PlanOneInfo::_traj_distance_type arg)
  {
    msg_.traj_distance = std::move(arg);
    return Init_PlanOneInfo_traj_duration(msg_);
  }

private:
  ::g1_interfaces::msg::PlanOneInfo msg_;
};

class Init_PlanOneInfo_plan_time
{
public:
  explicit Init_PlanOneInfo_plan_time(::g1_interfaces::msg::PlanOneInfo & msg)
  : msg_(msg)
  {}
  Init_PlanOneInfo_traj_distance plan_time(::g1_interfaces::msg::PlanOneInfo::_plan_time_type arg)
  {
    msg_.plan_time = std::move(arg);
    return Init_PlanOneInfo_traj_distance(msg_);
  }

private:
  ::g1_interfaces::msg::PlanOneInfo msg_;
};

class Init_PlanOneInfo_traj_planner
{
public:
  explicit Init_PlanOneInfo_traj_planner(::g1_interfaces::msg::PlanOneInfo & msg)
  : msg_(msg)
  {}
  Init_PlanOneInfo_plan_time traj_planner(::g1_interfaces::msg::PlanOneInfo::_traj_planner_type arg)
  {
    msg_.traj_planner = std::move(arg);
    return Init_PlanOneInfo_plan_time(msg_);
  }

private:
  ::g1_interfaces::msg::PlanOneInfo msg_;
};

class Init_PlanOneInfo_traj_id
{
public:
  explicit Init_PlanOneInfo_traj_id(::g1_interfaces::msg::PlanOneInfo & msg)
  : msg_(msg)
  {}
  Init_PlanOneInfo_traj_planner traj_id(::g1_interfaces::msg::PlanOneInfo::_traj_id_type arg)
  {
    msg_.traj_id = std::move(arg);
    return Init_PlanOneInfo_traj_planner(msg_);
  }

private:
  ::g1_interfaces::msg::PlanOneInfo msg_;
};

class Init_PlanOneInfo_action_comp
{
public:
  explicit Init_PlanOneInfo_action_comp(::g1_interfaces::msg::PlanOneInfo & msg)
  : msg_(msg)
  {}
  Init_PlanOneInfo_traj_id action_comp(::g1_interfaces::msg::PlanOneInfo::_action_comp_type arg)
  {
    msg_.action_comp = std::move(arg);
    return Init_PlanOneInfo_traj_id(msg_);
  }

private:
  ::g1_interfaces::msg::PlanOneInfo msg_;
};

class Init_PlanOneInfo_action_info
{
public:
  explicit Init_PlanOneInfo_action_info(::g1_interfaces::msg::PlanOneInfo & msg)
  : msg_(msg)
  {}
  Init_PlanOneInfo_action_comp action_info(::g1_interfaces::msg::PlanOneInfo::_action_info_type arg)
  {
    msg_.action_info = std::move(arg);
    return Init_PlanOneInfo_action_comp(msg_);
  }

private:
  ::g1_interfaces::msg::PlanOneInfo msg_;
};

class Init_PlanOneInfo_object_info
{
public:
  Init_PlanOneInfo_object_info()
  : msg_(::rosidl_runtime_cpp::MessageInitialization::SKIP)
  {}
  Init_PlanOneInfo_action_info object_info(::g1_interfaces::msg::PlanOneInfo::_object_info_type arg)
  {
    msg_.object_info = std::move(arg);
    return Init_PlanOneInfo_action_info(msg_);
  }

private:
  ::g1_interfaces::msg::PlanOneInfo msg_;
};

}  // namespace builder

}  // namespace msg

template<typename MessageType>
auto build();

template<>
inline
auto build<::g1_interfaces::msg::PlanOneInfo>()
{
  return g1_interfaces::msg::builder::Init_PlanOneInfo_object_info();
}

}  // namespace g1_interfaces

#endif  // G1_INTERFACES__MSG__DETAIL__PLAN_ONE_INFO__BUILDER_HPP_
