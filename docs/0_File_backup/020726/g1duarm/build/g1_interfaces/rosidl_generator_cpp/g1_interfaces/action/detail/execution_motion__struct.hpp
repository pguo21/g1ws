// generated from rosidl_generator_cpp/resource/idl__struct.hpp.em
// with input from g1_interfaces:action/ExecutionMotion.idl
// generated code does not contain a copyright notice

#ifndef G1_INTERFACES__ACTION__DETAIL__EXECUTION_MOTION__STRUCT_HPP_
#define G1_INTERFACES__ACTION__DETAIL__EXECUTION_MOTION__STRUCT_HPP_

#include <algorithm>
#include <array>
#include <cstdint>
#include <memory>
#include <string>
#include <vector>

#include "rosidl_runtime_cpp/bounded_vector.hpp"
#include "rosidl_runtime_cpp/message_initialization.hpp"


// Include directives for member types
// Member 'header_a'
// Member 'header_b'
#include "std_msgs/msg/detail/header__struct.hpp"
// Member 'plan_info_a'
// Member 'plan_info_b'
#include "g1_interfaces/msg/detail/plan_one_info__struct.hpp"

#ifndef _WIN32
# define DEPRECATED__g1_interfaces__action__ExecutionMotion_Goal __attribute__((deprecated))
#else
# define DEPRECATED__g1_interfaces__action__ExecutionMotion_Goal __declspec(deprecated)
#endif

namespace g1_interfaces
{

namespace action
{

// message struct
template<class ContainerAllocator>
struct ExecutionMotion_Goal_
{
  using Type = ExecutionMotion_Goal_<ContainerAllocator>;

  explicit ExecutionMotion_Goal_(rosidl_runtime_cpp::MessageInitialization _init = rosidl_runtime_cpp::MessageInitialization::ALL)
  : header_a(_init),
    plan_info_a(_init),
    header_b(_init),
    plan_info_b(_init)
  {
    if (rosidl_runtime_cpp::MessageInitialization::ALL == _init ||
      rosidl_runtime_cpp::MessageInitialization::ZERO == _init)
    {
      this->arm_num = "";
    }
  }

  explicit ExecutionMotion_Goal_(const ContainerAllocator & _alloc, rosidl_runtime_cpp::MessageInitialization _init = rosidl_runtime_cpp::MessageInitialization::ALL)
  : arm_num(_alloc),
    header_a(_alloc, _init),
    plan_info_a(_alloc, _init),
    header_b(_alloc, _init),
    plan_info_b(_alloc, _init)
  {
    if (rosidl_runtime_cpp::MessageInitialization::ALL == _init ||
      rosidl_runtime_cpp::MessageInitialization::ZERO == _init)
    {
      this->arm_num = "";
    }
  }

  // field types and members
  using _arm_num_type =
    std::basic_string<char, std::char_traits<char>, typename std::allocator_traits<ContainerAllocator>::template rebind_alloc<char>>;
  _arm_num_type arm_num;
  using _header_a_type =
    std_msgs::msg::Header_<ContainerAllocator>;
  _header_a_type header_a;
  using _plan_info_a_type =
    g1_interfaces::msg::PlanOneInfo_<ContainerAllocator>;
  _plan_info_a_type plan_info_a;
  using _header_b_type =
    std_msgs::msg::Header_<ContainerAllocator>;
  _header_b_type header_b;
  using _plan_info_b_type =
    g1_interfaces::msg::PlanOneInfo_<ContainerAllocator>;
  _plan_info_b_type plan_info_b;

  // setters for named parameter idiom
  Type & set__arm_num(
    const std::basic_string<char, std::char_traits<char>, typename std::allocator_traits<ContainerAllocator>::template rebind_alloc<char>> & _arg)
  {
    this->arm_num = _arg;
    return *this;
  }
  Type & set__header_a(
    const std_msgs::msg::Header_<ContainerAllocator> & _arg)
  {
    this->header_a = _arg;
    return *this;
  }
  Type & set__plan_info_a(
    const g1_interfaces::msg::PlanOneInfo_<ContainerAllocator> & _arg)
  {
    this->plan_info_a = _arg;
    return *this;
  }
  Type & set__header_b(
    const std_msgs::msg::Header_<ContainerAllocator> & _arg)
  {
    this->header_b = _arg;
    return *this;
  }
  Type & set__plan_info_b(
    const g1_interfaces::msg::PlanOneInfo_<ContainerAllocator> & _arg)
  {
    this->plan_info_b = _arg;
    return *this;
  }

  // constant declarations

  // pointer types
  using RawPtr =
    g1_interfaces::action::ExecutionMotion_Goal_<ContainerAllocator> *;
  using ConstRawPtr =
    const g1_interfaces::action::ExecutionMotion_Goal_<ContainerAllocator> *;
  using SharedPtr =
    std::shared_ptr<g1_interfaces::action::ExecutionMotion_Goal_<ContainerAllocator>>;
  using ConstSharedPtr =
    std::shared_ptr<g1_interfaces::action::ExecutionMotion_Goal_<ContainerAllocator> const>;

  template<typename Deleter = std::default_delete<
      g1_interfaces::action::ExecutionMotion_Goal_<ContainerAllocator>>>
  using UniquePtrWithDeleter =
    std::unique_ptr<g1_interfaces::action::ExecutionMotion_Goal_<ContainerAllocator>, Deleter>;

  using UniquePtr = UniquePtrWithDeleter<>;

  template<typename Deleter = std::default_delete<
      g1_interfaces::action::ExecutionMotion_Goal_<ContainerAllocator>>>
  using ConstUniquePtrWithDeleter =
    std::unique_ptr<g1_interfaces::action::ExecutionMotion_Goal_<ContainerAllocator> const, Deleter>;
  using ConstUniquePtr = ConstUniquePtrWithDeleter<>;

  using WeakPtr =
    std::weak_ptr<g1_interfaces::action::ExecutionMotion_Goal_<ContainerAllocator>>;
  using ConstWeakPtr =
    std::weak_ptr<g1_interfaces::action::ExecutionMotion_Goal_<ContainerAllocator> const>;

