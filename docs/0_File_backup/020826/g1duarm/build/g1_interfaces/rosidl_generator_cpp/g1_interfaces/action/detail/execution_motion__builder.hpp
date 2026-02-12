// generated from rosidl_generator_cpp/resource/idl__builder.hpp.em
// with input from g1_interfaces:action/ExecutionMotion.idl
// generated code does not contain a copyright notice

#ifndef G1_INTERFACES__ACTION__DETAIL__EXECUTION_MOTION__BUILDER_HPP_
#define G1_INTERFACES__ACTION__DETAIL__EXECUTION_MOTION__BUILDER_HPP_

#include <algorithm>
#include <utility>

#include "g1_interfaces/action/detail/execution_motion__struct.hpp"
#include "rosidl_runtime_cpp/message_initialization.hpp"


namespace g1_interfaces
{

namespace action
{

namespace builder
{

class Init_ExecutionMotion_Goal_plan_info_b
{
public:
  explicit Init_ExecutionMotion_Goal_plan_info_b(::g1_interfaces::action::ExecutionMotion_Goal & msg)
  : msg_(msg)
  {}
  ::g1_interfaces::action::ExecutionMotion_Goal plan_info_b(::g1_interfaces::action::ExecutionMotion_Goal::_plan_info_b_type arg)
  {
    msg_.plan_info_b = std::move(arg);
    return std::move(msg_);
  }

private:
  ::g1_interfaces::action::ExecutionMotion_Goal msg_;
};

class Init_ExecutionMotion_Goal_header_b
{
public:
  explicit Init_ExecutionMotion_Goal_header_b(::g1_interfaces::action::ExecutionMotion_Goal & msg)
  : msg_(msg)
  {}
  Init_ExecutionMotion_Goal_plan_info_b header_b(::g1_interfaces::action::ExecutionMotion_Goal::_header_b_type arg)
  {
    msg_.header_b = std::move(arg);
    return Init_ExecutionMotion_Goal_plan_info_b(msg_);
  }

private:
  ::g1_interfaces::action::ExecutionMotion_Goal msg_;
};

class Init_ExecutionMotion_Goal_plan_info_a
{
public:
  explicit Init_ExecutionMotion_Goal_plan_info_a(::g1_interfaces::action::ExecutionMotion_Goal & msg)
  : msg_(msg)
  {}
  Init_ExecutionMotion_Goal_header_b plan_info_a(::g1_interfaces::action::ExecutionMotion_Goal::_plan_info_a_type arg)
  {
    msg_.plan_info_a = std::move(arg);
    return Init_ExecutionMotion_Goal_header_b(msg_);
  }

private:
  ::g1_interfaces::action::ExecutionMotion_Goal msg_;
};

class Init_ExecutionMotion_Goal_header_a
{
public:
  explicit Init_ExecutionMotion_Goal_header_a(::g1_interfaces::action::ExecutionMotion_Goal & msg)
  : msg_(msg)
  {}
  Init_ExecutionMotion_Goal_plan_info_a header_a(::g1_interfaces::action::ExecutionMotion_Goal::_header_a_type arg)
  {
    msg_.header_a = std::move(arg);
    return Init_ExecutionMotion_Goal_plan_info_a(msg_);
  }

private:
  ::g1_interfaces::action::ExecutionMotion_Goal msg_;
};

class Init_ExecutionMotion_Goal_arm_num
{
public:
  Init_ExecutionMotion_Goal_arm_num()
  : msg_(::rosidl_runtime_cpp::MessageInitialization::SKIP)
  {}
  Init_ExecutionMotion_Goal_header_a arm_num(::g1_interfaces::action::ExecutionMotion_Goal::_arm_num_type arg)
  {
    msg_.arm_num = std::move(arg);
    return Init_ExecutionMotion_Goal_header_a(msg_);
  }

private:
  ::g1_interfaces::action::ExecutionMotion_Goal msg_;
};

}  // namespace builder

}  // namespace action

template<typename MessageType>
auto build();

template<>
inline
auto build<::g1_interfaces::action::ExecutionMotion_Goal>()
{
  return g1_interfaces::action::builder::Init_ExecutionMotion_Goal_arm_num();
}

}  // namespace g1_interfaces


