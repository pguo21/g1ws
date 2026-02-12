// generated from rosidl_generator_cpp/resource/idl__builder.hpp.em
// with input from g1_interfaces:action/StrategyTask.idl
// generated code does not contain a copyright notice

#ifndef G1_INTERFACES__ACTION__DETAIL__STRATEGY_TASK__BUILDER_HPP_
#define G1_INTERFACES__ACTION__DETAIL__STRATEGY_TASK__BUILDER_HPP_

#include <algorithm>
#include <utility>

#include "g1_interfaces/action/detail/strategy_task__struct.hpp"
#include "rosidl_runtime_cpp/message_initialization.hpp"


namespace g1_interfaces
{

namespace action
{

namespace builder
{

class Init_StrategyTask_Goal_place_targets
{
public:
  explicit Init_StrategyTask_Goal_place_targets(::g1_interfaces::action::StrategyTask_Goal & msg)
  : msg_(msg)
  {}
  ::g1_interfaces::action::StrategyTask_Goal place_targets(::g1_interfaces::action::StrategyTask_Goal::_place_targets_type arg)
  {
    msg_.place_targets = std::move(arg);
    return std::move(msg_);
  }

private:
  ::g1_interfaces::action::StrategyTask_Goal msg_;
};

class Init_StrategyTask_Goal_grasp_targets
{
public:
  explicit Init_StrategyTask_Goal_grasp_targets(::g1_interfaces::action::StrategyTask_Goal & msg)
  : msg_(msg)
  {}
  Init_StrategyTask_Goal_place_targets grasp_targets(::g1_interfaces::action::StrategyTask_Goal::_grasp_targets_type arg)
  {
    msg_.grasp_targets = std::move(arg);
    return Init_StrategyTask_Goal_place_targets(msg_);
  }

private:
  ::g1_interfaces::action::StrategyTask_Goal msg_;
};

class Init_StrategyTask_Goal_arm_num
{
public:
  explicit Init_StrategyTask_Goal_arm_num(::g1_interfaces::action::StrategyTask_Goal & msg)
  : msg_(msg)
  {}
  Init_StrategyTask_Goal_grasp_targets arm_num(::g1_interfaces::action::StrategyTask_Goal::_arm_num_type arg)
  {
    msg_.arm_num = std::move(arg);
    return Init_StrategyTask_Goal_grasp_targets(msg_);
  }

private:
  ::g1_interfaces::action::StrategyTask_Goal msg_;
};

class Init_StrategyTask_Goal_task_type
{
public:
  explicit Init_StrategyTask_Goal_task_type(::g1_interfaces::action::StrategyTask_Goal & msg)
  : msg_(msg)
  {}
  Init_StrategyTask_Goal_arm_num task_type(::g1_interfaces::action::StrategyTask_Goal::_task_type_type arg)
  {
    msg_.task_type = std::move(arg);
    return Init_StrategyTask_Goal_arm_num(msg_);
  }

private:
  ::g1_interfaces::action::StrategyTask_Goal msg_;
};

class Init_StrategyTask_Goal_scene_id
{
public:
  explicit Init_StrategyTask_Goal_scene_id(::g1_interfaces::action::StrategyTask_Goal & msg)
  : msg_(msg)
  {}
  Init_StrategyTask_Goal_task_type scene_id(::g1_interfaces::action::StrategyTask_Goal::_scene_id_type arg)
  {
    msg_.scene_id = std::move(arg);
    return Init_StrategyTask_Goal_task_type(msg_);
  }

private:
  ::g1_interfaces::action::StrategyTask_Goal msg_;
};

class Init_StrategyTask_Goal_header
{
public:
  Init_StrategyTask_Goal_header()
  : msg_(::rosidl_runtime_cpp::MessageInitialization::SKIP)
  {}
  Init_StrategyTask_Goal_scene_id header(::g1_interfaces::action::StrategyTask_Goal::_header_type arg)
  {
    msg_.header = std::move(arg);
    return Init_StrategyTask_Goal_scene_id(msg_);
  }

private:
  ::g1_interfaces::action::StrategyTask_Goal msg_;
};

}  // namespace builder

}  // namespace action

template<typename MessageType>
auto build();

template<>
inline
auto build<::g1_interfaces::action::StrategyTask_Goal>()
{
  return g1_interfaces::action::builder::Init_StrategyTask_Goal_header();
}

}  // namespace g1_interfaces