  // pointer types similar to ROS 1, use SharedPtr / ConstSharedPtr instead
  // NOTE: Can't use 'using' here because GNU C++ can't parse attributes properly
  typedef DEPRECATED__g1_interfaces__action__ExecutionMotion_Goal
    std::shared_ptr<g1_interfaces::action::ExecutionMotion_Goal_<ContainerAllocator>>
    Ptr;
  typedef DEPRECATED__g1_interfaces__action__ExecutionMotion_Goal
    std::shared_ptr<g1_interfaces::action::ExecutionMotion_Goal_<ContainerAllocator> const>
    ConstPtr;

  // comparison operators
  bool operator==(const ExecutionMotion_Goal_ & other) const
  {
    if (this->arm_num != other.arm_num) {
      return false;
    }
    if (this->header_a != other.header_a) {
      return false;
    }
    if (this->plan_info_a != other.plan_info_a) {
      return false;
    }
    if (this->header_b != other.header_b) {
      return false;
    }
    if (this->plan_info_b != other.plan_info_b) {
      return false;
    }
    return true;
  }
  bool operator!=(const ExecutionMotion_Goal_ & other) const
  {
    return !this->operator==(other);
  }
};  // struct ExecutionMotion_Goal_

// alias to use template instance with default allocator
using ExecutionMotion_Goal =
  g1_interfaces::action::ExecutionMotion_Goal_<std::allocator<void>>;

// constant definitions

}  // namespace action

}  // namespace g1_interfaces


// Include directives for member types
// Member 'header_a'
// Member 'header_b'
// already included above
// #include "std_msgs/msg/detail/header__struct.hpp"
// Member 'execute_msg_a'
// Member 'execute_msg_b'
#include "g1_interfaces/msg/detail/execute_msg__struct.hpp"

#ifndef _WIN32
# define DEPRECATED__g1_interfaces__action__ExecutionMotion_Result __attribute__((deprecated))
#else
# define DEPRECATED__g1_interfaces__action__ExecutionMotion_Result __declspec(deprecated)
#endif

namespace g1_interfaces
{

namespace action
{

// message struct
template<class ContainerAllocator>
struct ExecutionMotion_Result_
{
  using Type = ExecutionMotion_Result_<ContainerAllocator>;

  explicit ExecutionMotion_Result_(rosidl_runtime_cpp::MessageInitialization _init = rosidl_runtime_cpp::MessageInitialization::ALL)
  : header_a(_init),
    execute_msg_a(_init),
    header_b(_init),
    execute_msg_b(_init)
  {
    (void)_init;
  }

  explicit ExecutionMotion_Result_(const ContainerAllocator & _alloc, rosidl_runtime_cpp::MessageInitialization _init = rosidl_runtime_cpp::MessageInitialization::ALL)
  : header_a(_alloc, _init),
    execute_msg_a(_alloc, _init),
    header_b(_alloc, _init),
    execute_msg_b(_alloc, _init)
  {
    (void)_init;
  }

  // field types and members
  using _header_a_type =
    std_msgs::msg::Header_<ContainerAllocator>;
  _header_a_type header_a;
  using _execute_msg_a_type =
    g1_interfaces::msg::ExecuteMsg_<ContainerAllocator>;
  _execute_msg_a_type execute_msg_a;
  using _header_b_type =
    std_msgs::msg::Header_<ContainerAllocator>;
  _header_b_type header_b;
  using _execute_msg_b_type =
    g1_interfaces::msg::ExecuteMsg_<ContainerAllocator>;
  _execute_msg_b_type execute_msg_b;

  // setters for named parameter idiom
  Type & set__header_a(
    const std_msgs::msg::Header_<ContainerAllocator> & _arg)
  {
    this->header_a = _arg;
    return *this;
  }
  Type & set__execute_msg_a(
    const g1_interfaces::msg::ExecuteMsg_<ContainerAllocator> & _arg)
  {
    this->execute_msg_a = _arg;
    return *this;
  }
  Type & set__header_b(
    const std_msgs::msg::Header_<ContainerAllocator> & _arg)
  {
    this->header_b = _arg;
    return *this;
  }
  Type & set__execute_msg_b(
    const g1_interfaces::msg::ExecuteMsg_<ContainerAllocator> & _arg)
  {
    this->execute_msg_b = _arg;
    return *this;
  }

  // constant declarations

  // pointer types
  using RawPtr =
    g1_interfaces::action::ExecutionMotion_Result_<ContainerAllocator> *;
  using ConstRawPtr =
    const g1_interfaces::action::ExecutionMotion_Result_<ContainerAllocator> *;
  using SharedPtr =
    std::shared_ptr<g1_interfaces::action::ExecutionMotion_Result_<ContainerAllocator>>;
  using ConstSharedPtr =
    std::shared_ptr<g1_interfaces::action::ExecutionMotion_Result_<ContainerAllocator> const>;

  template<typename Deleter = std::default_delete<
      g1_interfaces::action::ExecutionMotion_Result_<ContainerAllocator>>>
  using UniquePtrWithDeleter =
    std::unique_ptr<g1_interfaces::action::ExecutionMotion_Result_<ContainerAllocator>, Deleter>;

  using UniquePtr = UniquePtrWithDeleter<>;

  template<typename Deleter = std::default_delete<
      g1_interfaces::action::ExecutionMotion_Result_<ContainerAllocator>>>
  using ConstUniquePtrWithDeleter =
    std::unique_ptr<g1_interfaces::action::ExecutionMotion_Result_<ContainerAllocator> const, Deleter>;
  using ConstUniquePtr = ConstUniquePtrWithDeleter<>;

  using WeakPtr =
    std::weak_ptr<g1_interfaces::action::ExecutionMotion_Result_<ContainerAllocator>>;
  using ConstWeakPtr =
    std::weak_ptr<g1_interfaces::action::ExecutionMotion_Result_<ContainerAllocator> const>;

