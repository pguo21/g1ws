// generated from rosidl_generator_cpp/resource/idl__builder.hpp.em
// with input from g1_interfaces:action/PlanMotion.idl
// generated code does not contain a copyright notice

#ifndef G1_INTERFACES__ACTION__DETAIL__PLAN_MOTION__BUILDER_HPP_
#define G1_INTERFACES__ACTION__DETAIL__PLAN_MOTION__BUILDER_HPP_

#include <algorithm>
#include <utility>

#include "g1_interfaces/action/detail/plan_motion__struct.hpp"
#include "rosidl_runtime_cpp/message_initialization.hpp"


namespace g1_interfaces
{

namespace action
{

namespace builder
{

class Init_PlanMotion_Goal_arm_num
{
public:
  explicit Init_PlanMotion_Goal_arm_num(::g1_interfaces::action::PlanMotion_Goal & msg)
  : msg_(msg)
  {}
  ::g1_interfaces::action::PlanMotion_Goal arm_num(::g1_interfaces::action::PlanMotion_Goal::_arm_num_type arg)
  {
    msg_.arm_num = std::move(arg);
    return std::move(msg_);
  }

private:
  ::g1_interfaces::action::PlanMotion_Goal msg_;
};

class Init_PlanMotion_Goal_plan_target
{
public:
  explicit Init_PlanMotion_Goal_plan_target(::g1_interfaces::action::PlanMotion_Goal & msg)
  : msg_(msg)
  {}
  Init_PlanMotion_Goal_arm_num plan_target(::g1_interfaces::action::PlanMotion_Goal::_plan_target_type arg)
  {
    msg_.plan_target = std::move(arg);
    return Init_PlanMotion_Goal_arm_num(msg_);
  }

private:
  ::g1_interfaces::action::PlanMotion_Goal msg_;
};

class Init_PlanMotion_Goal_action_comp
{
public:
  explicit Init_PlanMotion_Goal_action_comp(::g1_interfaces::action::PlanMotion_Goal & msg)
  : msg_(msg)
  {}
  Init_PlanMotion_Goal_plan_target action_comp(::g1_interfaces::action::PlanMotion_Goal::_action_comp_type arg)
  {
    msg_.action_comp = std::move(arg);
    return Init_PlanMotion_Goal_plan_target(msg_);
  }

private:
  ::g1_interfaces::action::PlanMotion_Goal msg_;
};

class Init_PlanMotion_Goal_action_info
{
public:
  explicit Init_PlanMotion_Goal_action_info(::g1_interfaces::action::PlanMotion_Goal & msg)
  : msg_(msg)
  {}
  Init_PlanMotion_Goal_action_comp action_info(::g1_interfaces::action::PlanMotion_Goal::_action_info_type arg)
  {
    msg_.action_info = std::move(arg);
    return Init_PlanMotion_Goal_action_comp(msg_);
  }

private:
  ::g1_interfaces::action::PlanMotion_Goal msg_;
};

class Init_PlanMotion_Goal_header
{
public:
  Init_PlanMotion_Goal_header()
  : msg_(::rosidl_runtime_cpp::MessageInitialization::SKIP)
  {}
  Init_PlanMotion_Goal_action_info header(::g1_interfaces::action::PlanMotion_Goal::_header_type arg)
  {
    msg_.header = std::move(arg);
    return Init_PlanMotion_Goal_action_info(msg_);
  }

private:
  ::g1_interfaces::action::PlanMotion_Goal msg_;
};

}  // namespace builder

}  // namespace action

template<typename MessageType>
auto build();

template<>
inline
auto build<::g1_interfaces::action::PlanMotion_Goal>()
{
  return g1_interfaces::action::builder::Init_PlanMotion_Goal_header();
}

}  // namespace g1_interfaces