namespace g1_interfaces
{

namespace action
{

namespace builder
{

class Init_ExecutionMotion_Result_execute_msg_b
{
public:
  explicit Init_ExecutionMotion_Result_execute_msg_b(::g1_interfaces::action::ExecutionMotion_Result & msg)
  : msg_(msg)
  {}
  ::g1_interfaces::action::ExecutionMotion_Result execute_msg_b(::g1_interfaces::action::ExecutionMotion_Result::_execute_msg_b_type arg)
  {
    msg_.execute_msg_b = std::move(arg);
    return std::move(msg_);
  }

private:
  ::g1_interfaces::action::ExecutionMotion_Result msg_;
};

class Init_ExecutionMotion_Result_header_b
{
public:
  explicit Init_ExecutionMotion_Result_header_b(::g1_interfaces::action::ExecutionMotion_Result & msg)
  : msg_(msg)
  {}
  Init_ExecutionMotion_Result_execute_msg_b header_b(::g1_interfaces::action::ExecutionMotion_Result::_header_b_type arg)
  {
    msg_.header_b = std::move(arg);
    return Init_ExecutionMotion_Result_execute_msg_b(msg_);
  }

private:
  ::g1_interfaces::action::ExecutionMotion_Result msg_;
};

class Init_ExecutionMotion_Result_execute_msg_a
{
public:
  explicit Init_ExecutionMotion_Result_execute_msg_a(::g1_interfaces::action::ExecutionMotion_Result & msg)
  : msg_(msg)
  {}
  Init_ExecutionMotion_Result_header_b execute_msg_a(::g1_interfaces::action::ExecutionMotion_Result::_execute_msg_a_type arg)
  {
    msg_.execute_msg_a = std::move(arg);
    return Init_ExecutionMotion_Result_header_b(msg_);
  }

private:
  ::g1_interfaces::action::ExecutionMotion_Result msg_;
};

class Init_ExecutionMotion_Result_header_a
{
public:
  Init_ExecutionMotion_Result_header_a()
  : msg_(::rosidl_runtime_cpp::MessageInitialization::SKIP)
  {}
  Init_ExecutionMotion_Result_execute_msg_a header_a(::g1_interfaces::action::ExecutionMotion_Result::_header_a_type arg)
  {
    msg_.header_a = std::move(arg);
    return Init_ExecutionMotion_Result_execute_msg_a(msg_);
  }

private:
  ::g1_interfaces::action::ExecutionMotion_Result msg_;
};

}  // namespace builder

}  // namespace action

template<typename MessageType>
auto build();

template<>
inline
auto build<::g1_interfaces::action::ExecutionMotion_Result>()
{
  return g1_interfaces::action::builder::Init_ExecutionMotion_Result_header_a();
}

}  // namespace g1_interfaces


