// generated from rosidl_generator_cpp/resource/idl__builder.hpp.em
// with input from g1_interfaces:action/RightArm.idl
// generated code does not contain a copyright notice

#ifndef G1_INTERFACES__ACTION__DETAIL__RIGHT_ARM__BUILDER_HPP_
#define G1_INTERFACES__ACTION__DETAIL__RIGHT_ARM__BUILDER_HPP_

#include <algorithm>
#include <utility>

#include "g1_interfaces/action/detail/right_arm__struct.hpp"
#include "rosidl_runtime_cpp/message_initialization.hpp"


namespace g1_interfaces
{

namespace action
{

namespace builder
{

class Init_RightArm_Goal_traj_data
{
public:
  explicit Init_RightArm_Goal_traj_data(::g1_interfaces::action::RightArm_Goal & msg)
  : msg_(msg)
  {}
  ::g1_interfaces::action::RightArm_Goal traj_data(::g1_interfaces::action::RightArm_Goal::_traj_data_type arg)
  {
    msg_.traj_data = std::move(arg);
    return std::move(msg_);
  }

private:
  ::g1_interfaces::action::RightArm_Goal msg_;
};

class Init_RightArm_Goal_action_comp
{
public:
  explicit Init_RightArm_Goal_action_comp(::g1_interfaces::action::RightArm_Goal & msg)
  : msg_(msg)
  {}
  Init_RightArm_Goal_traj_data action_comp(::g1_interfaces::action::RightArm_Goal::_action_comp_type arg)
  {
    msg_.action_comp = std::move(arg);
    return Init_RightArm_Goal_traj_data(msg_);
  }

private:
  ::g1_interfaces::action::RightArm_Goal msg_;
};

class Init_RightArm_Goal_action_info
{
public:
  explicit Init_RightArm_Goal_action_info(::g1_interfaces::action::RightArm_Goal & msg)
  : msg_(msg)
  {}
  Init_RightArm_Goal_action_comp action_info(::g1_interfaces::action::RightArm_Goal::_action_info_type arg)
  {
    msg_.action_info = std::move(arg);
    return Init_RightArm_Goal_action_comp(msg_);
  }

private:
  ::g1_interfaces::action::RightArm_Goal msg_;
};

class Init_RightArm_Goal_header
{
public:
  Init_RightArm_Goal_header()
  : msg_(::rosidl_runtime_cpp::MessageInitialization::SKIP)
  {}
  Init_RightArm_Goal_action_info header(::g1_interfaces::action::RightArm_Goal::_header_type arg)
  {
    msg_.header = std::move(arg);
    return Init_RightArm_Goal_action_info(msg_);
  }

private:
  ::g1_interfaces::action::RightArm_Goal msg_;
};

}  // namespace builder

}  // namespace action

template<typename MessageType>
auto build();

template<>
inline
auto build<::g1_interfaces::action::RightArm_Goal>()
{
  return g1_interfaces::action::builder::Init_RightArm_Goal_header();
}

}  // namespace g1_interfaces


namespace g1_interfaces
{

namespace action
{

namespace builder
{

class Init_RightArm_Result_execute_status
{
public:
  explicit Init_RightArm_Result_execute_status(::g1_interfaces::action::RightArm_Result & msg)
  : msg_(msg)
  {}
  ::g1_interfaces::action::RightArm_Result execute_status(::g1_interfaces::action::RightArm_Result::_execute_status_type arg)
  {
    msg_.execute_status = std::move(arg);
    return std::move(msg_);
  }

private:
  ::g1_interfaces::action::RightArm_Result msg_;
};

class Init_RightArm_Result_action_comp
{
public:
  explicit Init_RightArm_Result_action_comp(::g1_interfaces::action::RightArm_Result & msg)
  : msg_(msg)
  {}
  Init_RightArm_Result_execute_status action_comp(::g1_interfaces::action::RightArm_Result::_action_comp_type arg)
  {
    msg_.action_comp = std::move(arg);
    return Init_RightArm_Result_execute_status(msg_);
  }

private:
  ::g1_interfaces::action::RightArm_Result msg_;
};

class Init_RightArm_Result_action_info
{
public:
  explicit Init_RightArm_Result_action_info(::g1_interfaces::action::RightArm_Result & msg)
  : msg_(msg)
  {}
  Init_RightArm_Result_action_comp action_info(::g1_interfaces::action::RightArm_Result::_action_info_type arg)
  {
    msg_.action_info = std::move(arg);
    return Init_RightArm_Result_action_comp(msg_);
  }

private:
  ::g1_interfaces::action::RightArm_Result msg_;
};

class Init_RightArm_Result_header
{
public:
  Init_RightArm_Result_header()
  : msg_(::rosidl_runtime_cpp::MessageInitialization::SKIP)
  {}
  Init_RightArm_Result_action_info header(::g1_interfaces::action::RightArm_Result::_header_type arg)
  {
    msg_.header = std::move(arg);
    return Init_RightArm_Result_action_info(msg_);
  }

private:
  ::g1_interfaces::action::RightArm_Result msg_;
};

}  // namespace builder

}  // namespace action

template<typename MessageType>
auto build();

template<>
inline
auto build<::g1_interfaces::action::RightArm_Result>()
{
  return g1_interfaces::action::builder::Init_RightArm_Result_header();
}

}  // namespace g1_interfaces