  // pointer types similar to ROS 1, use SharedPtr / ConstSharedPtr instead
  // NOTE: Can't use 'using' here because GNU C++ can't parse attributes properly
  typedef DEPRECATED__g1_interfaces__action__ExecutionMotion_Result
    std::shared_ptr<g1_interfaces::action::ExecutionMotion_Result_<ContainerAllocator>>
    Ptr;
  typedef DEPRECATED__g1_interfaces__action__ExecutionMotion_Result
    std::shared_ptr<g1_interfaces::action::ExecutionMotion_Result_<ContainerAllocator> const>
    ConstPtr;

  // comparison operators
  bool operator==(const ExecutionMotion_Result_ & other) const
  {
    if (this->header_a != other.header_a) {
      return false;
    }
    if (this->execute_msg_a != other.execute_msg_a) {
      return false;
    }
    if (this->header_b != other.header_b) {
      return false;
    }
    if (this->execute_msg_b != other.execute_msg_b) {
      return false;
    }
    return true;
  }
  bool operator!=(const ExecutionMotion_Result_ & other) const
  {
    return !this->operator==(other);
  }
};  // struct ExecutionMotion_Result_

// alias to use template instance with default allocator
using ExecutionMotion_Result =
  g1_interfaces::action::ExecutionMotion_Result_<std::allocator<void>>;

// constant definitions

}  // namespace action

}  // namespace g1_interfaces


// Include directives for member types
// Member 'header_a'
// Member 'header_b'
// already included above
// #include "std_msgs/msg/detail/header__struct.hpp"
// Member 'action_info_a'
// Member 'action_info_b'
#include "g1_interfaces/msg/detail/action_info__struct.hpp"
// Member 'action_comp_a'
// Member 'action_comp_b'
#include "g1_interfaces/msg/detail/action_comp__struct.hpp"
// Member 'execute_status_a'
// Member 'execute_status_b'
#include "g1_interfaces/msg/detail/execute_status__struct.hpp"

#ifndef _WIN32
# define DEPRECATED__g1_interfaces__action__ExecutionMotion_Feedback __attribute__((deprecated))
#else
# define DEPRECATED__g1_interfaces__action__ExecutionMotion_Feedback __declspec(deprecated)
#endif

namespace g1_interfaces
{

namespace action
{

// message struct
template<class ContainerAllocator>
struct ExecutionMotion_Feedback_
{
  using Type = ExecutionMotion_Feedback_<ContainerAllocator>;

  explicit ExecutionMotion_Feedback_(rosidl_runtime_cpp::MessageInitialization _init = rosidl_runtime_cpp::MessageInitialization::ALL)
  : header_a(_init),
    action_info_a(_init),
    action_comp_a(_init),
    execute_status_a(_init),
    header_b(_init),
    action_info_b(_init),
    action_comp_b(_init),
    execute_status_b(_init)
  {
    (void)_init;
  }

  explicit ExecutionMotion_Feedback_(const ContainerAllocator & _alloc, rosidl_runtime_cpp::MessageInitialization _init = rosidl_runtime_cpp::MessageInitialization::ALL)
  : header_a(_alloc, _init),
    action_info_a(_alloc, _init),
    action_comp_a(_alloc, _init),
    execute_status_a(_alloc, _init),
    header_b(_alloc, _init),
    action_info_b(_alloc, _init),
    action_comp_b(_alloc, _init),
    execute_status_b(_alloc, _init)
  {
    (void)_init;
  }

  // field types and members
  using _header_a_type =
    std_msgs::msg::Header_<ContainerAllocator>;
  _header_a_type header_a;
  using _action_info_a_type =
    g1_interfaces::msg::ActionInfo_<ContainerAllocator>;
  _action_info_a_type action_info_a;
  using _action_comp_a_type =
    g1_interfaces::msg::ActionComp_<ContainerAllocator>;
  _action_comp_a_type action_comp_a;
  using _execute_status_a_type =
    g1_interfaces::msg::ExecuteStatus_<ContainerAllocator>;
  _execute_status_a_type execute_status_a;
  using _header_b_type =
    std_msgs::msg::Header_<ContainerAllocator>;
  _header_b_type header_b;
  using _action_info_b_type =
    g1_interfaces::msg::ActionInfo_<ContainerAllocator>;
  _action_info_b_type action_info_b;
  using _action_comp_b_type =
    g1_interfaces::msg::ActionComp_<ContainerAllocator>;
  _action_comp_b_type action_comp_b;
  using _execute_status_b_type =
    g1_interfaces::msg::ExecuteStatus_<ContainerAllocator>;
  _execute_status_b_type execute_status_b;

  // setters for named parameter idiom
  Type & set__header_a(
    const std_msgs::msg::Header_<ContainerAllocator> & _arg)
  {
    this->header_a = _arg;
    return *this;
  }
  Type & set__action_info_a(
    const g1_interfaces::msg::ActionInfo_<ContainerAllocator> & _arg)
  {
    this->action_info_a = _arg;
    return *this;
  }
  Type & set__action_comp_a(
    const g1_interfaces::msg::ActionComp_<ContainerAllocator> & _arg)
  {
    this->action_comp_a = _arg;
    return *this;
  }
  Type & set__execute_status_a(
    const g1_interfaces::msg::ExecuteStatus_<ContainerAllocator> & _arg)
  {
    this->execute_status_a = _arg;
    return *this;
  }
  Type & set__header_b(
    const std_msgs::msg::Header_<ContainerAllocator> & _arg)
  {
    this->header_b = _arg;
    return *this;
  }
  Type & set__action_info_b(
    const g1_interfaces::msg::ActionInfo_<ContainerAllocator> & _arg)
  {
    this->action_info_b = _arg;
    return *this;
  }
  Type & set__action_comp_b(
    const g1_interfaces::msg::ActionComp_<ContainerAllocator> & _arg)
  {
    this->action_comp_b = _arg;
    return *this;
  }
  Type & set__execute_status_b(
    const g1_interfaces::msg::ExecuteStatus_<ContainerAllocator> & _arg)
  {
    this->execute_status_b = _arg;
    return *this;
  }

  // constant declarations