namespace g1_interfaces
{

namespace action
{

namespace builder
{

class Init_ExecutionMotion_Feedback_execute_status_b
{
public:
  explicit Init_ExecutionMotion_Feedback_execute_status_b(::g1_interfaces::action::ExecutionMotion_Feedback & msg)
  : msg_(msg)
  {}
  ::g1_interfaces::action::ExecutionMotion_Feedback execute_status_b(::g1_interfaces::action::ExecutionMotion_Feedback::_execute_status_b_type arg)
  {
    msg_.execute_status_b = std::move(arg);
    return std::move(msg_);
  }

private:
  ::g1_interfaces::action::ExecutionMotion_Feedback msg_;
};

class Init_ExecutionMotion_Feedback_action_comp_b
{
public:
  explicit Init_ExecutionMotion_Feedback_action_comp_b(::g1_interfaces::action::ExecutionMotion_Feedback & msg)
  : msg_(msg)
  {}
  Init_ExecutionMotion_Feedback_execute_status_b action_comp_b(::g1_interfaces::action::ExecutionMotion_Feedback::_action_comp_b_type arg)
  {
    msg_.action_comp_b = std::move(arg);
    return Init_ExecutionMotion_Feedback_execute_status_b(msg_);
  }

private:
  ::g1_interfaces::action::ExecutionMotion_Feedback msg_;
};

class Init_ExecutionMotion_Feedback_action_info_b
{
public:
  explicit Init_ExecutionMotion_Feedback_action_info_b(::g1_interfaces::action::ExecutionMotion_Feedback & msg)
  : msg_(msg)
  {}
  Init_ExecutionMotion_Feedback_action_comp_b action_info_b(::g1_interfaces::action::ExecutionMotion_Feedback::_action_info_b_type arg)
  {
    msg_.action_info_b = std::move(arg);
    return Init_ExecutionMotion_Feedback_action_comp_b(msg_);
  }

private:
  ::g1_interfaces::action::ExecutionMotion_Feedback msg_;
};

class Init_ExecutionMotion_Feedback_header_b
{
public:
  explicit Init_ExecutionMotion_Feedback_header_b(::g1_interfaces::action::ExecutionMotion_Feedback & msg)
  : msg_(msg)
  {}
  Init_ExecutionMotion_Feedback_action_info_b header_b(::g1_interfaces::action::ExecutionMotion_Feedback::_header_b_type arg)
  {
    msg_.header_b = std::move(arg);
    return Init_ExecutionMotion_Feedback_action_info_b(msg_);
  }

private:
  ::g1_interfaces::action::ExecutionMotion_Feedback msg_;
};

class Init_ExecutionMotion_Feedback_execute_status_a
{
public:
  explicit Init_ExecutionMotion_Feedback_execute_status_a(::g1_interfaces::action::ExecutionMotion_Feedback & msg)
  : msg_(msg)
  {}
  Init_ExecutionMotion_Feedback_header_b execute_status_a(::g1_interfaces::action::ExecutionMotion_Feedback::_execute_status_a_type arg)
  {
    msg_.execute_status_a = std::move(arg);
    return Init_ExecutionMotion_Feedback_header_b(msg_);
  }

private:
  ::g1_interfaces::action::ExecutionMotion_Feedback msg_;
};

class Init_ExecutionMotion_Feedback_action_comp_a
{
public:
  explicit Init_ExecutionMotion_Feedback_action_comp_a(::g1_interfaces::action::ExecutionMotion_Feedback & msg)
  : msg_(msg)
  {}
  Init_ExecutionMotion_Feedback_execute_status_a action_comp_a(::g1_interfaces::action::ExecutionMotion_Feedback::_action_comp_a_type arg)
  {
    msg_.action_comp_a = std::move(arg);
    return Init_ExecutionMotion_Feedback_execute_status_a(msg_);
  }

private:
  ::g1_interfaces::action::ExecutionMotion_Feedback msg_;
};

class Init_ExecutionMotion_Feedback_action_info_a
{
public:
  explicit Init_ExecutionMotion_Feedback_action_info_a(::g1_interfaces::action::ExecutionMotion_Feedback & msg)
  : msg_(msg)
  {}
  Init_ExecutionMotion_Feedback_action_comp_a action_info_a(::g1_interfaces::action::ExecutionMotion_Feedback::_action_info_a_type arg)
  {
    msg_.action_info_a = std::move(arg);
    return Init_ExecutionMotion_Feedback_action_comp_a(msg_);
  }

private:
  ::g1_interfaces::action::ExecutionMotion_Feedback msg_;
};

class Init_ExecutionMotion_Feedback_header_a
{
public:
  Init_ExecutionMotion_Feedback_header_a()
  : msg_(::rosidl_runtime_cpp::MessageInitialization::SKIP)
  {}
  Init_ExecutionMotion_Feedback_action_info_a header_a(::g1_interfaces::action::ExecutionMotion_Feedback::_header_a_type arg)
  {
    msg_.header_a = std::move(arg);
    return Init_ExecutionMotion_Feedback_action_info_a(msg_);
  }

private:
  ::g1_interfaces::action::ExecutionMotion_Feedback msg_;
};

}  // namespace builder

}  // namespace action

template<typename MessageType>
auto build();

template<>
inline
auto build<::g1_interfaces::action::ExecutionMotion_Feedback>()
{
  return g1_interfaces::action::builder::Init_ExecutionMotion_Feedback_header_a();
}

}  // namespace g1_interfaces


