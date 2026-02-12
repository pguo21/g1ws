// generated from rosidl_generator_cpp/resource/idl__builder.hpp.em
// with input from g1_interfaces:action/DualArm.idl
// generated code does not contain a copyright notice

#ifndef G1_INTERFACES__ACTION__DETAIL__DUAL_ARM__BUILDER_HPP_
#define G1_INTERFACES__ACTION__DETAIL__DUAL_ARM__BUILDER_HPP_

#include <algorithm>
#include <utility>

#include "g1_interfaces/action/detail/dual_arm__struct.hpp"
#include "rosidl_runtime_cpp/message_initialization.hpp"


namespace g1_interfaces
{

namespace action
{

namespace builder
{

class Init_DualArm_Goal_traj_data
{
public:
  explicit Init_DualArm_Goal_traj_data(::g1_interfaces::action::DualArm_Goal & msg)
  : msg_(msg)
  {}
  ::g1_interfaces::action::DualArm_Goal traj_data(::g1_interfaces::action::DualArm_Goal::_traj_data_type arg)
  {
    msg_.traj_data = std::move(arg);
    return std::move(msg_);
  }

private:
  ::g1_interfaces::action::DualArm_Goal msg_;
};

class Init_DualArm_Goal_action_comp
{
public:
  explicit Init_DualArm_Goal_action_comp(::g1_interfaces::action::DualArm_Goal & msg)
  : msg_(msg)
  {}
  Init_DualArm_Goal_traj_data action_comp(::g1_interfaces::action::DualArm_Goal::_action_comp_type arg)
  {
    msg_.action_comp = std::move(arg);
    return Init_DualArm_Goal_traj_data(msg_);
  }

private:
  ::g1_interfaces::action::DualArm_Goal msg_;
};

class Init_DualArm_Goal_action_info_b
{
public:
  explicit Init_DualArm_Goal_action_info_b(::g1_interfaces::action::DualArm_Goal & msg)
  : msg_(msg)
  {}
  Init_DualArm_Goal_action_comp action_info_b(::g1_interfaces::action::DualArm_Goal::_action_info_b_type arg)
  {
    msg_.action_info_b = std::move(arg);
    return Init_DualArm_Goal_action_comp(msg_);
  }

private:
  ::g1_interfaces::action::DualArm_Goal msg_;
};

class Init_DualArm_Goal_action_info_a
{
public:
  explicit Init_DualArm_Goal_action_info_a(::g1_interfaces::action::DualArm_Goal & msg)
  : msg_(msg)
  {}
  Init_DualArm_Goal_action_info_b action_info_a(::g1_interfaces::action::DualArm_Goal::_action_info_a_type arg)
  {
    msg_.action_info_a = std::move(arg);
    return Init_DualArm_Goal_action_info_b(msg_);
  }

private:
  ::g1_interfaces::action::DualArm_Goal msg_;
};

class Init_DualArm_Goal_header
{
public:
  Init_DualArm_Goal_header()
  : msg_(::rosidl_runtime_cpp::MessageInitialization::SKIP)
  {}
  Init_DualArm_Goal_action_info_a header(::g1_interfaces::action::DualArm_Goal::_header_type arg)
  {
    msg_.header = std::move(arg);
    return Init_DualArm_Goal_action_info_a(msg_);
  }

private:
  ::g1_interfaces::action::DualArm_Goal msg_;
};

}  // namespace builder

}  // namespace action

template<typename MessageType>
auto build();

template<>
inline
auto build<::g1_interfaces::action::DualArm_Goal>()
{
  return g1_interfaces::action::builder::Init_DualArm_Goal_header();
}

}  // namespace g1_interfaces