namespace g1_interfaces
{

namespace action
{

namespace builder
{

class Init_PlanMotion_Result_plan_info
{
public:
  explicit Init_PlanMotion_Result_plan_info(::g1_interfaces::action::PlanMotion_Result & msg)
  : msg_(msg)
  {}
  ::g1_interfaces::action::PlanMotion_Result plan_info(::g1_interfaces::action::PlanMotion_Result::_plan_info_type arg)
  {
    msg_.plan_info = std::move(arg);
    return std::move(msg_);
  }

private:
  ::g1_interfaces::action::PlanMotion_Result msg_;
};

class Init_PlanMotion_Result_plan_msg
{
public:
  explicit Init_PlanMotion_Result_plan_msg(::g1_interfaces::action::PlanMotion_Result & msg)
  : msg_(msg)
  {}
  Init_PlanMotion_Result_plan_info plan_msg(::g1_interfaces::action::PlanMotion_Result::_plan_msg_type arg)
  {
    msg_.plan_msg = std::move(arg);
    return Init_PlanMotion_Result_plan_info(msg_);
  }

private:
  ::g1_interfaces::action::PlanMotion_Result msg_;
};

class Init_PlanMotion_Result_object_ik_sorted
{
public:
  explicit Init_PlanMotion_Result_object_ik_sorted(::g1_interfaces::action::PlanMotion_Result & msg)
  : msg_(msg)
  {}
  Init_PlanMotion_Result_plan_msg object_ik_sorted(::g1_interfaces::action::PlanMotion_Result::_object_ik_sorted_type arg)
  {
    msg_.object_ik_sorted = std::move(arg);
    return Init_PlanMotion_Result_plan_msg(msg_);
  }

private:
  ::g1_interfaces::action::PlanMotion_Result msg_;
};

class Init_PlanMotion_Result_action_info
{
public:
  explicit Init_PlanMotion_Result_action_info(::g1_interfaces::action::PlanMotion_Result & msg)
  : msg_(msg)
  {}
  Init_PlanMotion_Result_object_ik_sorted action_info(::g1_interfaces::action::PlanMotion_Result::_action_info_type arg)
  {
    msg_.action_info = std::move(arg);
    return Init_PlanMotion_Result_object_ik_sorted(msg_);
  }

private:
  ::g1_interfaces::action::PlanMotion_Result msg_;
};

class Init_PlanMotion_Result_header
{
public:
  Init_PlanMotion_Result_header()
  : msg_(::rosidl_runtime_cpp::MessageInitialization::SKIP)
  {}
  Init_PlanMotion_Result_action_info header(::g1_interfaces::action::PlanMotion_Result::_header_type arg)
  {
    msg_.header = std::move(arg);
    return Init_PlanMotion_Result_action_info(msg_);
  }

private:
  ::g1_interfaces::action::PlanMotion_Result msg_;
};

}  // namespace builder

}  // namespace action

template<typename MessageType>
auto build();

template<>
inline
auto build<::g1_interfaces::action::PlanMotion_Result>()
{
  return g1_interfaces::action::builder::Init_PlanMotion_Result_header();
}

}  // namespace g1_interfaces


namespace g1_interfaces
{

namespace action
{

namespace builder
{

class Init_PlanMotion_Feedback_plan_status
{
public:
  explicit Init_PlanMotion_Feedback_plan_status(::g1_interfaces::action::PlanMotion_Feedback & msg)
  : msg_(msg)
  {}
  ::g1_interfaces::action::PlanMotion_Feedback plan_status(::g1_interfaces::action::PlanMotion_Feedback::_plan_status_type arg)
  {
    msg_.plan_status = std::move(arg);
    return std::move(msg_);
  }

private:
  ::g1_interfaces::action::PlanMotion_Feedback msg_;
};

class Init_PlanMotion_Feedback_action_comp
{
public:
  explicit Init_PlanMotion_Feedback_action_comp(::g1_interfaces::action::PlanMotion_Feedback & msg)
  : msg_(msg)
  {}
  Init_PlanMotion_Feedback_plan_status action_comp(::g1_interfaces::action::PlanMotion_Feedback::_action_comp_type arg)
  {
    msg_.action_comp = std::move(arg);
    return Init_PlanMotion_Feedback_plan_status(msg_);
  }

private:
  ::g1_interfaces::action::PlanMotion_Feedback msg_;
};

class Init_PlanMotion_Feedback_action_info
{
public:
  explicit Init_PlanMotion_Feedback_action_info(::g1_interfaces::action::PlanMotion_Feedback & msg)
  : msg_(msg)
  {}
  Init_PlanMotion_Feedback_action_comp action_info(::g1_interfaces::action::PlanMotion_Feedback::_action_info_type arg)
  {
    msg_.action_info = std::move(arg);
    return Init_PlanMotion_Feedback_action_comp(msg_);
  }

private:
  ::g1_interfaces::action::PlanMotion_Feedback msg_;
};

class Init_PlanMotion_Feedback_header
{
public:
  Init_PlanMotion_Feedback_header()
  : msg_(::rosidl_runtime_cpp::MessageInitialization::SKIP)
  {}
  Init_PlanMotion_Feedback_action_info header(::g1_interfaces::action::PlanMotion_Feedback::_header_type arg)
  {
    msg_.header = std::move(arg);
    return Init_PlanMotion_Feedback_action_info(msg_);
  }

private:
  ::g1_interfaces::action::PlanMotion_Feedback msg_;
};

}  // namespace builder

}  // namespace action

template<typename MessageType>
auto build();

template<>
inline
auto build<::g1_interfaces::action::PlanMotion_Feedback>()
{
  return g1_interfaces::action::builder::Init_PlanMotion_Feedback_header();
}

}  // namespace g1_interfaces