namespace g1_interfaces
{

namespace action
{

namespace builder
{

class Init_ExecutionMotion_SendGoal_Request_goal
{
public:
  explicit Init_ExecutionMotion_SendGoal_Request_goal(::g1_interfaces::action::ExecutionMotion_SendGoal_Request & msg)
  : msg_(msg)
  {}
  ::g1_interfaces::action::ExecutionMotion_SendGoal_Request goal(::g1_interfaces::action::ExecutionMotion_SendGoal_Request::_goal_type arg)
  {
    msg_.goal = std::move(arg);
    return std::move(msg_);
  }

private:
  ::g1_interfaces::action::ExecutionMotion_SendGoal_Request msg_;
};

class Init_ExecutionMotion_SendGoal_Request_goal_id
{
public:
  Init_ExecutionMotion_SendGoal_Request_goal_id()
  : msg_(::rosidl_runtime_cpp::MessageInitialization::SKIP)
  {}
  Init_ExecutionMotion_SendGoal_Request_goal goal_id(::g1_interfaces::action::ExecutionMotion_SendGoal_Request::_goal_id_type arg)
  {
    msg_.goal_id = std::move(arg);
    return Init_ExecutionMotion_SendGoal_Request_goal(msg_);
  }

private:
  ::g1_interfaces::action::ExecutionMotion_SendGoal_Request msg_;
};

}  // namespace builder

}  // namespace action

template<typename MessageType>
auto build();

template<>
inline
auto build<::g1_interfaces::action::ExecutionMotion_SendGoal_Request>()
{
  return g1_interfaces::action::builder::Init_ExecutionMotion_SendGoal_Request_goal_id();
}

}  // namespace g1_interfaces


namespace g1_interfaces
{

namespace action
{

namespace builder
{

class Init_ExecutionMotion_SendGoal_Response_stamp
{
public:
  explicit Init_ExecutionMotion_SendGoal_Response_stamp(::g1_interfaces::action::ExecutionMotion_SendGoal_Response & msg)
  : msg_(msg)
  {}
  ::g1_interfaces::action::ExecutionMotion_SendGoal_Response stamp(::g1_interfaces::action::ExecutionMotion_SendGoal_Response::_stamp_type arg)
  {
    msg_.stamp = std::move(arg);
    return std::move(msg_);
  }

private:
  ::g1_interfaces::action::ExecutionMotion_SendGoal_Response msg_;
};

class Init_ExecutionMotion_SendGoal_Response_accepted
{
public:
  Init_ExecutionMotion_SendGoal_Response_accepted()
  : msg_(::rosidl_runtime_cpp::MessageInitialization::SKIP)
  {}
  Init_ExecutionMotion_SendGoal_Response_stamp accepted(::g1_interfaces::action::ExecutionMotion_SendGoal_Response::_accepted_type arg)
  {
    msg_.accepted = std::move(arg);
    return Init_ExecutionMotion_SendGoal_Response_stamp(msg_);
  }

private:
  ::g1_interfaces::action::ExecutionMotion_SendGoal_Response msg_;
};

}  // namespace builder

}  // namespace action

template<typename MessageType>
auto build();

template<>
inline
auto build<::g1_interfaces::action::ExecutionMotion_SendGoal_Response>()
{
  return g1_interfaces::action::builder::Init_ExecutionMotion_SendGoal_Response_accepted();
}

}  // namespace g1_interfaces