  // pointer types
  using RawPtr =
    g1_interfaces::action::ExecutionMotion_Feedback_<ContainerAllocator> *;
  using ConstRawPtr =
    const g1_interfaces::action::ExecutionMotion_Feedback_<ContainerAllocator> *;
  using SharedPtr =
    std::shared_ptr<g1_interfaces::action::ExecutionMotion_Feedback_<ContainerAllocator>>;
  using ConstSharedPtr =
    std::shared_ptr<g1_interfaces::action::ExecutionMotion_Feedback_<ContainerAllocator> const>;

  template<typename Deleter = std::default_delete<
      g1_interfaces::action::ExecutionMotion_Feedback_<ContainerAllocator>>>
  using UniquePtrWithDeleter =
    std::unique_ptr<g1_interfaces::action::ExecutionMotion_Feedback_<ContainerAllocator>, Deleter>;

  using UniquePtr = UniquePtrWithDeleter<>;

  template<typename Deleter = std::default_delete<
      g1_interfaces::action::ExecutionMotion_Feedback_<ContainerAllocator>>>
  using ConstUniquePtrWithDeleter =
    std::unique_ptr<g1_interfaces::action::ExecutionMotion_Feedback_<ContainerAllocator> const, Deleter>;
  using ConstUniquePtr = ConstUniquePtrWithDeleter<>;

  using WeakPtr =
    std::weak_ptr<g1_interfaces::action::ExecutionMotion_Feedback_<ContainerAllocator>>;
  using ConstWeakPtr =
    std::weak_ptr<g1_interfaces::action::ExecutionMotion_Feedback_<ContainerAllocator> const>;

  // pointer types similar to ROS 1, use SharedPtr / ConstSharedPtr instead
  // NOTE: Can't use 'using' here because GNU C++ can't parse attributes properly
  typedef DEPRECATED__g1_interfaces__action__ExecutionMotion_Feedback
    std::shared_ptr<g1_interfaces::action::ExecutionMotion_Feedback_<ContainerAllocator>>
    Ptr;
  typedef DEPRECATED__g1_interfaces__action__ExecutionMotion_Feedback
    std::shared_ptr<g1_interfaces::action::ExecutionMotion_Feedback_<ContainerAllocator> const>
    ConstPtr;

  // comparison operators
  bool operator==(const ExecutionMotion_Feedback_ & other) const
  {
    if (this->header_a != other.header_a) {
      return false;
    }
    if (this->action_info_a != other.action_info_a) {
      return false;
    }
    if (this->action_comp_a != other.action_comp_a) {
      return false;
    }
    if (this->execute_status_a != other.execute_status_a) {
      return false;
    }
    if (this->header_b != other.header_b) {
      return false;
    }
    if (this->action_info_b != other.action_info_b) {
      return false;
    }
    if (this->action_comp_b != other.action_comp_b) {
      return false;
    }
    if (this->execute_status_b != other.execute_status_b) {
      return false;
    }
    return true;
  }
  bool operator!=(const ExecutionMotion_Feedback_ & other) const
  {
    return !this->operator==(other);
  }
};  // struct ExecutionMotion_Feedback_

// alias to use template instance with default allocator
using ExecutionMotion_Feedback =
  g1_interfaces::action::ExecutionMotion_Feedback_<std::allocator<void>>;

// constant definitions

}  // namespace action

}  // namespace g1_interfaces


// Include directives for member types
// Member 'goal_id'
#include "unique_identifier_msgs/msg/detail/uuid__struct.hpp"
// Member 'goal'
#include "g1_interfaces/action/detail/execution_motion__struct.hpp"

#ifndef _WIN32
# define DEPRECATED__g1_interfaces__action__ExecutionMotion_SendGoal_Request __attribute__((deprecated))
#else
# define DEPRECATED__g1_interfaces__action__ExecutionMotion_SendGoal_Request __declspec(deprecated)
#endif

namespace g1_interfaces
{

namespace action
{

// message struct
template<class ContainerAllocator>
struct ExecutionMotion_SendGoal_Request_
{
  using Type = ExecutionMotion_SendGoal_Request_<ContainerAllocator>;

  explicit ExecutionMotion_SendGoal_Request_(rosidl_runtime_cpp::MessageInitialization _init = rosidl_runtime_cpp::MessageInitialization::ALL)
  : goal_id(_init),
    goal(_init)
  {
    (void)_init;
  }

  explicit ExecutionMotion_SendGoal_Request_(const ContainerAllocator & _alloc, rosidl_runtime_cpp::MessageInitialization _init = rosidl_runtime_cpp::MessageInitialization::ALL)
  : goal_id(_alloc, _init),
    goal(_alloc, _init)
  {
    (void)_init;
  }

  // field types and members
  using _goal_id_type =
    unique_identifier_msgs::msg::UUID_<ContainerAllocator>;
  _goal_id_type goal_id;
  using _goal_type =
    g1_interfaces::action::ExecutionMotion_Goal_<ContainerAllocator>;
  _goal_type goal;

  // setters for named parameter idiom
  Type & set__goal_id(
    const unique_identifier_msgs::msg::UUID_<ContainerAllocator> & _arg)
  {
    this->goal_id = _arg;
    return *this;
  }
  Type & set__goal(
    const g1_interfaces::action::ExecutionMotion_Goal_<ContainerAllocator> & _arg)
  {
    this->goal = _arg;
    return *this;
  }

  // constant declarations

  // pointer types
  using RawPtr =
    g1_interfaces::action::ExecutionMotion_SendGoal_Request_<ContainerAllocator> *;
  using ConstRawPtr =
    const g1_interfaces::action::ExecutionMotion_SendGoal_Request_<ContainerAllocator> *;
  using SharedPtr =
    std::shared_ptr<g1_interfaces::action::ExecutionMotion_SendGoal_Request_<ContainerAllocator>>;
  using ConstSharedPtr =
    std::shared_ptr<g1_interfaces::action::ExecutionMotion_SendGoal_Request_<ContainerAllocator> const>;

  template<typename Deleter = std::default_delete<
      g1_interfaces::action::ExecutionMotion_SendGoal_Request_<ContainerAllocator>>>
  using UniquePtrWithDeleter =
    std::unique_ptr<g1_interfaces::action::ExecutionMotion_SendGoal_Request_<ContainerAllocator>, Deleter>;