namespace g1_interfaces
{

namespace action
{

namespace builder
{

class Init_PlanMotion_SendGoal_Request_goal
{
public:
  explicit Init_PlanMotion_SendGoal_Request_goal(::g1_interfaces::action::PlanMotion_SendGoal_Request & msg)
  : msg_(msg)
  {}
  ::g1_interfaces::action::PlanMotion_SendGoal_Request goal(::g1_interfaces::action::PlanMotion_SendGoal_Request::_goal_type arg)
  {
    msg_.goal = std::move(arg);
    return std::move(msg_);
  }

private:
  ::g1_interfaces::action::PlanMotion_SendGoal_Request msg_;
};

class Init_PlanMotion_SendGoal_Request_goal_id
{
public:
  Init_PlanMotion_SendGoal_Request_goal_id()
  : msg_(::rosidl_runtime_cpp::MessageInitialization::SKIP)
  {}
  Init_PlanMotion_SendGoal_Request_goal goal_id(::g1_interfaces::action::PlanMotion_SendGoal_Request::_goal_id_type arg)
  {
    msg_.goal_id = std::move(arg);
    return Init_PlanMotion_SendGoal_Request_goal(msg_);
  }

private:
  ::g1_interfaces::action::PlanMotion_SendGoal_Request msg_;
};

}  // namespace builder

}  // namespace action

template<typename MessageType>
auto build();

template<>
inline
auto build<::g1_interfaces::action::PlanMotion_SendGoal_Request>()
{
  return g1_interfaces::action::builder::Init_PlanMotion_SendGoal_Request_goal_id();
}

}  // namespace g1_interfaces


namespace g1_interfaces
{

namespace action
{

namespace builder
{

class Init_PlanMotion_SendGoal_Response_stamp
{
public:
  explicit Init_PlanMotion_SendGoal_Response_stamp(::g1_interfaces::action::PlanMotion_SendGoal_Response & msg)
  : msg_(msg)
  {}
  ::g1_interfaces::action::PlanMotion_SendGoal_Response stamp(::g1_interfaces::action::PlanMotion_SendGoal_Response::_stamp_type arg)
  {
    msg_.stamp = std::move(arg);
    return std::move(msg_);
  }

private:
  ::g1_interfaces::action::PlanMotion_SendGoal_Response msg_;
};

class Init_PlanMotion_SendGoal_Response_accepted
{
public:
  Init_PlanMotion_SendGoal_Response_accepted()
  : msg_(::rosidl_runtime_cpp::MessageInitialization::SKIP)
  {}
  Init_PlanMotion_SendGoal_Response_stamp accepted(::g1_interfaces::action::PlanMotion_SendGoal_Response::_accepted_type arg)
  {
    msg_.accepted = std::move(arg);
    return Init_PlanMotion_SendGoal_Response_stamp(msg_);
  }

private:
  ::g1_interfaces::action::PlanMotion_SendGoal_Response msg_;
};

}  // namespace builder

}  // namespace action

template<typename MessageType>
auto build();

template<>
inline
auto build<::g1_interfaces::action::PlanMotion_SendGoal_Response>()
{
  return g1_interfaces::action::builder::Init_PlanMotion_SendGoal_Response_accepted();
}

}  // namespace g1_interfaces