namespace g1_interfaces
{

namespace action
{

namespace builder
{

class Init_RightArm_Feedback_traj_status
{
public:
  explicit Init_RightArm_Feedback_traj_status(::g1_interfaces::action::RightArm_Feedback & msg)
  : msg_(msg)
  {}
  ::g1_interfaces::action::RightArm_Feedback traj_status(::g1_interfaces::action::RightArm_Feedback::_traj_status_type arg)
  {
    msg_.traj_status = std::move(arg);
    return std::move(msg_);
  }

private:
  ::g1_interfaces::action::RightArm_Feedback msg_;
};

class Init_RightArm_Feedback_action_comp
{
public:
  explicit Init_RightArm_Feedback_action_comp(::g1_interfaces::action::RightArm_Feedback & msg)
  : msg_(msg)
  {}
  Init_RightArm_Feedback_traj_status action_comp(::g1_interfaces::action::RightArm_Feedback::_action_comp_type arg)
  {
    msg_.action_comp = std::move(arg);
    return Init_RightArm_Feedback_traj_status(msg_);
  }

private:
  ::g1_interfaces::action::RightArm_Feedback msg_;
};

class Init_RightArm_Feedback_action_info
{
public:
  explicit Init_RightArm_Feedback_action_info(::g1_interfaces::action::RightArm_Feedback & msg)
  : msg_(msg)
  {}
  Init_RightArm_Feedback_action_comp action_info(::g1_interfaces::action::RightArm_Feedback::_action_info_type arg)
  {
    msg_.action_info = std::move(arg);
    return Init_RightArm_Feedback_action_comp(msg_);
  }

private:
  ::g1_interfaces::action::RightArm_Feedback msg_;
};

class Init_RightArm_Feedback_header
{
public:
  Init_RightArm_Feedback_header()
  : msg_(::rosidl_runtime_cpp::MessageInitialization::SKIP)
  {}
  Init_RightArm_Feedback_action_info header(::g1_interfaces::action::RightArm_Feedback::_header_type arg)
  {
    msg_.header = std::move(arg);
    return Init_RightArm_Feedback_action_info(msg_);
  }

private:
  ::g1_interfaces::action::RightArm_Feedback msg_;
};

}  // namespace builder

}  // namespace action

template<typename MessageType>
auto build();

template<>
inline
auto build<::g1_interfaces::action::RightArm_Feedback>()
{
  return g1_interfaces::action::builder::Init_RightArm_Feedback_header();
}

}  // namespace g1_interfaces


namespace g1_interfaces
{

namespace action
{

namespace builder
{

class Init_RightArm_SendGoal_Request_goal
{
public:
  explicit Init_RightArm_SendGoal_Request_goal(::g1_interfaces::action::RightArm_SendGoal_Request & msg)
  : msg_(msg)
  {}
  ::g1_interfaces::action::RightArm_SendGoal_Request goal(::g1_interfaces::action::RightArm_SendGoal_Request::_goal_type arg)
  {
    msg_.goal = std::move(arg);
    return std::move(msg_);
  }

private:
  ::g1_interfaces::action::RightArm_SendGoal_Request msg_;
};

class Init_RightArm_SendGoal_Request_goal_id
{
public:
  Init_RightArm_SendGoal_Request_goal_id()
  : msg_(::rosidl_runtime_cpp::MessageInitialization::SKIP)
  {}
  Init_RightArm_SendGoal_Request_goal goal_id(::g1_interfaces::action::RightArm_SendGoal_Request::_goal_id_type arg)
  {
    msg_.goal_id = std::move(arg);
    return Init_RightArm_SendGoal_Request_goal(msg_);
  }

private:
  ::g1_interfaces::action::RightArm_SendGoal_Request msg_;
};

}  // namespace builder

}  // namespace action

template<typename MessageType>
auto build();

template<>
inline
auto build<::g1_interfaces::action::RightArm_SendGoal_Request>()
{
  return g1_interfaces::action::builder::Init_RightArm_SendGoal_Request_goal_id();
}

}  // namespace g1_interfaces