namespace g1_interfaces
{

namespace action
{

namespace builder
{

class Init_DualArm_Result_execute_status
{
public:
  explicit Init_DualArm_Result_execute_status(::g1_interfaces::action::DualArm_Result & msg)
  : msg_(msg)
  {}
  ::g1_interfaces::action::DualArm_Result execute_status(::g1_interfaces::action::DualArm_Result::_execute_status_type arg)
  {
    msg_.execute_status = std::move(arg);
    return std::move(msg_);
  }

private:
  ::g1_interfaces::action::DualArm_Result msg_;
};

class Init_DualArm_Result_action_comp
{
public:
  explicit Init_DualArm_Result_action_comp(::g1_interfaces::action::DualArm_Result & msg)
  : msg_(msg)
  {}
  Init_DualArm_Result_execute_status action_comp(::g1_interfaces::action::DualArm_Result::_action_comp_type arg)
  {
    msg_.action_comp = std::move(arg);
    return Init_DualArm_Result_execute_status(msg_);
  }

private:
  ::g1_interfaces::action::DualArm_Result msg_;
};

class Init_DualArm_Result_action_info_b
{
public:
  explicit Init_DualArm_Result_action_info_b(::g1_interfaces::action::DualArm_Result & msg)
  : msg_(msg)
  {}
  Init_DualArm_Result_action_comp action_info_b(::g1_interfaces::action::DualArm_Result::_action_info_b_type arg)
  {
    msg_.action_info_b = std::move(arg);
    return Init_DualArm_Result_action_comp(msg_);
  }

private:
  ::g1_interfaces::action::DualArm_Result msg_;
};

class Init_DualArm_Result_action_info_a
{
public:
  explicit Init_DualArm_Result_action_info_a(::g1_interfaces::action::DualArm_Result & msg)
  : msg_(msg)
  {}
  Init_DualArm_Result_action_info_b action_info_a(::g1_interfaces::action::DualArm_Result::_action_info_a_type arg)
  {
    msg_.action_info_a = std::move(arg);
    return Init_DualArm_Result_action_info_b(msg_);
  }

private:
  ::g1_interfaces::action::DualArm_Result msg_;
};

class Init_DualArm_Result_header
{
public:
  Init_DualArm_Result_header()
  : msg_(::rosidl_runtime_cpp::MessageInitialization::SKIP)
  {}
  Init_DualArm_Result_action_info_a header(::g1_interfaces::action::DualArm_Result::_header_type arg)
  {
    msg_.header = std::move(arg);
    return Init_DualArm_Result_action_info_a(msg_);
  }

private:
  ::g1_interfaces::action::DualArm_Result msg_;
};

}  // namespace builder

}  // namespace action

template<typename MessageType>
auto build();

template<>
inline
auto build<::g1_interfaces::action::DualArm_Result>()
{
  return g1_interfaces::action::builder::Init_DualArm_Result_header();
}

}  // namespace g1_interfaces


namespace g1_interfaces
{

namespace action
{

namespace builder
{

class Init_DualArm_Feedback_traj_status
{
public:
  explicit Init_DualArm_Feedback_traj_status(::g1_interfaces::action::DualArm_Feedback & msg)
  : msg_(msg)
  {}
  ::g1_interfaces::action::DualArm_Feedback traj_status(::g1_interfaces::action::DualArm_Feedback::_traj_status_type arg)
  {
    msg_.traj_status = std::move(arg);
    return std::move(msg_);
  }

private:
  ::g1_interfaces::action::DualArm_Feedback msg_;
};

class Init_DualArm_Feedback_action_comp
{
public:
  explicit Init_DualArm_Feedback_action_comp(::g1_interfaces::action::DualArm_Feedback & msg)
  : msg_(msg)
  {}
  Init_DualArm_Feedback_traj_status action_comp(::g1_interfaces::action::DualArm_Feedback::_action_comp_type arg)
  {
    msg_.action_comp = std::move(arg);
    return Init_DualArm_Feedback_traj_status(msg_);
  }

private:
  ::g1_interfaces::action::DualArm_Feedback msg_;
};

class Init_DualArm_Feedback_action_info_b
{
public:
  explicit Init_DualArm_Feedback_action_info_b(::g1_interfaces::action::DualArm_Feedback & msg)
  : msg_(msg)
  {}
  Init_DualArm_Feedback_action_comp action_info_b(::g1_interfaces::action::DualArm_Feedback::_action_info_b_type arg)
  {
    msg_.action_info_b = std::move(arg);
    return Init_DualArm_Feedback_action_comp(msg_);
  }

private:
  ::g1_interfaces::action::DualArm_Feedback msg_;
};

class Init_DualArm_Feedback_action_info_a
{
public:
  explicit Init_DualArm_Feedback_action_info_a(::g1_interfaces::action::DualArm_Feedback & msg)
  : msg_(msg)
  {}
  Init_DualArm_Feedback_action_info_b action_info_a(::g1_interfaces::action::DualArm_Feedback::_action_info_a_type arg)
  {
    msg_.action_info_a = std::move(arg);
    return Init_DualArm_Feedback_action_info_b(msg_);
  }

private:
  ::g1_interfaces::action::DualArm_Feedback msg_;
};

class Init_DualArm_Feedback_header
{
public:
  Init_DualArm_Feedback_header()
  : msg_(::rosidl_runtime_cpp::MessageInitialization::SKIP)
  {}
  Init_DualArm_Feedback_action_info_a header(::g1_interfaces::action::DualArm_Feedback::_header_type arg)
  {
    msg_.header = std::move(arg);
    return Init_DualArm_Feedback_action_info_a(msg_);
  }

private:
  ::g1_interfaces::action::DualArm_Feedback msg_;
};

}  // namespace builder

}  // namespace action

template<typename MessageType>
auto build();

template<>
inline
auto build<::g1_interfaces::action::DualArm_Feedback>()
{
  return g1_interfaces::action::builder::Init_DualArm_Feedback_header();
}

}  // namespace g1_interfaces