namespace g1_interfaces
{

namespace action
{

namespace builder
{

class Init_StrategyTask_Result_task_status
{
public:
  explicit Init_StrategyTask_Result_task_status(::g1_interfaces::action::StrategyTask_Result & msg)
  : msg_(msg)
  {}
  ::g1_interfaces::action::StrategyTask_Result task_status(::g1_interfaces::action::StrategyTask_Result::_task_status_type arg)
  {
    msg_.task_status = std::move(arg);
    return std::move(msg_);
  }

private:
  ::g1_interfaces::action::StrategyTask_Result msg_;
};

class Init_StrategyTask_Result_task_module
{
public:
  explicit Init_StrategyTask_Result_task_module(::g1_interfaces::action::StrategyTask_Result & msg)
  : msg_(msg)
  {}
  Init_StrategyTask_Result_task_status task_module(::g1_interfaces::action::StrategyTask_Result::_task_module_type arg)
  {
    msg_.task_module = std::move(arg);
    return Init_StrategyTask_Result_task_status(msg_);
  }

private:
  ::g1_interfaces::action::StrategyTask_Result msg_;
};

class Init_StrategyTask_Result_action_comp
{
public:
  explicit Init_StrategyTask_Result_action_comp(::g1_interfaces::action::StrategyTask_Result & msg)
  : msg_(msg)
  {}
  Init_StrategyTask_Result_task_module action_comp(::g1_interfaces::action::StrategyTask_Result::_action_comp_type arg)
  {
    msg_.action_comp = std::move(arg);
    return Init_StrategyTask_Result_task_module(msg_);
  }

private:
  ::g1_interfaces::action::StrategyTask_Result msg_;
};

class Init_StrategyTask_Result_action_info
{
public:
  explicit Init_StrategyTask_Result_action_info(::g1_interfaces::action::StrategyTask_Result & msg)
  : msg_(msg)
  {}
  Init_StrategyTask_Result_action_comp action_info(::g1_interfaces::action::StrategyTask_Result::_action_info_type arg)
  {
    msg_.action_info = std::move(arg);
    return Init_StrategyTask_Result_action_comp(msg_);
  }

private:
  ::g1_interfaces::action::StrategyTask_Result msg_;
};

class Init_StrategyTask_Result_header
{
public:
  Init_StrategyTask_Result_header()
  : msg_(::rosidl_runtime_cpp::MessageInitialization::SKIP)
  {}
  Init_StrategyTask_Result_action_info header(::g1_interfaces::action::StrategyTask_Result::_header_type arg)
  {
    msg_.header = std::move(arg);
    return Init_StrategyTask_Result_action_info(msg_);
  }

private:
  ::g1_interfaces::action::StrategyTask_Result msg_;
};

}  // namespace builder

}  // namespace action

template<typename MessageType>
auto build();

template<>
inline
auto build<::g1_interfaces::action::StrategyTask_Result>()
{
  return g1_interfaces::action::builder::Init_StrategyTask_Result_header();
}

}  // namespace g1_interfaces


namespace g1_interfaces
{

namespace action
{

namespace builder
{

class Init_StrategyTask_Feedback_task_status
{
public:
  explicit Init_StrategyTask_Feedback_task_status(::g1_interfaces::action::StrategyTask_Feedback & msg)
  : msg_(msg)
  {}
  ::g1_interfaces::action::StrategyTask_Feedback task_status(::g1_interfaces::action::StrategyTask_Feedback::_task_status_type arg)
  {
    msg_.task_status = std::move(arg);
    return std::move(msg_);
  }

private:
  ::g1_interfaces::action::StrategyTask_Feedback msg_;
};

class Init_StrategyTask_Feedback_task_module
{
public:
  explicit Init_StrategyTask_Feedback_task_module(::g1_interfaces::action::StrategyTask_Feedback & msg)
  : msg_(msg)
  {}
  Init_StrategyTask_Feedback_task_status task_module(::g1_interfaces::action::StrategyTask_Feedback::_task_module_type arg)
  {
    msg_.task_module = std::move(arg);
    return Init_StrategyTask_Feedback_task_status(msg_);
  }

private:
  ::g1_interfaces::action::StrategyTask_Feedback msg_;
};

class Init_StrategyTask_Feedback_action_comp
{
public:
  explicit Init_StrategyTask_Feedback_action_comp(::g1_interfaces::action::StrategyTask_Feedback & msg)
  : msg_(msg)
  {}
  Init_StrategyTask_Feedback_task_module action_comp(::g1_interfaces::action::StrategyTask_Feedback::_action_comp_type arg)
  {
    msg_.action_comp = std::move(arg);
    return Init_StrategyTask_Feedback_task_module(msg_);
  }

private:
  ::g1_interfaces::action::StrategyTask_Feedback msg_;
};

class Init_StrategyTask_Feedback_action_info
{
public:
  explicit Init_StrategyTask_Feedback_action_info(::g1_interfaces::action::StrategyTask_Feedback & msg)
  : msg_(msg)
  {}
  Init_StrategyTask_Feedback_action_comp action_info(::g1_interfaces::action::StrategyTask_Feedback::_action_info_type arg)
  {
    msg_.action_info = std::move(arg);
    return Init_StrategyTask_Feedback_action_comp(msg_);
  }

private:
  ::g1_interfaces::action::StrategyTask_Feedback msg_;
};

class Init_StrategyTask_Feedback_header
{
public:
  Init_StrategyTask_Feedback_header()
  : msg_(::rosidl_runtime_cpp::MessageInitialization::SKIP)
  {}
  Init_StrategyTask_Feedback_action_info header(::g1_interfaces::action::StrategyTask_Feedback::_header_type arg)
  {
    msg_.header = std::move(arg);
    return Init_StrategyTask_Feedback_action_info(msg_);
  }

private:
  ::g1_interfaces::action::StrategyTask_Feedback msg_;
};

}  // namespace builder

}  // namespace action

template<typename MessageType>
auto build();

template<>
inline
auto build<::g1_interfaces::action::StrategyTask_Feedback>()
{
  return g1_interfaces::action::builder::Init_StrategyTask_Feedback_header();
}

}  // namespace g1_interfaces