namespace g1_interfaces
{

namespace action
{

namespace builder
{

class Init_RightArm_SendGoal_Response_stamp
{
public:
  explicit Init_RightArm_SendGoal_Response_stamp(::g1_interfaces::action::RightArm_SendGoal_Response & msg)
  : msg_(msg)
  {}
  ::g1_interfaces::action::RightArm_SendGoal_Response stamp(::g1_interfaces::action::RightArm_SendGoal_Response::_stamp_type arg)
  {
    msg_.stamp = std::move(arg);
    return std::move(msg_);
  }

private:
  ::g1_interfaces::action::RightArm_SendGoal_Response msg_;
};

class Init_RightArm_SendGoal_Response_accepted
{
public:
  Init_RightArm_SendGoal_Response_accepted()
  : msg_(::rosidl_runtime_cpp::MessageInitialization::SKIP)
  {}
  Init_RightArm_SendGoal_Response_stamp accepted(::g1_interfaces::action::RightArm_SendGoal_Response::_accepted_type arg)
  {
    msg_.accepted = std::move(arg);
    return Init_RightArm_SendGoal_Response_stamp(msg_);
  }

private:
  ::g1_interfaces::action::RightArm_SendGoal_Response msg_;
};

}  // namespace builder

}  // namespace action

template<typename MessageType>
auto build();

template<>
inline
auto build<::g1_interfaces::action::RightArm_SendGoal_Response>()
{
  return g1_interfaces::action::builder::Init_RightArm_SendGoal_Response_accepted();
}

}  // namespace g1_interfaces


namespace g1_interfaces
{

namespace action
{

namespace builder
{

class Init_RightArm_GetResult_Request_goal_id
{
public:
  Init_RightArm_GetResult_Request_goal_id()
  : msg_(::rosidl_runtime_cpp::MessageInitialization::SKIP)
  {}
  ::g1_interfaces::action::RightArm_GetResult_Request goal_id(::g1_interfaces::action::RightArm_GetResult_Request::_goal_id_type arg)
  {
    msg_.goal_id = std::move(arg);
    return std::move(msg_);
  }

private:
  ::g1_interfaces::action::RightArm_GetResult_Request msg_;
};

}  // namespace builder

}  // namespace action

template<typename MessageType>
auto build();

template<>
inline
auto build<::g1_interfaces::action::RightArm_GetResult_Request>()
{
  return g1_interfaces::action::builder::Init_RightArm_GetResult_Request_goal_id();
}

}  // namespace g1_interfaces


namespace g1_interfaces
{

namespace action
{

namespace builder
{

class Init_RightArm_GetResult_Response_result
{
public:
  explicit Init_RightArm_GetResult_Response_result(::g1_interfaces::action::RightArm_GetResult_Response & msg)
  : msg_(msg)
  {}
  ::g1_interfaces::action::RightArm_GetResult_Response result(::g1_interfaces::action::RightArm_GetResult_Response::_result_type arg)
  {
    msg_.result = std::move(arg);
    return std::move(msg_);
  }

private:
  ::g1_interfaces::action::RightArm_GetResult_Response msg_;
};

class Init_RightArm_GetResult_Response_status
{
public:
  Init_RightArm_GetResult_Response_status()
  : msg_(::rosidl_runtime_cpp::MessageInitialization::SKIP)
  {}
  Init_RightArm_GetResult_Response_result status(::g1_interfaces::action::RightArm_GetResult_Response::_status_type arg)
  {
    msg_.status = std::move(arg);
    return Init_RightArm_GetResult_Response_result(msg_);
  }

private:
  ::g1_interfaces::action::RightArm_GetResult_Response msg_;
};

}  // namespace builder

}  // namespace action

template<typename MessageType>
auto build();

template<>
inline
auto build<::g1_interfaces::action::RightArm_GetResult_Response>()
{
  return g1_interfaces::action::builder::Init_RightArm_GetResult_Response_status();
}

}  // namespace g1_interfaces


namespace g1_interfaces
{

namespace action
{

namespace builder
{

class Init_RightArm_FeedbackMessage_feedback
{
public:
  explicit Init_RightArm_FeedbackMessage_feedback(::g1_interfaces::action::RightArm_FeedbackMessage & msg)
  : msg_(msg)
  {}
  ::g1_interfaces::action::RightArm_FeedbackMessage feedback(::g1_interfaces::action::RightArm_FeedbackMessage::_feedback_type arg)
  {
    msg_.feedback = std::move(arg);
    return std::move(msg_);
  }

private:
  ::g1_interfaces::action::RightArm_FeedbackMessage msg_;
};

class Init_RightArm_FeedbackMessage_goal_id
{
public:
  Init_RightArm_FeedbackMessage_goal_id()
  : msg_(::rosidl_runtime_cpp::MessageInitialization::SKIP)
  {}
  Init_RightArm_FeedbackMessage_feedback goal_id(::g1_interfaces::action::RightArm_FeedbackMessage::_goal_id_type arg)
  {
    msg_.goal_id = std::move(arg);
    return Init_RightArm_FeedbackMessage_feedback(msg_);
  }

private:
  ::g1_interfaces::action::RightArm_FeedbackMessage msg_;
};

}  // namespace builder

}  // namespace action

template<typename MessageType>
auto build();

template<>
inline
auto build<::g1_interfaces::action::RightArm_FeedbackMessage>()
{
  return g1_interfaces::action::builder::Init_RightArm_FeedbackMessage_goal_id();
}

}  // namespace g1_interfaces

#endif  // G1_INTERFACES__ACTION__DETAIL__RIGHT_ARM__BUILDER_HPP_