namespace g1_interfaces
{

namespace action
{

namespace builder
{

class Init_DualArm_SendGoal_Request_goal
{
public:
  explicit Init_DualArm_SendGoal_Request_goal(::g1_interfaces::action::DualArm_SendGoal_Request & msg)
  : msg_(msg)
  {}
  ::g1_interfaces::action::DualArm_SendGoal_Request goal(::g1_interfaces::action::DualArm_SendGoal_Request::_goal_type arg)
  {
    msg_.goal = std::move(arg);
    return std::move(msg_);
  }

private:
  ::g1_interfaces::action::DualArm_SendGoal_Request msg_;
};

class Init_DualArm_SendGoal_Request_goal_id
{
public:
  Init_DualArm_SendGoal_Request_goal_id()
  : msg_(::rosidl_runtime_cpp::MessageInitialization::SKIP)
  {}
  Init_DualArm_SendGoal_Request_goal goal_id(::g1_interfaces::action::DualArm_SendGoal_Request::_goal_id_type arg)
  {
    msg_.goal_id = std::move(arg);
    return Init_DualArm_SendGoal_Request_goal(msg_);
  }

private:
  ::g1_interfaces::action::DualArm_SendGoal_Request msg_;
};

}  // namespace builder

}  // namespace action

template<typename MessageType>
auto build();

template<>
inline
auto build<::g1_interfaces::action::DualArm_SendGoal_Request>()
{
  return g1_interfaces::action::builder::Init_DualArm_SendGoal_Request_goal_id();
}

}  // namespace g1_interfaces


namespace g1_interfaces
{

namespace action
{

namespace builder
{

class Init_DualArm_SendGoal_Response_stamp
{
public:
  explicit Init_DualArm_SendGoal_Response_stamp(::g1_interfaces::action::DualArm_SendGoal_Response & msg)
  : msg_(msg)
  {}
  ::g1_interfaces::action::DualArm_SendGoal_Response stamp(::g1_interfaces::action::DualArm_SendGoal_Response::_stamp_type arg)
  {
    msg_.stamp = std::move(arg);
    return std::move(msg_);
  }

private:
  ::g1_interfaces::action::DualArm_SendGoal_Response msg_;
};

class Init_DualArm_SendGoal_Response_accepted
{
public:
  Init_DualArm_SendGoal_Response_accepted()
  : msg_(::rosidl_runtime_cpp::MessageInitialization::SKIP)
  {}
  Init_DualArm_SendGoal_Response_stamp accepted(::g1_interfaces::action::DualArm_SendGoal_Response::_accepted_type arg)
  {
    msg_.accepted = std::move(arg);
    return Init_DualArm_SendGoal_Response_stamp(msg_);
  }

private:
  ::g1_interfaces::action::DualArm_SendGoal_Response msg_;
};

}  // namespace builder

}  // namespace action

template<typename MessageType>
auto build();

template<>
inline
auto build<::g1_interfaces::action::DualArm_SendGoal_Response>()
{
  return g1_interfaces::action::builder::Init_DualArm_SendGoal_Response_accepted();
}

}  // namespace g1_interfaces


