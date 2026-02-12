// generated from rosidl_generator_cpp/resource/idl__builder.hpp.em
// with input from g1_interfaces:msg/TaskStatus.idl
// generated code does not contain a copyright notice

#ifndef G1_INTERFACES__MSG__DETAIL__TASK_STATUS__BUILDER_HPP_
#define G1_INTERFACES__MSG__DETAIL__TASK_STATUS__BUILDER_HPP_

#include <algorithm>
#include <utility>

#include "g1_interfaces/msg/detail/task_status__struct.hpp"
#include "rosidl_runtime_cpp/message_initialization.hpp"


namespace g1_interfaces
{

namespace msg
{

namespace builder
{

class Init_TaskStatus_status_msg
{
public:
  explicit Init_TaskStatus_status_msg(::g1_interfaces::msg::TaskStatus & msg)
  : msg_(msg)
  {}
  ::g1_interfaces::msg::TaskStatus status_msg(::g1_interfaces::msg::TaskStatus::_status_msg_type arg)
  {
    msg_.status_msg = std::move(arg);
    return std::move(msg_);
  }

private:
  ::g1_interfaces::msg::TaskStatus msg_;
};

class Init_TaskStatus_objects_total
{
public:
  explicit Init_TaskStatus_objects_total(::g1_interfaces::msg::TaskStatus & msg)
  : msg_(msg)
  {}
  Init_TaskStatus_status_msg objects_total(::g1_interfaces::msg::TaskStatus::_objects_total_type arg)
  {
    msg_.objects_total = std::move(arg);
    return Init_TaskStatus_status_msg(msg_);
  }

private:
  ::g1_interfaces::msg::TaskStatus msg_;
};

class Init_TaskStatus_object_completed
{
public:
  explicit Init_TaskStatus_object_completed(::g1_interfaces::msg::TaskStatus & msg)
  : msg_(msg)
  {}
  Init_TaskStatus_objects_total object_completed(::g1_interfaces::msg::TaskStatus::_object_completed_type arg)
  {
    msg_.object_completed = std::move(arg);
    return Init_TaskStatus_objects_total(msg_);
  }

private:
  ::g1_interfaces::msg::TaskStatus msg_;
};

class Init_TaskStatus_process_time
{
public:
  Init_TaskStatus_process_time()
  : msg_(::rosidl_runtime_cpp::MessageInitialization::SKIP)
  {}
  Init_TaskStatus_object_completed process_time(::g1_interfaces::msg::TaskStatus::_process_time_type arg)
  {
    msg_.process_time = std::move(arg);
    return Init_TaskStatus_object_completed(msg_);
  }

private:
  ::g1_interfaces::msg::TaskStatus msg_;
};

}  // namespace builder

}  // namespace msg

template<typename MessageType>
auto build();

template<>
inline
auto build<::g1_interfaces::msg::TaskStatus>()
{
  return g1_interfaces::msg::builder::Init_TaskStatus_process_time();
}

}  // namespace g1_interfaces

#endif  // G1_INTERFACES__MSG__DETAIL__TASK_STATUS__BUILDER_HPP_