namespace g1_interfaces
{

namespace action
{

namespace builder
{

class Init_ExecutionMotion_GetResult_Request_goal_id
{
public:
  Init_ExecutionMotion_GetResult_Request_goal_id()
  : msg_(::rosidl_runtime_cpp::MessageInitialization::SKIP)
  {}
  ::g1_interfaces::action::ExecutionMotion_GetResult_Request goal_id(::g1_interfaces::action::ExecutionMotion_GetResult_Request::_goal_id_type arg)
  {
    msg_.goal_id = std::move(arg);
    return std::move(msg_);
  }

private:
  ::g1_interfaces::action::ExecutionMotion_GetResult_Request msg_;
};

}  // namespace builder

}  // namespace action

template<typename MessageType>
auto build();

template<>
inline
auto build<::g1_interfaces::action::ExecutionMotion_GetResult_Request>()
{
  return g1_interfaces::action::builder::Init_ExecutionMotion_GetResult_Request_goal_id();
}

}  // namespace g1_interfaces


namespace g1_interfaces
{

namespace action
{

namespace builder
{

class Init_ExecutionMotion_GetResult_Response_result
{
public:
  explicit Init_ExecutionMotion_GetResult_Response_result(::g1_interfaces::action::ExecutionMotion_GetResult_Response & msg)
  : msg_(msg)
  {}
  ::g1_interfaces::action::ExecutionMotion_GetResult_Response result(::g1_interfaces::action::ExecutionMotion_GetResult_Response::_result_type arg)
  {
    msg_.result = std::move(arg);
    return std::move(msg_);
  }

private:
  ::g1_interfaces::action::ExecutionMotion_GetResult_Response msg_;
};

class Init_ExecutionMotion_GetResult_Response_status
{
public:
  Init_ExecutionMotion_GetResult_Response_status()
  : msg_(::rosidl_runtime_cpp::MessageInitialization::SKIP)
  {}
  Init_ExecutionMotion_GetResult_Response_result status(::g1_interfaces::action::ExecutionMotion_GetResult_Response::_status_type arg)
  {
    msg_.status = std::move(arg);
    return Init_ExecutionMotion_GetResult_Response_result(msg_);
  }

private:
  ::g1_interfaces::action::ExecutionMotion_GetResult_Response msg_;
};

}  // namespace builder

}  // namespace action

template<typename MessageType>
auto build();

template<>
inline
auto build<::g1_interfaces::action::ExecutionMotion_GetResult_Response>()
{
  return g1_interfaces::action::builder::Init_ExecutionMotion_GetResult_Response_status();
}

}  // namespace g1_interfaces


namespace g1_interfaces
{

namespace action
{

namespace builder
{

class Init_ExecutionMotion_FeedbackMessage_feedback
{
public:
  explicit Init_ExecutionMotion_FeedbackMessage_feedback(::g1_interfaces::action::ExecutionMotion_FeedbackMessage & msg)
  : msg_(msg)
  {}
  ::g1_interfaces::action::ExecutionMotion_FeedbackMessage feedback(::g1_interfaces::action::ExecutionMotion_FeedbackMessage::_feedback_type arg)
  {
    msg_.feedback = std::move(arg);
    return std::move(msg_);
  }

private:
  ::g1_interfaces::action::ExecutionMotion_FeedbackMessage msg_;
};

class Init_ExecutionMotion_FeedbackMessage_goal_id
{
public:
  Init_ExecutionMotion_FeedbackMessage_goal_id()
  : msg_(::rosidl_runtime_cpp::MessageInitialization::SKIP)
  {}
  Init_ExecutionMotion_FeedbackMessage_feedback goal_id(::g1_interfaces::action::ExecutionMotion_FeedbackMessage::_goal_id_type arg)
  {
    msg_.goal_id = std::move(arg);
    return Init_ExecutionMotion_FeedbackMessage_feedback(msg_);
  }

private:
  ::g1_interfaces::action::ExecutionMotion_FeedbackMessage msg_;
};

}  // namespace builder

}  // namespace action

template<typename MessageType>
auto build();

template<>
inline
auto build<::g1_interfaces::action::ExecutionMotion_FeedbackMessage>()
{
  return g1_interfaces::action::builder::Init_ExecutionMotion_FeedbackMessage_goal_id();
}

}  // namespace g1_interfaces

#endif  // G1_INTERFACES__ACTION__DETAIL__EXECUTION_MOTION__BUILDER_HPP_