  using UniquePtr = UniquePtrWithDeleter<>;

  template<typename Deleter = std::default_delete<
      g1_interfaces::action::ExecutionMotion_SendGoal_Request_<ContainerAllocator>>>
  using ConstUniquePtrWithDeleter =
    std::unique_ptr<g1_interfaces::action::ExecutionMotion_SendGoal_Request_<ContainerAllocator> const, Deleter>;
  using ConstUniquePtr = ConstUniquePtrWithDeleter<>;

  using WeakPtr =
    std::weak_ptr<g1_interfaces::action::ExecutionMotion_SendGoal_Request_<ContainerAllocator>>;
  using ConstWeakPtr =
    std::weak_ptr<g1_interfaces::action::ExecutionMotion_SendGoal_Request_<ContainerAllocator> const>;

  // pointer types similar to ROS 1, use SharedPtr / ConstSharedPtr instead
  // NOTE: Can't use 'using' here because GNU C++ can't parse attributes properly
  typedef DEPRECATED__g1_interfaces__action__ExecutionMotion_SendGoal_Request
    std::shared_ptr<g1_interfaces::action::ExecutionMotion_SendGoal_Request_<ContainerAllocator>>
    Ptr;
  typedef DEPRECATED__g1_interfaces__action__ExecutionMotion_SendGoal_Request
    std::shared_ptr<g1_interfaces::action::ExecutionMotion_SendGoal_Request_<ContainerAllocator> const>
    ConstPtr;

  // comparison operators
  bool operator==(const ExecutionMotion_SendGoal_Request_ & other) const
  {
    if (this->goal_id != other.goal_id) {
      return false;
    }
    if (this->goal != other.goal) {
      return false;
    }
    return true;
  }
  bool operator!=(const ExecutionMotion_SendGoal_Request_ & other) const
  {
    return !this->operator==(other);
  }
};  // struct ExecutionMotion_SendGoal_Request_

// alias to use template instance with default allocator
using ExecutionMotion_SendGoal_Request =
  g1_interfaces::action::ExecutionMotion_SendGoal_Request_<std::allocator<void>>;

// constant definitions

}  // namespace action

}  // namespace g1_interfaces


// Include directives for member types
// Member 'stamp'
#include "builtin_interfaces/msg/detail/time__struct.hpp"

#ifndef _WIN32
# define DEPRECATED__g1_interfaces__action__ExecutionMotion_SendGoal_Response __attribute__((deprecated))
#else
# define DEPRECATED__g1_interfaces__action__ExecutionMotion_SendGoal_Response __declspec(deprecated)
#endif

namespace g1_interfaces
{

namespace action
{

// message struct
template<class ContainerAllocator>
struct ExecutionMotion_SendGoal_Response_
{
  using Type = ExecutionMotion_SendGoal_Response_<ContainerAllocator>;

  explicit ExecutionMotion_SendGoal_Response_(rosidl_runtime_cpp::MessageInitialization _init = rosidl_runtime_cpp::MessageInitialization::ALL)
  : stamp(_init)
  {
    if (rosidl_runtime_cpp::MessageInitialization::ALL == _init ||
      rosidl_runtime_cpp::MessageInitialization::ZERO == _init)
    {
      this->accepted = false;
    }
  }

  explicit ExecutionMotion_SendGoal_Response_(const ContainerAllocator & _alloc, rosidl_runtime_cpp::MessageInitialization _init = rosidl_runtime_cpp::MessageInitialization::ALL)
  : stamp(_alloc, _init)
  {
    if (rosidl_runtime_cpp::MessageInitialization::ALL == _init ||
      rosidl_runtime_cpp::MessageInitialization::ZERO == _init)
    {
      this->accepted = false;
    }
  }

  // field types and members
  using _accepted_type =
    bool;
  _accepted_type accepted;
  using _stamp_type =
    builtin_interfaces::msg::Time_<ContainerAllocator>;
  _stamp_type stamp;

  // setters for named parameter idiom
  Type & set__accepted(
    const bool & _arg)
  {
    this->accepted = _arg;
    return *this;
  }
  Type & set__stamp(
    const builtin_interfaces::msg::Time_<ContainerAllocator> & _arg)
  {
    this->stamp = _arg;
    return *this;
  }

  // constant declarations

  // pointer types
  using RawPtr =
    g1_interfaces::action::ExecutionMotion_SendGoal_Response_<ContainerAllocator> *;
  using ConstRawPtr =
    const g1_interfaces::action::ExecutionMotion_SendGoal_Response_<ContainerAllocator> *;
  using SharedPtr =
    std::shared_ptr<g1_interfaces::action::ExecutionMotion_SendGoal_Response_<ContainerAllocator>>;
  using ConstSharedPtr =
    std::shared_ptr<g1_interfaces::action::ExecutionMotion_SendGoal_Response_<ContainerAllocator> const>;

  template<typename Deleter = std::default_delete<
      g1_interfaces::action::ExecutionMotion_SendGoal_Response_<ContainerAllocator>>>
  using UniquePtrWithDeleter =
    std::unique_ptr<g1_interfaces::action::ExecutionMotion_SendGoal_Response_<ContainerAllocator>, Deleter>;

  using UniquePtr = UniquePtrWithDeleter<>;

  template<typename Deleter = std::default_delete<
      g1_interfaces::action::ExecutionMotion_SendGoal_Response_<ContainerAllocator>>>
  using ConstUniquePtrWithDeleter =
    std::unique_ptr<g1_interfaces::action::ExecutionMotion_SendGoal_Response_<ContainerAllocator> const, Deleter>;
  using ConstUniquePtr = ConstUniquePtrWithDeleter<>;

  using WeakPtr =
    std::weak_ptr<g1_interfaces::action::ExecutionMotion_SendGoal_Response_<ContainerAllocator>>;
  using ConstWeakPtr =
    std::weak_ptr<g1_interfaces::action::ExecutionMotion_SendGoal_Response_<ContainerAllocator> const>;