namespace g1_interfaces
{

namespace action
{

namespace builder
{

class Init_StrategyTask_SendGoal_Request_goal
{
public:
  explicit Init_StrategyTask_SendGoal_Request_goal(::g1_interfaces::action::StrategyTask_SendGoal_Request & msg)
  : msg_(msg)
  {}
  ::g1_interfaces::action::StrategyTask_SendGoal_Request goal(::g1_interfaces::action::StrategyTask_SendGoal_Request::_goal_type arg)
  {
    msg_.goal = std::move(arg);
    return std::move(msg_);
  }

private:
  ::g1_interfaces::action::StrategyTask_SendGoal_Request msg_;
};

class Init_StrategyTask_SendGoal_Request_goal_id
{
public:
  Init_StrategyTask_SendGoal_Request_goal_id()
  : msg_(::rosidl_runtime_cpp::MessageInitialization::SKIP)
  {}
  Init_StrategyTask_SendGoal_Request_goal goal_id(::g1_interfaces::action::StrategyTask_SendGoal_Request::_goal_id_type arg)
  {
    msg_.goal_id = std::move(arg);
    return Init_StrategyTask_SendGoal_Request_goal(msg_);
  }

private:
  ::g1_interfaces::action::StrategyTask_SendGoal_Request msg_;
};

}  // namespace builder

}  // namespace action

template<typename MessageType>
auto build();

template<>
inline
auto build<::g1_interfaces::action::StrategyTask_SendGoal_Request>()
{
  return g1_interfaces::action::builder::Init_StrategyTask_SendGoal_Request_goal_id();
}

}  // namespace g1_interfaces


namespace g1_interfaces
{

namespace action
{

namespace builder
{

class Init_StrategyTask_SendGoal_Response_stamp
{
public:
  explicit Init_StrategyTask_SendGoal_Response_stamp(::g1_interfaces::action::StrategyTask_SendGoal_Response & msg)
  : msg_(msg)
  {}
  ::g1_interfaces::action::StrategyTask_SendGoal_Response stamp(::g1_interfaces::action::StrategyTask_SendGoal_Response::_stamp_type arg)
  {
    msg_.stamp = std::move(arg);
    return std::move(msg_);
  }

private:
  ::g1_interfaces::action::StrategyTask_SendGoal_Response msg_;
};

class Init_StrategyTask_SendGoal_Response_accepted
{
public:
  Init_StrategyTask_SendGoal_Response_accepted()
  : msg_(::rosidl_runtime_cpp::MessageInitialization::SKIP)
  {}
  Init_StrategyTask_SendGoal_Response_stamp accepted(::g1_interfaces::action::StrategyTask_SendGoal_Response::_accepted_type arg)
  {
    msg_.accepted = std::move(arg);
    return Init_StrategyTask_SendGoal_Response_stamp(msg_);
  }

private:
  ::g1_interfaces::action::StrategyTask_SendGoal_Response msg_;
};

}  // namespace builder

}  // namespace action

template<typename MessageType>
auto build();

template<>
inline
auto build<::g1_interfaces::action::StrategyTask_SendGoal_Response>()
{
  return g1_interfaces::action::builder::Init_StrategyTask_SendGoal_Response_accepted();
}

}  // namespace g1_interfaces