namespace g1_interfaces
{

namespace action
{

namespace builder
{

class Init_DualArm_GetResult_Request_goal_id
{
public:
  Init_DualArm_GetResult_Request_goal_id()
  : msg_(::rosidl_runtime_cpp::MessageInitialization::SKIP)
  {}
  ::g1_interfaces::action::DualArm_GetResult_Request goal_id(::g1_interfaces::action::DualArm_GetResult_Request::_goal_id_type arg)
  {
    msg_.goal_id = std::move(arg);
    return std::move(msg_);
  }

private:
  ::g1_interfaces::action::DualArm_GetResult_Request msg_;
};

}  // namespace builder

}  // namespace action

template<typename MessageType>
auto build();

template<>
inline
auto build<::g1_interfaces::action::DualArm_GetResult_Request>()
{
  return g1_interfaces::action::builder::Init_DualArm_GetResult_Request_goal_id();
}

}  // namespace g1_interfaces


namespace g1_interfaces
{

namespace action
{

namespace builder
{

class Init_DualArm_GetResult_Response_result
{
public:
  explicit Init_DualArm_GetResult_Response_result(::g1_interfaces::action::DualArm_GetResult_Response & msg)
  : msg_(msg)
  {}
  ::g1_interfaces::action::DualArm_GetResult_Response result(::g1_interfaces::action::DualArm_GetResult_Response::_result_type arg)
  {
    msg_.result = std::move(arg);
    return std::move(msg_);
  }

private:
  ::g1_interfaces::action::DualArm_GetResult_Response msg_;
};

class Init_DualArm_GetResult_Response_status
{
public:
  Init_DualArm_GetResult_Response_status()
  : msg_(::rosidl_runtime_cpp::MessageInitialization::SKIP)
  {}
  Init_DualArm_GetResult_Response_result status(::g1_interfaces::action::DualArm_GetResult_Response::_status_type arg)
  {
    msg_.status = std::move(arg);
    return Init_DualArm_GetResult_Response_result(msg_);
  }

private:
  ::g1_interfaces::action::DualArm_GetResult_Response msg_;
};

}  // namespace builder

}  // namespace action

template<typename MessageType>
auto build();

template<>
inline
auto build<::g1_interfaces::action::DualArm_GetResult_Response>()
{
  return g1_interfaces::action::builder::Init_DualArm_GetResult_Response_status();
}

}  // namespace g1_interfaces


namespace g1_interfaces
{

namespace action
{

namespace builder
{

class Init_DualArm_FeedbackMessage_feedback
{
public:
  explicit Init_DualArm_FeedbackMessage_feedback(::g1_interfaces::action::DualArm_FeedbackMessage & msg)
  : msg_(msg)
  {}
  ::g1_interfaces::action::DualArm_FeedbackMessage feedback(::g1_interfaces::action::DualArm_FeedbackMessage::_feedback_type arg)
  {
    msg_.feedback = std::move(arg);
    return std::move(msg_);
  }

private:
  ::g1_interfaces::action::DualArm_FeedbackMessage msg_;
};

class Init_DualArm_FeedbackMessage_goal_id
{
public:
  Init_DualArm_FeedbackMessage_goal_id()
  : msg_(::rosidl_runtime_cpp::MessageInitialization::SKIP)
  {}
  Init_DualArm_FeedbackMessage_feedback goal_id(::g1_interfaces::action::DualArm_FeedbackMessage::_goal_id_type arg)
  {
    msg_.goal_id = std::move(arg);
    return Init_DualArm_FeedbackMessage_feedback(msg_);
  }

private:
  ::g1_interfaces::action::DualArm_FeedbackMessage msg_;
};

}  // namespace builder

}  // namespace action

template<typename MessageType>
auto build();

template<>
inline
auto build<::g1_interfaces::action::DualArm_FeedbackMessage>()
{
  return g1_interfaces::action::builder::Init_DualArm_FeedbackMessage_goal_id();
}

}  // namespace g1_interfaces

#endif  // G1_INTERFACES__ACTION__DETAIL__DUAL_ARM__BUILDER_HPP_