  // pointer types similar to ROS 1, use SharedPtr / ConstSharedPtr instead
  // NOTE: Can't use 'using' here because GNU C++ can't parse attributes properly
  typedef DEPRECATED__g1_interfaces__action__ExecutionMotion_SendGoal_Response
    std::shared_ptr<g1_interfaces::action::ExecutionMotion_SendGoal_Response_<ContainerAllocator>>
    Ptr;
  typedef DEPRECATED__g1_interfaces__action__ExecutionMotion_SendGoal_Response
    std::shared_ptr<g1_interfaces::action::ExecutionMotion_SendGoal_Response_<ContainerAllocator> const>
    ConstPtr;

  // comparison operators
  bool operator==(const ExecutionMotion_SendGoal_Response_ & other) const
  {
    if (this->accepted != other.accepted) {
      return false;
    }
    if (this->stamp != other.stamp) {
      return false;
    }
    return true;
  }
  bool operator!=(const ExecutionMotion_SendGoal_Response_ & other) const
  {
    return !this->operator==(other);
  }
};  // struct ExecutionMotion_SendGoal_Response_

// alias to use template instance with default allocator
using ExecutionMotion_SendGoal_Response =
  g1_interfaces::action::ExecutionMotion_SendGoal_Response_<std::allocator<void>>;

// constant definitions

}  // namespace action

}  // namespace g1_interfaces

namespace g1_interfaces
{

namespace action
{

struct ExecutionMotion_SendGoal
{
  using Request = g1_interfaces::action::ExecutionMotion_SendGoal_Request;
  using Response = g1_interfaces::action::ExecutionMotion_SendGoal_Response;
};

}  // namespace action

}  // namespace g1_interfaces


// Include directives for member types
// Member 'goal_id'
// already included above
// #include "unique_identifier_msgs/msg/detail/uuid__struct.hpp"

#ifndef _WIN32
# define DEPRECATED__g1_interfaces__action__ExecutionMotion_GetResult_Request __attribute__((deprecated))
#else
# define DEPRECATED__g1_interfaces__action__ExecutionMotion_GetResult_Request __declspec(deprecated)
#endif

namespace g1_interfaces
{

namespace action
{

// message struct
template<class ContainerAllocator>
struct ExecutionMotion_GetResult_Request_
{
  using Type = ExecutionMotion_GetResult_Request_<ContainerAllocator>;

  explicit ExecutionMotion_GetResult_Request_(rosidl_runtime_cpp::MessageInitialization _init = rosidl_runtime_cpp::MessageInitialization::ALL)
  : goal_id(_init)
  {
    (void)_init;
  }

  explicit ExecutionMotion_GetResult_Request_(const ContainerAllocator & _alloc, rosidl_runtime_cpp::MessageInitialization _init = rosidl_runtime_cpp::MessageInitialization::ALL)
  : goal_id(_alloc, _init)
  {
    (void)_init;
  }

  // field types and members
  using _goal_id_type =
    unique_identifier_msgs::msg::UUID_<ContainerAllocator>;
  _goal_id_type goal_id;

  // setters for named parameter idiom
  Type & set__goal_id(
    const unique_identifier_msgs::msg::UUID_<ContainerAllocator> & _arg)
  {
    this->goal_id = _arg;
    return *this;
  }

  // constant declarations

  // pointer types
  using RawPtr =
    g1_interfaces::action::ExecutionMotion_GetResult_Request_<ContainerAllocator> *;
  using ConstRawPtr =
    const g1_interfaces::action::ExecutionMotion_GetResult_Request_<ContainerAllocator> *;
  using SharedPtr =
    std::shared_ptr<g1_interfaces::action::ExecutionMotion_GetResult_Request_<ContainerAllocator>>;
  using ConstSharedPtr =
    std::shared_ptr<g1_interfaces::action::ExecutionMotion_GetResult_Request_<ContainerAllocator> const>;

  template<typename Deleter = std::default_delete<
      g1_interfaces::action::ExecutionMotion_GetResult_Request_<ContainerAllocator>>>
  using UniquePtrWithDeleter =
    std::unique_ptr<g1_interfaces::action::ExecutionMotion_GetResult_Request_<ContainerAllocator>, Deleter>;

  using UniquePtr = UniquePtrWithDeleter<>;

  template<typename Deleter = std::default_delete<
      g1_interfaces::action::ExecutionMotion_GetResult_Request_<ContainerAllocator>>>
  using ConstUniquePtrWithDeleter =
    std::unique_ptr<g1_interfaces::action::ExecutionMotion_GetResult_Request_<ContainerAllocator> const, Deleter>;
  using ConstUniquePtr = ConstUniquePtrWithDeleter<>;

  using WeakPtr =
    std::weak_ptr<g1_interfaces::action::ExecutionMotion_GetResult_Request_<ContainerAllocator>>;
  using ConstWeakPtr =
    std::weak_ptr<g1_interfaces::action::ExecutionMotion_GetResult_Request_<ContainerAllocator> const>;

  // pointer types similar to ROS 1, use SharedPtr / ConstSharedPtr instead
  // NOTE: Can't use 'using' here because GNU C++ can't parse attributes properly
  typedef DEPRECATED__g1_interfaces__action__ExecutionMotion_GetResult_Request
    std::shared_ptr<g1_interfaces::action::ExecutionMotion_GetResult_Request_<ContainerAllocator>>
    Ptr;
  typedef DEPRECATED__g1_interfaces__action__ExecutionMotion_GetResult_Request
    std::shared_ptr<g1_interfaces::action::ExecutionMotion_GetResult_Request_<ContainerAllocator> const>
    ConstPtr;

  // comparison operators
  bool operator==(const ExecutionMotion_GetResult_Request_ & other) const
  {
    if (this->goal_id != other.goal_id) {
      return false;
    }
    return true;
  }
  bool operator!=(const ExecutionMotion_GetResult_Request_ & other) const
  {
    return !this->operator==(other);
  }
};  // struct ExecutionMotion_GetResult_Request_

// alias to use template instance with default allocator
using ExecutionMotion_GetResult_Request =
  g1_interfaces::action::ExecutionMotion_GetResult_Request_<std::allocator<void>>;

// constant definitions

}  // namespace action

}  // namespace g1_interfaces