namespace g1_interfaces
{

namespace action
{

namespace builder
{

class Init_PlanMotion_GetResult_Request_goal_id
{
public:
  Init_PlanMotion_GetResult_Request_goal_id()
  : msg_(::rosidl_runtime_cpp::MessageInitialization::SKIP)
  {}
  ::g1_interfaces::action::PlanMotion_GetResult_Request goal_id(::g1_interfaces::action::PlanMotion_GetResult_Request::_goal_id_type arg)
  {
    msg_.goal_id = std::move(arg);
    return std::move(msg_);
  }

private:
  ::g1_interfaces::action::PlanMotion_GetResult_Request msg_;
};

}  // namespace builder

}  // namespace action

template<typename MessageType>
auto build();

template<>
inline
auto build<::g1_interfaces::action::PlanMotion_GetResult_Request>()
{
  return g1_interfaces::action::builder::Init_PlanMotion_GetResult_Request_goal_id();
}

}  // namespace g1_interfaces


namespace g1_interfaces
{

namespace action
{

namespace builder
{

class Init_PlanMotion_GetResult_Response_result
{
public:
  explicit Init_PlanMotion_GetResult_Response_result(::g1_interfaces::action::PlanMotion_GetResult_Response & msg)
  : msg_(msg)
  {}
  ::g1_interfaces::action::PlanMotion_GetResult_Response result(::g1_interfaces::action::PlanMotion_GetResult_Response::_result_type arg)
  {
    msg_.result = std::move(arg);
    return std::move(msg_);
  }

private:
  ::g1_interfaces::action::PlanMotion_GetResult_Response msg_;
};

class Init_PlanMotion_GetResult_Response_status
{
public:
  Init_PlanMotion_GetResult_Response_status()
  : msg_(::rosidl_runtime_cpp::MessageInitialization::SKIP)
  {}
  Init_PlanMotion_GetResult_Response_result status(::g1_interfaces::action::PlanMotion_GetResult_Response::_status_type arg)
  {
    msg_.status = std::move(arg);
    return Init_PlanMotion_GetResult_Response_result(msg_);
  }

private:
  ::g1_interfaces::action::PlanMotion_GetResult_Response msg_;
};

}  // namespace builder

}  // namespace action

template<typename MessageType>
auto build();

template<>
inline
auto build<::g1_interfaces::action::PlanMotion_GetResult_Response>()
{
  return g1_interfaces::action::builder::Init_PlanMotion_GetResult_Response_status();
}

}  // namespace g1_interfaces


namespace g1_interfaces
{

namespace action
{

namespace builder
{

class Init_PlanMotion_FeedbackMessage_feedback
{
public:
  explicit Init_PlanMotion_FeedbackMessage_feedback(::g1_interfaces::action::PlanMotion_FeedbackMessage & msg)
  : msg_(msg)
  {}
  ::g1_interfaces::action::PlanMotion_FeedbackMessage feedback(::g1_interfaces::action::PlanMotion_FeedbackMessage::_feedback_type arg)
  {
    msg_.feedback = std::move(arg);
    return std::move(msg_);
  }

private:
  ::g1_interfaces::action::PlanMotion_FeedbackMessage msg_;
};

class Init_PlanMotion_FeedbackMessage_goal_id
{
public:
  Init_PlanMotion_FeedbackMessage_goal_id()
  : msg_(::rosidl_runtime_cpp::MessageInitialization::SKIP)
  {}
  Init_PlanMotion_FeedbackMessage_feedback goal_id(::g1_interfaces::action::PlanMotion_FeedbackMessage::_goal_id_type arg)
  {
    msg_.goal_id = std::move(arg);
    return Init_PlanMotion_FeedbackMessage_feedback(msg_);
  }

private:
  ::g1_interfaces::action::PlanMotion_FeedbackMessage msg_;
};

}  // namespace builder

}  // namespace action

template<typename MessageType>
auto build();

template<>
inline
auto build<::g1_interfaces::action::PlanMotion_FeedbackMessage>()
{
  return g1_interfaces::action::builder::Init_PlanMotion_FeedbackMessage_goal_id();
}

}  // namespace g1_interfaces

#endif  // G1_INTERFACES__ACTION__DETAIL__PLAN_MOTION__BUILDER_HPP_