namespace g1_interfaces
{

namespace action
{

namespace builder
{

class Init_StrategyTask_GetResult_Request_goal_id
{
public:
  Init_StrategyTask_GetResult_Request_goal_id()
  : msg_(::rosidl_runtime_cpp::MessageInitialization::SKIP)
  {}
  ::g1_interfaces::action::StrategyTask_GetResult_Request goal_id(::g1_interfaces::action::StrategyTask_GetResult_Request::_goal_id_type arg)
  {
    msg_.goal_id = std::move(arg);
    return std::move(msg_);
  }

private:
  ::g1_interfaces::action::StrategyTask_GetResult_Request msg_;
};

}  // namespace builder

}  // namespace action

template<typename MessageType>
auto build();

template<>
inline
auto build<::g1_interfaces::action::StrategyTask_GetResult_Request>()
{
  return g1_interfaces::action::builder::Init_StrategyTask_GetResult_Request_goal_id();
}

}  // namespace g1_interfaces


namespace g1_interfaces
{

namespace action
{

namespace builder
{

class Init_StrategyTask_GetResult_Response_result
{
public:
  explicit Init_StrategyTask_GetResult_Response_result(::g1_interfaces::action::StrategyTask_GetResult_Response & msg)
  : msg_(msg)
  {}
  ::g1_interfaces::action::StrategyTask_GetResult_Response result(::g1_interfaces::action::StrategyTask_GetResult_Response::_result_type arg)
  {
    msg_.result = std::move(arg);
    return std::move(msg_);
  }

private:
  ::g1_interfaces::action::StrategyTask_GetResult_Response msg_;
};

class Init_StrategyTask_GetResult_Response_status
{
public:
  Init_StrategyTask_GetResult_Response_status()
  : msg_(::rosidl_runtime_cpp::MessageInitialization::SKIP)
  {}
  Init_StrategyTask_GetResult_Response_result status(::g1_interfaces::action::StrategyTask_GetResult_Response::_status_type arg)
  {
    msg_.status = std::move(arg);
    return Init_StrategyTask_GetResult_Response_result(msg_);
  }

private:
  ::g1_interfaces::action::StrategyTask_GetResult_Response msg_;
};

}  // namespace builder

}  // namespace action

template<typename MessageType>
auto build();

template<>
inline
auto build<::g1_interfaces::action::StrategyTask_GetResult_Response>()
{
  return g1_interfaces::action::builder::Init_StrategyTask_GetResult_Response_status();
}

}  // namespace g1_interfaces


namespace g1_interfaces
{

namespace action
{

namespace builder
{

class Init_StrategyTask_FeedbackMessage_feedback
{
public:
  explicit Init_StrategyTask_FeedbackMessage_feedback(::g1_interfaces::action::StrategyTask_FeedbackMessage & msg)
  : msg_(msg)
  {}
  ::g1_interfaces::action::StrategyTask_FeedbackMessage feedback(::g1_interfaces::action::StrategyTask_FeedbackMessage::_feedback_type arg)
  {
    msg_.feedback = std::move(arg);
    return std::move(msg_);
  }

private:
  ::g1_interfaces::action::StrategyTask_FeedbackMessage msg_;
};

class Init_StrategyTask_FeedbackMessage_goal_id
{
public:
  Init_StrategyTask_FeedbackMessage_goal_id()
  : msg_(::rosidl_runtime_cpp::MessageInitialization::SKIP)
  {}
  Init_StrategyTask_FeedbackMessage_feedback goal_id(::g1_interfaces::action::StrategyTask_FeedbackMessage::_goal_id_type arg)
  {
    msg_.goal_id = std::move(arg);
    return Init_StrategyTask_FeedbackMessage_feedback(msg_);
  }

private:
  ::g1_interfaces::action::StrategyTask_FeedbackMessage msg_;
};

}  // namespace builder

}  // namespace action

template<typename MessageType>
auto build();

template<>
inline
auto build<::g1_interfaces::action::StrategyTask_FeedbackMessage>()
{
  return g1_interfaces::action::builder::Init_StrategyTask_FeedbackMessage_goal_id();
}

}  // namespace g1_interfaces

#endif  // G1_INTERFACES__ACTION__DETAIL__STRATEGY_TASK__BUILDER_HPP_