// Include directives for member types
// Member 'result'
// already included above
// #include "g1_interfaces/action/detail/execution_motion__struct.hpp"

#ifndef _WIN32
# define DEPRECATED__g1_interfaces__action__ExecutionMotion_GetResult_Response __attribute__((deprecated))
#else
# define DEPRECATED__g1_interfaces__action__ExecutionMotion_GetResult_Response __declspec(deprecated)
#endif

namespace g1_interfaces
{

namespace action
{

// message struct
template<class ContainerAllocator>
struct ExecutionMotion_GetResult_Response_
{
  using Type = ExecutionMotion_GetResult_Response_<ContainerAllocator>;

  explicit ExecutionMotion_GetResult_Response_(rosidl_runtime_cpp::MessageInitialization _init = rosidl_runtime_cpp::MessageInitialization::ALL)
  : result(_init)
  {
    if (rosidl_runtime_cpp::MessageInitialization::ALL == _init ||
      rosidl_runtime_cpp::MessageInitialization::ZERO == _init)
    {
      this->status = 0;
    }
  }

  explicit ExecutionMotion_GetResult_Response_(const ContainerAllocator & _alloc, rosidl_runtime_cpp::MessageInitialization _init = rosidl_runtime_cpp::MessageInitialization::ALL)
  : result(_alloc, _init)
  {
    if (rosidl_runtime_cpp::MessageInitialization::ALL == _init ||
      rosidl_runtime_cpp::MessageInitialization::ZERO == _init)
    {
      this->status = 0;
    }
  }

  // field types and members
  using _status_type =
    int8_t;
  _status_type status;
  using _result_type =
    g1_interfaces::action::ExecutionMotion_Result_<ContainerAllocator>;
  _result_type result;

  // setters for named parameter idiom
  Type & set__status(
    const int8_t & _arg)
  {
    this->status = _arg;
    return *this;
  }
  Type & set__result(
    const g1_interfaces::action::ExecutionMotion_Result_<ContainerAllocator> & _arg)
  {
    this->result = _arg;
    return *this;
  }

  // constant declarations

  // pointer types
  using RawPtr =
    g1_interfaces::action::ExecutionMotion_GetResult_Response_<ContainerAllocator> *;
  using ConstRawPtr =
    const g1_interfaces::action::ExecutionMotion_GetResult_Response_<ContainerAllocator> *;
  using SharedPtr =
    std::shared_ptr<g1_interfaces::action::ExecutionMotion_GetResult_Response_<ContainerAllocator>>;
  using ConstSharedPtr =
    std::shared_ptr<g1_interfaces::action::ExecutionMotion_GetResult_Response_<ContainerAllocator> const>;

  template<typename Deleter = std::default_delete<
      g1_interfaces::action::ExecutionMotion_GetResult_Response_<ContainerAllocator>>>
  using UniquePtrWithDeleter =
    std::unique_ptr<g1_interfaces::action::ExecutionMotion_GetResult_Response_<ContainerAllocator>, Deleter>;

  using UniquePtr = UniquePtrWithDeleter<>;

  template<typename Deleter = std::default_delete<
      g1_interfaces::action::ExecutionMotion_GetResult_Response_<ContainerAllocator>>>
  using ConstUniquePtrWithDeleter =
    std::unique_ptr<g1_interfaces::action::ExecutionMotion_GetResult_Response_<ContainerAllocator> const, Deleter>;
  using ConstUniquePtr = ConstUniquePtrWithDeleter<>;

  using WeakPtr =
    std::weak_ptr<g1_interfaces::action::ExecutionMotion_GetResult_Response_<ContainerAllocator>>;
  using ConstWeakPtr =
    std::weak_ptr<g1_interfaces::action::ExecutionMotion_GetResult_Response_<ContainerAllocator> const>;

  // pointer types similar to ROS 1, use SharedPtr / ConstSharedPtr instead
  // NOTE: Can't use 'using' here because GNU C++ can't parse attributes properly
  typedef DEPRECATED__g1_interfaces__action__ExecutionMotion_GetResult_Response
    std::shared_ptr<g1_interfaces::action::ExecutionMotion_GetResult_Response_<ContainerAllocator>>
    Ptr;
  typedef DEPRECATED__g1_interfaces__action__ExecutionMotion_GetResult_Response
    std::shared_ptr<g1_interfaces::action::ExecutionMotion_GetResult_Response_<ContainerAllocator> const>
    ConstPtr;

  // comparison operators
  bool operator==(const ExecutionMotion_GetResult_Response_ & other) const
  {
    if (this->status != other.status) {
      return false;
    }
    if (this->result != other.result) {
      return false;
    }
    return true;
  }
  bool operator!=(const ExecutionMotion_GetResult_Response_ & other) const
  {
    return !this->operator==(other);
  }
};  // struct ExecutionMotion_GetResult_Response_

// alias to use template instance with default allocator
using ExecutionMotion_GetResult_Response =
  g1_interfaces::action::ExecutionMotion_GetResult_Response_<std::allocator<void>>;

// constant definitions

}  // namespace action

}  // namespace g1_interfaces

namespace g1_interfaces
{

namespace action
{

struct ExecutionMotion_GetResult
{
  using Request = g1_interfaces::action::ExecutionMotion_GetResult_Request;
  using Response = g1_interfaces::action::ExecutionMotion_GetResult_Response;
};

}  // namespace action

}  // namespace g1_interfaces


// Include directives for member types
// Member 'goal_id'
// already included above
// #include "unique_identifier_msgs/msg/detail/uuid__struct.hpp"
// Member 'feedback'
// already included above
// #include "g1_interfaces/action/detail/execution_motion__struct.hpp"

#ifndef _WIN32
# define DEPRECATED__g1_interfaces__action__ExecutionMotion_FeedbackMessage __attribute__((deprecated))
#else
# define DEPRECATED__g1_interfaces__action__ExecutionMotion_FeedbackMessage __declspec(deprecated)
#endif

namespace g1_interfaces
{

namespace action
{

// message struct
template<class ContainerAllocator>
struct ExecutionMotion_FeedbackMessage_
{
  using Type = ExecutionMotion_FeedbackMessage_<ContainerAllocator>;

  explicit ExecutionMotion_FeedbackMessage_(rosidl_runtime_cpp::MessageInitialization _init = rosidl_runtime_cpp::MessageInitialization::ALL)
  : goal_id(_init),
    feedback(_init)
  {
    (void)_init;
  }

  explicit ExecutionMotion_FeedbackMessage_(const ContainerAllocator & _alloc, rosidl_runtime_cpp::MessageInitialization _init = rosidl_runtime_cpp::MessageInitialization::ALL)
  : goal_id(_alloc, _init),
    feedback(_alloc, _init)
  {
    (void)_init;
  }

  // field types and members
  using _goal_id_type =
    unique_identifier_msgs::msg::UUID_<ContainerAllocator>;
  _goal_id_type goal_id;
  using _feedback_type =
    g1_interfaces::action::ExecutionMotion_Feedback_<ContainerAllocator>;
  _feedback_type feedback;

  // setters for named parameter idiom
  Type & set__goal_id(
    const unique_identifier_msgs::msg::UUID_<ContainerAllocator> & _arg)
  {
    this->goal_id = _arg;
    return *this;
  }
  Type & set__feedback(
    const g1_interfaces::action::ExecutionMotion_Feedback_<ContainerAllocator> & _arg)
  {
    this->feedback = _arg;
    return *this;
  }

  // constant declarations

  // pointer types
  using RawPtr =
    g1_interfaces::action::ExecutionMotion_FeedbackMessage_<ContainerAllocator> *;
  using ConstRawPtr =
    const g1_interfaces::action::ExecutionMotion_FeedbackMessage_<ContainerAllocator> *;
  using SharedPtr =
    std::shared_ptr<g1_interfaces::action::ExecutionMotion_FeedbackMessage_<ContainerAllocator>>;
  using ConstSharedPtr =
    std::shared_ptr<g1_interfaces::action::ExecutionMotion_FeedbackMessage_<ContainerAllocator> const>;

  template<typename Deleter = std::default_delete<
      g1_interfaces::action::ExecutionMotion_FeedbackMessage_<ContainerAllocator>>>
  using UniquePtrWithDeleter =
    std::unique_ptr<g1_interfaces::action::ExecutionMotion_FeedbackMessage_<ContainerAllocator>, Deleter>;

  using UniquePtr = UniquePtrWithDeleter<>;

  template<typename Deleter = std::default_delete<
      g1_interfaces::action::ExecutionMotion_FeedbackMessage_<ContainerAllocator>>>
  using ConstUniquePtrWithDeleter =
    std::unique_ptr<g1_interfaces::action::ExecutionMotion_FeedbackMessage_<ContainerAllocator> const, Deleter>;
  using ConstUniquePtr = ConstUniquePtrWithDeleter<>;

  using WeakPtr =
    std::weak_ptr<g1_interfaces::action::ExecutionMotion_FeedbackMessage_<ContainerAllocator>>;
  using ConstWeakPtr =
    std::weak_ptr<g1_interfaces::action::ExecutionMotion_FeedbackMessage_<ContainerAllocator> const>;

  // pointer types similar to ROS 1, use SharedPtr / ConstSharedPtr instead
  // NOTE: Can't use 'using' here because GNU C++ can't parse attributes properly
  typedef DEPRECATED__g1_interfaces__action__ExecutionMotion_FeedbackMessage
    std::shared_ptr<g1_interfaces::action::ExecutionMotion_FeedbackMessage_<ContainerAllocator>>
    Ptr;
  typedef DEPRECATED__g1_interfaces__action__ExecutionMotion_FeedbackMessage
    std::shared_ptr<g1_interfaces::action::ExecutionMotion_FeedbackMessage_<ContainerAllocator> const>
    ConstPtr;

  // comparison operators
  bool operator==(const ExecutionMotion_FeedbackMessage_ & other) const
  {
    if (this->goal_id != other.goal_id) {
      return false;
    }
    if (this->feedback != other.feedback) {
      return false;
    }
    return true;
  }
  bool operator!=(const ExecutionMotion_FeedbackMessage_ & other) const
  {
    return !this->operator==(other);
  }
};  // struct ExecutionMotion_FeedbackMessage_

// alias to use template instance with default allocator
using ExecutionMotion_FeedbackMessage =
  g1_interfaces::action::ExecutionMotion_FeedbackMessage_<std::allocator<void>>;

// constant definitions

}  // namespace action

}  // namespace g1_interfaces

#include "action_msgs/srv/cancel_goal.hpp"
#include "action_msgs/msg/goal_info.hpp"
#include "action_msgs/msg/goal_status_array.hpp"

namespace g1_interfaces
{

namespace action
{

struct ExecutionMotion
{
  /// The goal message defined in the action definition.
  using Goal = g1_interfaces::action::ExecutionMotion_Goal;
  /// The result message defined in the action definition.
  using Result = g1_interfaces::action::ExecutionMotion_Result;
  /// The feedback message defined in the action definition.
  using Feedback = g1_interfaces::action::ExecutionMotion_Feedback;

  struct Impl
  {
    /// The send_goal service using a wrapped version of the goal message as a request.
    using SendGoalService = g1_interfaces::action::ExecutionMotion_SendGoal;
    /// The get_result service using a wrapped version of the result message as a response.
    using GetResultService = g1_interfaces::action::ExecutionMotion_GetResult;
    /// The feedback message with generic fields which wraps the feedback message.
    using FeedbackMessage = g1_interfaces::action::ExecutionMotion_FeedbackMessage;

    /// The generic service to cancel a goal.
    using CancelGoalService = action_msgs::srv::CancelGoal;
    /// The generic message for the status of a goal.
    using GoalStatusMessage = action_msgs::msg::GoalStatusArray;
  };
};

typedef struct ExecutionMotion ExecutionMotion;

}  // namespace action

}  // namespace g1_interfaces

#endif  // G1_INTERFACES__ACTION__DETAIL__EXECUTION_MOTION__STRUCT_HPP_
