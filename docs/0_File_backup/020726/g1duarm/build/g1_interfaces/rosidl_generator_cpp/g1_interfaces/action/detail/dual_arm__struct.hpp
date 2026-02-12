// generated from rosidl_generator_cpp/resource/idl__struct.hpp.em
// with input from g1_interfaces:action/DualArm.idl
// generated code does not contain a copyright notice

#ifndef G1_INTERFACES__ACTION__DETAIL__DUAL_ARM__STRUCT_HPP_
#define G1_INTERFACES__ACTION__DETAIL__DUAL_ARM__STRUCT_HPP_

#include <algorithm>
#include <array>
#include <cstdint>
#include <memory>
#include <string>
#include <vector>

#include "rosidl_runtime_cpp/bounded_vector.hpp"
#include "rosidl_runtime_cpp/message_initialization.hpp"


// Include directives for member types
// Member 'header'
#include "std_msgs/msg/detail/header__struct.hpp"
// Member 'action_info_a'
// Member 'action_info_b'
#include "g1_interfaces/msg/detail/action_info__struct.hpp"
// Member 'action_comp'
#include "g1_interfaces/msg/detail/action_comp__struct.hpp"
// Member 'traj_data'
#include "g1_interfaces/msg/detail/traj_data__struct.hpp"

#ifndef _WIN32
# define DEPRECATED__g1_interfaces__action__DualArm_Goal __attribute__((deprecated))
#else
# define DEPRECATED__g1_interfaces__action__DualArm_Goal __declspec(deprecated)
#endif

namespace g1_interfaces
{

namespace action
{

// message struct
template<class ContainerAllocator>
struct DualArm_Goal_
{
  using Type = DualArm_Goal_<ContainerAllocator>;

  explicit DualArm_Goal_(rosidl_runtime_cpp::MessageInitialization _init = rosidl_runtime_cpp::MessageInitialization::ALL)
  : header(_init),
    action_info_a(_init),
    action_info_b(_init),
    action_comp(_init),
    traj_data(_init)
  {
    (void)_init;
  }

  explicit DualArm_Goal_(const ContainerAllocator & _alloc, rosidl_runtime_cpp::MessageInitialization _init = rosidl_runtime_cpp::MessageInitialization::ALL)
  : header(_alloc, _init),
    action_info_a(_alloc, _init),
    action_info_b(_alloc, _init),
    action_comp(_alloc, _init),
    traj_data(_alloc, _init)
  {
    (void)_init;
  }

  // field types and members
  using _header_type =
    std_msgs::msg::Header_<ContainerAllocator>;
  _header_type header;
  using _action_info_a_type =
    g1_interfaces::msg::ActionInfo_<ContainerAllocator>;
  _action_info_a_type action_info_a;
  using _action_info_b_type =
    g1_interfaces::msg::ActionInfo_<ContainerAllocator>;
  _action_info_b_type action_info_b;
  using _action_comp_type =
    g1_interfaces::msg::ActionComp_<ContainerAllocator>;
  _action_comp_type action_comp;
  using _traj_data_type =
    g1_interfaces::msg::TrajData_<ContainerAllocator>;
  _traj_data_type traj_data;

  // setters for named parameter idiom
  Type & set__header(
    const std_msgs::msg::Header_<ContainerAllocator> & _arg)
  {
    this->header = _arg;
    return *this;
  }
  Type & set__action_info_a(
    const g1_interfaces::msg::ActionInfo_<ContainerAllocator> & _arg)
  {
    this->action_info_a = _arg;
    return *this;
  }
  Type & set__action_info_b(
    const g1_interfaces::msg::ActionInfo_<ContainerAllocator> & _arg)
  {
    this->action_info_b = _arg;
    return *this;
  }
  Type & set__action_comp(
    const g1_interfaces::msg::ActionComp_<ContainerAllocator> & _arg)
  {
    this->action_comp = _arg;
    return *this;
  }
  Type & set__traj_data(
    const g1_interfaces::msg::TrajData_<ContainerAllocator> & _arg)
  {
    this->traj_data = _arg;
    return *this;
  }

  // constant declarations

  // pointer types
  using RawPtr =
    g1_interfaces::action::DualArm_Goal_<ContainerAllocator> *;
  using ConstRawPtr =
    const g1_interfaces::action::DualArm_Goal_<ContainerAllocator> *;
  using SharedPtr =
    std::shared_ptr<g1_interfaces::action::DualArm_Goal_<ContainerAllocator>>;
  using ConstSharedPtr =
    std::shared_ptr<g1_interfaces::action::DualArm_Goal_<ContainerAllocator> const>;

  template<typename Deleter = std::default_delete<
      g1_interfaces::action::DualArm_Goal_<ContainerAllocator>>>
  using UniquePtrWithDeleter =
    std::unique_ptr<g1_interfaces::action::DualArm_Goal_<ContainerAllocator>, Deleter>;

  using UniquePtr = UniquePtrWithDeleter<>;

  template<typename Deleter = std::default_delete<
      g1_interfaces::action::DualArm_Goal_<ContainerAllocator>>>
  using ConstUniquePtrWithDeleter =
    std::unique_ptr<g1_interfaces::action::DualArm_Goal_<ContainerAllocator> const, Deleter>;
  using ConstUniquePtr = ConstUniquePtrWithDeleter<>;

  using WeakPtr =
    std::weak_ptr<g1_interfaces::action::DualArm_Goal_<ContainerAllocator>>;
  using ConstWeakPtr =
    std::weak_ptr<g1_interfaces::action::DualArm_Goal_<ContainerAllocator> const>;

  // pointer types similar to ROS 1, use SharedPtr / ConstSharedPtr instead
  // NOTE: Can't use 'using' here because GNU C++ can't parse attributes properly
  typedef DEPRECATED__g1_interfaces__action__DualArm_Goal
    std::shared_ptr<g1_interfaces::action::DualArm_Goal_<ContainerAllocator>>
    Ptr;
  typedef DEPRECATED__g1_interfaces__action__DualArm_Goal
    std::shared_ptr<g1_interfaces::action::DualArm_Goal_<ContainerAllocator> const>
    ConstPtr;

  // comparison operators
  bool operator==(const DualArm_Goal_ & other) const
  {
    if (this->header != other.header) {
      return false;
    }
    if (this->action_info_a != other.action_info_a) {
      return false;
    }
    if (this->action_info_b != other.action_info_b) {
      return false;
    }
    if (this->action_comp != other.action_comp) {
      return false;
    }
    if (this->traj_data != other.traj_data) {
      return false;
    }
    return true;
  }
  bool operator!=(const DualArm_Goal_ & other) const
  {
    return !this->operator==(other);
  }
};  // struct DualArm_Goal_

// alias to use template instance with default allocator
using DualArm_Goal =
  g1_interfaces::action::DualArm_Goal_<std::allocator<void>>;

// constant definitions

}  // namespace action

}  // namespace g1_interfaces


// Include directives for member types
// Member 'header'
// already included above
// #include "std_msgs/msg/detail/header__struct.hpp"
// Member 'action_info_a'
// Member 'action_info_b'
// already included above
// #include "g1_interfaces/msg/detail/action_info__struct.hpp"
// Member 'action_comp'
// already included above
// #include "g1_interfaces/msg/detail/action_comp__struct.hpp"
// Member 'execute_status'
#include "g1_interfaces/msg/detail/execute_status__struct.hpp"

#ifndef _WIN32
# define DEPRECATED__g1_interfaces__action__DualArm_Result __attribute__((deprecated))
#else
# define DEPRECATED__g1_interfaces__action__DualArm_Result __declspec(deprecated)
#endif

namespace g1_interfaces
{

namespace action
{

// message struct
template<class ContainerAllocator>
struct DualArm_Result_
{
  using Type = DualArm_Result_<ContainerAllocator>;

  explicit DualArm_Result_(rosidl_runtime_cpp::MessageInitialization _init = rosidl_runtime_cpp::MessageInitialization::ALL)
  : header(_init),
    action_info_a(_init),
    action_info_b(_init),
    action_comp(_init),
    execute_status(_init)
  {
    (void)_init;
  }

  explicit DualArm_Result_(const ContainerAllocator & _alloc, rosidl_runtime_cpp::MessageInitialization _init = rosidl_runtime_cpp::MessageInitialization::ALL)
  : header(_alloc, _init),
    action_info_a(_alloc, _init),
    action_info_b(_alloc, _init),
    action_comp(_alloc, _init),
    execute_status(_alloc, _init)
  {
    (void)_init;
  }

  // field types and members
  using _header_type =
    std_msgs::msg::Header_<ContainerAllocator>;
  _header_type header;
  using _action_info_a_type =
    g1_interfaces::msg::ActionInfo_<ContainerAllocator>;
  _action_info_a_type action_info_a;
  using _action_info_b_type =
    g1_interfaces::msg::ActionInfo_<ContainerAllocator>;
  _action_info_b_type action_info_b;
  using _action_comp_type =
    g1_interfaces::msg::ActionComp_<ContainerAllocator>;
  _action_comp_type action_comp;
  using _execute_status_type =
    g1_interfaces::msg::ExecuteStatus_<ContainerAllocator>;
  _execute_status_type execute_status;

  // setters for named parameter idiom
  Type & set__header(
    const std_msgs::msg::Header_<ContainerAllocator> & _arg)
  {
    this->header = _arg;
    return *this;
  }
  Type & set__action_info_a(
    const g1_interfaces::msg::ActionInfo_<ContainerAllocator> & _arg)
  {
    this->action_info_a = _arg;
    return *this;
  }
  Type & set__action_info_b(
    const g1_interfaces::msg::ActionInfo_<ContainerAllocator> & _arg)
  {
    this->action_info_b = _arg;
    return *this;
  }
  Type & set__action_comp(
    const g1_interfaces::msg::ActionComp_<ContainerAllocator> & _arg)
  {
    this->action_comp = _arg;
    return *this;
  }
  Type & set__execute_status(
    const g1_interfaces::msg::ExecuteStatus_<ContainerAllocator> & _arg)
  {
    this->execute_status = _arg;
    return *this;
  }

  // constant declarations

  // pointer types
  using RawPtr =
    g1_interfaces::action::DualArm_Result_<ContainerAllocator> *;
  using ConstRawPtr =
    const g1_interfaces::action::DualArm_Result_<ContainerAllocator> *;
  using SharedPtr =
    std::shared_ptr<g1_interfaces::action::DualArm_Result_<ContainerAllocator>>;
  using ConstSharedPtr =
    std::shared_ptr<g1_interfaces::action::DualArm_Result_<ContainerAllocator> const>;

  template<typename Deleter = std::default_delete<
      g1_interfaces::action::DualArm_Result_<ContainerAllocator>>>
  using UniquePtrWithDeleter =
    std::unique_ptr<g1_interfaces::action::DualArm_Result_<ContainerAllocator>, Deleter>;

  using UniquePtr = UniquePtrWithDeleter<>;

  template<typename Deleter = std::default_delete<
      g1_interfaces::action::DualArm_Result_<ContainerAllocator>>>
  using ConstUniquePtrWithDeleter =
    std::unique_ptr<g1_interfaces::action::DualArm_Result_<ContainerAllocator> const, Deleter>;
  using ConstUniquePtr = ConstUniquePtrWithDeleter<>;

  using WeakPtr =
    std::weak_ptr<g1_interfaces::action::DualArm_Result_<ContainerAllocator>>;
  using ConstWeakPtr =
    std::weak_ptr<g1_interfaces::action::DualArm_Result_<ContainerAllocator> const>;

  // pointer types similar to ROS 1, use SharedPtr / ConstSharedPtr instead
  // NOTE: Can't use 'using' here because GNU C++ can't parse attributes properly
  typedef DEPRECATED__g1_interfaces__action__DualArm_Result
    std::shared_ptr<g1_interfaces::action::DualArm_Result_<ContainerAllocator>>
    Ptr;
  typedef DEPRECATED__g1_interfaces__action__DualArm_Result
    std::shared_ptr<g1_interfaces::action::DualArm_Result_<ContainerAllocator> const>
    ConstPtr;

  // comparison operators
  bool operator==(const DualArm_Result_ & other) const
  {
    if (this->header != other.header) {
      return false;
    }
    if (this->action_info_a != other.action_info_a) {
      return false;
    }
    if (this->action_info_b != other.action_info_b) {
      return false;
    }
    if (this->action_comp != other.action_comp) {
      return false;
    }
    if (this->execute_status != other.execute_status) {
      return false;
    }
    return true;
  }
  bool operator!=(const DualArm_Result_ & other) const
  {
    return !this->operator==(other);
  }
};  // struct DualArm_Result_

// alias to use template instance with default allocator
using DualArm_Result =
  g1_interfaces::action::DualArm_Result_<std::allocator<void>>;

// constant definitions

}  // namespace action

}  // namespace g1_interfaces


// Include directives for member types
// Member 'header'
// already included above
// #include "std_msgs/msg/detail/header__struct.hpp"
// Member 'action_info_a'
// Member 'action_info_b'
// already included above
// #include "g1_interfaces/msg/detail/action_info__struct.hpp"
// Member 'action_comp'
// already included above
// #include "g1_interfaces/msg/detail/action_comp__struct.hpp"
// Member 'traj_status'
#include "g1_interfaces/msg/detail/traj_status__struct.hpp"

#ifndef _WIN32
# define DEPRECATED__g1_interfaces__action__DualArm_Feedback __attribute__((deprecated))
#else
# define DEPRECATED__g1_interfaces__action__DualArm_Feedback __declspec(deprecated)
#endif

namespace g1_interfaces
{

namespace action
{

// message struct
template<class ContainerAllocator>
struct DualArm_Feedback_
{
  using Type = DualArm_Feedback_<ContainerAllocator>;

  explicit DualArm_Feedback_(rosidl_runtime_cpp::MessageInitialization _init = rosidl_runtime_cpp::MessageInitialization::ALL)
  : header(_init),
    action_info_a(_init),
    action_info_b(_init),
    action_comp(_init),
    traj_status(_init)
  {
    (void)_init;
  }

  explicit DualArm_Feedback_(const ContainerAllocator & _alloc, rosidl_runtime_cpp::MessageInitialization _init = rosidl_runtime_cpp::MessageInitialization::ALL)
  : header(_alloc, _init),
    action_info_a(_alloc, _init),
    action_info_b(_alloc, _init),
    action_comp(_alloc, _init),
    traj_status(_alloc, _init)
  {
    (void)_init;
  }

  // field types and members
  using _header_type =
    std_msgs::msg::Header_<ContainerAllocator>;
  _header_type header;
  using _action_info_a_type =
    g1_interfaces::msg::ActionInfo_<ContainerAllocator>;
  _action_info_a_type action_info_a;
  using _action_info_b_type =
    g1_interfaces::msg::ActionInfo_<ContainerAllocator>;
  _action_info_b_type action_info_b;
  using _action_comp_type =
    g1_interfaces::msg::ActionComp_<ContainerAllocator>;
  _action_comp_type action_comp;
  using _traj_status_type =
    g1_interfaces::msg::TrajStatus_<ContainerAllocator>;
  _traj_status_type traj_status;

  // setters for named parameter idiom
  Type & set__header(
    const std_msgs::msg::Header_<ContainerAllocator> & _arg)
  {
    this->header = _arg;
    return *this;
  }
  Type & set__action_info_a(
    const g1_interfaces::msg::ActionInfo_<ContainerAllocator> & _arg)
  {
    this->action_info_a = _arg;
    return *this;
  }
  Type & set__action_info_b(
    const g1_interfaces::msg::ActionInfo_<ContainerAllocator> & _arg)
  {
    this->action_info_b = _arg;
    return *this;
  }
  Type & set__action_comp(
    const g1_interfaces::msg::ActionComp_<ContainerAllocator> & _arg)
  {
    this->action_comp = _arg;
    return *this;
  }
  Type & set__traj_status(
    const g1_interfaces::msg::TrajStatus_<ContainerAllocator> & _arg)
  {
    this->traj_status = _arg;
    return *this;
  }

  // constant declarations

  // pointer types
  using RawPtr =
    g1_interfaces::action::DualArm_Feedback_<ContainerAllocator> *;
  using ConstRawPtr =
    const g1_interfaces::action::DualArm_Feedback_<ContainerAllocator> *;
  using SharedPtr =
    std::shared_ptr<g1_interfaces::action::DualArm_Feedback_<ContainerAllocator>>;
  using ConstSharedPtr =
    std::shared_ptr<g1_interfaces::action::DualArm_Feedback_<ContainerAllocator> const>;

  template<typename Deleter = std::default_delete<
      g1_interfaces::action::DualArm_Feedback_<ContainerAllocator>>>
  using UniquePtrWithDeleter =
    std::unique_ptr<g1_interfaces::action::DualArm_Feedback_<ContainerAllocator>, Deleter>;

  using UniquePtr = UniquePtrWithDeleter<>;

  template<typename Deleter = std::default_delete<
      g1_interfaces::action::DualArm_Feedback_<ContainerAllocator>>>
  using ConstUniquePtrWithDeleter =
    std::unique_ptr<g1_interfaces::action::DualArm_Feedback_<ContainerAllocator> const, Deleter>;
  using ConstUniquePtr = ConstUniquePtrWithDeleter<>;

  using WeakPtr =
    std::weak_ptr<g1_interfaces::action::DualArm_Feedback_<ContainerAllocator>>;
  using ConstWeakPtr =
    std::weak_ptr<g1_interfaces::action::DualArm_Feedback_<ContainerAllocator> const>;

  // pointer types similar to ROS 1, use SharedPtr / ConstSharedPtr instead
  // NOTE: Can't use 'using' here because GNU C++ can't parse attributes properly
  typedef DEPRECATED__g1_interfaces__action__DualArm_Feedback
    std::shared_ptr<g1_interfaces::action::DualArm_Feedback_<ContainerAllocator>>
    Ptr;
  typedef DEPRECATED__g1_interfaces__action__DualArm_Feedback
    std::shared_ptr<g1_interfaces::action::DualArm_Feedback_<ContainerAllocator> const>
    ConstPtr;

  // comparison operators
  bool operator==(const DualArm_Feedback_ & other) const
  {
    if (this->header != other.header) {
      return false;
    }
    if (this->action_info_a != other.action_info_a) {
      return false;
    }
    if (this->action_info_b != other.action_info_b) {
      return false;
    }
    if (this->action_comp != other.action_comp) {
      return false;
    }
    if (this->traj_status != other.traj_status) {
      return false;
    }
    return true;
  }
  bool operator!=(const DualArm_Feedback_ & other) const
  {
    return !this->operator==(other);
  }
};  // struct DualArm_Feedback_

// alias to use template instance with default allocator
using DualArm_Feedback =
  g1_interfaces::action::DualArm_Feedback_<std::allocator<void>>;

// constant definitions

}  // namespace action

}  // namespace g1_interfaces


// Include directives for member types
// Member 'goal_id'
#include "unique_identifier_msgs/msg/detail/uuid__struct.hpp"
// Member 'goal'
#include "g1_interfaces/action/detail/dual_arm__struct.hpp"

#ifndef _WIN32
# define DEPRECATED__g1_interfaces__action__DualArm_SendGoal_Request __attribute__((deprecated))
#else
# define DEPRECATED__g1_interfaces__action__DualArm_SendGoal_Request __declspec(deprecated)
#endif

namespace g1_interfaces
{

namespace action
{

// message struct
template<class ContainerAllocator>
struct DualArm_SendGoal_Request_
{
  using Type = DualArm_SendGoal_Request_<ContainerAllocator>;

  explicit DualArm_SendGoal_Request_(rosidl_runtime_cpp::MessageInitialization _init = rosidl_runtime_cpp::MessageInitialization::ALL)
  : goal_id(_init),
    goal(_init)
  {
    (void)_init;
  }

  explicit DualArm_SendGoal_Request_(const ContainerAllocator & _alloc, rosidl_runtime_cpp::MessageInitialization _init = rosidl_runtime_cpp::MessageInitialization::ALL)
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
    g1_interfaces::action::DualArm_Goal_<ContainerAllocator>;
  _goal_type goal;

  // setters for named parameter idiom
  Type & set__goal_id(
    const unique_identifier_msgs::msg::UUID_<ContainerAllocator> & _arg)
  {
    this->goal_id = _arg;
    return *this;
  }
  Type & set__goal(
    const g1_interfaces::action::DualArm_Goal_<ContainerAllocator> & _arg)
  {
    this->goal = _arg;
    return *this;
  }

  // constant declarations

  // pointer types
  using RawPtr =
    g1_interfaces::action::DualArm_SendGoal_Request_<ContainerAllocator> *;
  using ConstRawPtr =
    const g1_interfaces::action::DualArm_SendGoal_Request_<ContainerAllocator> *;
  using SharedPtr =
    std::shared_ptr<g1_interfaces::action::DualArm_SendGoal_Request_<ContainerAllocator>>;
  using ConstSharedPtr =
    std::shared_ptr<g1_interfaces::action::DualArm_SendGoal_Request_<ContainerAllocator> const>;

  template<typename Deleter = std::default_delete<
      g1_interfaces::action::DualArm_SendGoal_Request_<ContainerAllocator>>>
  using UniquePtrWithDeleter =
    std::unique_ptr<g1_interfaces::action::DualArm_SendGoal_Request_<ContainerAllocator>, Deleter>;

  using UniquePtr = UniquePtrWithDeleter<>;

  template<typename Deleter = std::default_delete<
      g1_interfaces::action::DualArm_SendGoal_Request_<ContainerAllocator>>>
  using ConstUniquePtrWithDeleter =
    std::unique_ptr<g1_interfaces::action::DualArm_SendGoal_Request_<ContainerAllocator> const, Deleter>;
  using ConstUniquePtr = ConstUniquePtrWithDeleter<>;

  using WeakPtr =
    std::weak_ptr<g1_interfaces::action::DualArm_SendGoal_Request_<ContainerAllocator>>;
  using ConstWeakPtr =
    std::weak_ptr<g1_interfaces::action::DualArm_SendGoal_Request_<ContainerAllocator> const>;

  // pointer types similar to ROS 1, use SharedPtr / ConstSharedPtr instead
  // NOTE: Can't use 'using' here because GNU C++ can't parse attributes properly
  typedef DEPRECATED__g1_interfaces__action__DualArm_SendGoal_Request
    std::shared_ptr<g1_interfaces::action::DualArm_SendGoal_Request_<ContainerAllocator>>
    Ptr;
  typedef DEPRECATED__g1_interfaces__action__DualArm_SendGoal_Request
    std::shared_ptr<g1_interfaces::action::DualArm_SendGoal_Request_<ContainerAllocator> const>
    ConstPtr;

  // comparison operators
  bool operator==(const DualArm_SendGoal_Request_ & other) const
  {
    if (this->goal_id != other.goal_id) {
      return false;
    }
    if (this->goal != other.goal) {
      return false;
    }
    return true;
  }
  bool operator!=(const DualArm_SendGoal_Request_ & other) const
  {
    return !this->operator==(other);
  }
};  // struct DualArm_SendGoal_Request_

// alias to use template instance with default allocator
using DualArm_SendGoal_Request =
  g1_interfaces::action::DualArm_SendGoal_Request_<std::allocator<void>>;

// constant definitions

}  // namespace action

}  // namespace g1_interfaces


// Include directives for member types
// Member 'stamp'
#include "builtin_interfaces/msg/detail/time__struct.hpp"

#ifndef _WIN32
# define DEPRECATED__g1_interfaces__action__DualArm_SendGoal_Response __attribute__((deprecated))
#else
# define DEPRECATED__g1_interfaces__action__DualArm_SendGoal_Response __declspec(deprecated)
#endif

namespace g1_interfaces
{

namespace action
{

// message struct
template<class ContainerAllocator>
struct DualArm_SendGoal_Response_
{
  using Type = DualArm_SendGoal_Response_<ContainerAllocator>;

  explicit DualArm_SendGoal_Response_(rosidl_runtime_cpp::MessageInitialization _init = rosidl_runtime_cpp::MessageInitialization::ALL)
  : stamp(_init)
  {
    if (rosidl_runtime_cpp::MessageInitialization::ALL == _init ||
      rosidl_runtime_cpp::MessageInitialization::ZERO == _init)
    {
      this->accepted = false;
    }
  }

  explicit DualArm_SendGoal_Response_(const ContainerAllocator & _alloc, rosidl_runtime_cpp::MessageInitialization _init = rosidl_runtime_cpp::MessageInitialization::ALL)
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
    g1_interfaces::action::DualArm_SendGoal_Response_<ContainerAllocator> *;
  using ConstRawPtr =
    const g1_interfaces::action::DualArm_SendGoal_Response_<ContainerAllocator> *;
  using SharedPtr =
    std::shared_ptr<g1_interfaces::action::DualArm_SendGoal_Response_<ContainerAllocator>>;
  using ConstSharedPtr =
    std::shared_ptr<g1_interfaces::action::DualArm_SendGoal_Response_<ContainerAllocator> const>;

  template<typename Deleter = std::default_delete<
      g1_interfaces::action::DualArm_SendGoal_Response_<ContainerAllocator>>>
  using UniquePtrWithDeleter =
    std::unique_ptr<g1_interfaces::action::DualArm_SendGoal_Response_<ContainerAllocator>, Deleter>;

  using UniquePtr = UniquePtrWithDeleter<>;

  template<typename Deleter = std::default_delete<
      g1_interfaces::action::DualArm_SendGoal_Response_<ContainerAllocator>>>
  using ConstUniquePtrWithDeleter =
    std::unique_ptr<g1_interfaces::action::DualArm_SendGoal_Response_<ContainerAllocator> const, Deleter>;
  using ConstUniquePtr = ConstUniquePtrWithDeleter<>;

  using WeakPtr =
    std::weak_ptr<g1_interfaces::action::DualArm_SendGoal_Response_<ContainerAllocator>>;
  using ConstWeakPtr =
    std::weak_ptr<g1_interfaces::action::DualArm_SendGoal_Response_<ContainerAllocator> const>;

  // pointer types similar to ROS 1, use SharedPtr / ConstSharedPtr instead
  // NOTE: Can't use 'using' here because GNU C++ can't parse attributes properly
  typedef DEPRECATED__g1_interfaces__action__DualArm_SendGoal_Response
    std::shared_ptr<g1_interfaces::action::DualArm_SendGoal_Response_<ContainerAllocator>>
    Ptr;
  typedef DEPRECATED__g1_interfaces__action__DualArm_SendGoal_Response
    std::shared_ptr<g1_interfaces::action::DualArm_SendGoal_Response_<ContainerAllocator> const>
    ConstPtr;

  // comparison operators
  bool operator==(const DualArm_SendGoal_Response_ & other) const
  {
    if (this->accepted != other.accepted) {
      return false;
    }
    if (this->stamp != other.stamp) {
      return false;
    }
    return true;
  }
  bool operator!=(const DualArm_SendGoal_Response_ & other) const
  {
    return !this->operator==(other);
  }
};  // struct DualArm_SendGoal_Response_

// alias to use template instance with default allocator
using DualArm_SendGoal_Response =
  g1_interfaces::action::DualArm_SendGoal_Response_<std::allocator<void>>;

// constant definitions

}  // namespace action

}  // namespace g1_interfaces

namespace g1_interfaces
{

namespace action
{

struct DualArm_SendGoal
{
  using Request = g1_interfaces::action::DualArm_SendGoal_Request;
  using Response = g1_interfaces::action::DualArm_SendGoal_Response;
};

}  // namespace action

}  // namespace g1_interfaces


// Include directives for member types
// Member 'goal_id'
// already included above
// #include "unique_identifier_msgs/msg/detail/uuid__struct.hpp"

#ifndef _WIN32
# define DEPRECATED__g1_interfaces__action__DualArm_GetResult_Request __attribute__((deprecated))
#else
# define DEPRECATED__g1_interfaces__action__DualArm_GetResult_Request __declspec(deprecated)
#endif

namespace g1_interfaces
{

namespace action
{

// message struct
template<class ContainerAllocator>
struct DualArm_GetResult_Request_
{
  using Type = DualArm_GetResult_Request_<ContainerAllocator>;

  explicit DualArm_GetResult_Request_(rosidl_runtime_cpp::MessageInitialization _init = rosidl_runtime_cpp::MessageInitialization::ALL)
  : goal_id(_init)
  {
    (void)_init;
  }

  explicit DualArm_GetResult_Request_(const ContainerAllocator & _alloc, rosidl_runtime_cpp::MessageInitialization _init = rosidl_runtime_cpp::MessageInitialization::ALL)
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
    g1_interfaces::action::DualArm_GetResult_Request_<ContainerAllocator> *;
  using ConstRawPtr =
    const g1_interfaces::action::DualArm_GetResult_Request_<ContainerAllocator> *;
  using SharedPtr =
    std::shared_ptr<g1_interfaces::action::DualArm_GetResult_Request_<ContainerAllocator>>;
  using ConstSharedPtr =
    std::shared_ptr<g1_interfaces::action::DualArm_GetResult_Request_<ContainerAllocator> const>;

  template<typename Deleter = std::default_delete<
      g1_interfaces::action::DualArm_GetResult_Request_<ContainerAllocator>>>
  using UniquePtrWithDeleter =
    std::unique_ptr<g1_interfaces::action::DualArm_GetResult_Request_<ContainerAllocator>, Deleter>;

  using UniquePtr = UniquePtrWithDeleter<>;

  template<typename Deleter = std::default_delete<
      g1_interfaces::action::DualArm_GetResult_Request_<ContainerAllocator>>>
  using ConstUniquePtrWithDeleter =
    std::unique_ptr<g1_interfaces::action::DualArm_GetResult_Request_<ContainerAllocator> const, Deleter>;
  using ConstUniquePtr = ConstUniquePtrWithDeleter<>;

  using WeakPtr =
    std::weak_ptr<g1_interfaces::action::DualArm_GetResult_Request_<ContainerAllocator>>;
  using ConstWeakPtr =
    std::weak_ptr<g1_interfaces::action::DualArm_GetResult_Request_<ContainerAllocator> const>;

  // pointer types similar to ROS 1, use SharedPtr / ConstSharedPtr instead
  // NOTE: Can't use 'using' here because GNU C++ can't parse attributes properly
  typedef DEPRECATED__g1_interfaces__action__DualArm_GetResult_Request
    std::shared_ptr<g1_interfaces::action::DualArm_GetResult_Request_<ContainerAllocator>>
    Ptr;
  typedef DEPRECATED__g1_interfaces__action__DualArm_GetResult_Request
    std::shared_ptr<g1_interfaces::action::DualArm_GetResult_Request_<ContainerAllocator> const>
    ConstPtr;

  // comparison operators
  bool operator==(const DualArm_GetResult_Request_ & other) const
  {
    if (this->goal_id != other.goal_id) {
      return false;
    }
    return true;
  }
  bool operator!=(const DualArm_GetResult_Request_ & other) const
  {
    return !this->operator==(other);
  }
};  // struct DualArm_GetResult_Request_

// alias to use template instance with default allocator
using DualArm_GetResult_Request =
  g1_interfaces::action::DualArm_GetResult_Request_<std::allocator<void>>;

// constant definitions

}  // namespace action

}  // namespace g1_interfaces


// Include directives for member types
// Member 'result'
// already included above
// #include "g1_interfaces/action/detail/dual_arm__struct.hpp"

#ifndef _WIN32
# define DEPRECATED__g1_interfaces__action__DualArm_GetResult_Response __attribute__((deprecated))
#else
# define DEPRECATED__g1_interfaces__action__DualArm_GetResult_Response __declspec(deprecated)
#endif

namespace g1_interfaces
{

namespace action
{

// message struct
template<class ContainerAllocator>
struct DualArm_GetResult_Response_
{
  using Type = DualArm_GetResult_Response_<ContainerAllocator>;

  explicit DualArm_GetResult_Response_(rosidl_runtime_cpp::MessageInitialization _init = rosidl_runtime_cpp::MessageInitialization::ALL)
  : result(_init)
  {
    if (rosidl_runtime_cpp::MessageInitialization::ALL == _init ||
      rosidl_runtime_cpp::MessageInitialization::ZERO == _init)
    {
      this->status = 0;
    }
  }

  explicit DualArm_GetResult_Response_(const ContainerAllocator & _alloc, rosidl_runtime_cpp::MessageInitialization _init = rosidl_runtime_cpp::MessageInitialization::ALL)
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
    g1_interfaces::action::DualArm_Result_<ContainerAllocator>;
  _result_type result;

  // setters for named parameter idiom
  Type & set__status(
    const int8_t & _arg)
  {
    this->status = _arg;
    return *this;
  }
  Type & set__result(
    const g1_interfaces::action::DualArm_Result_<ContainerAllocator> & _arg)
  {
    this->result = _arg;
    return *this;
  }

  // constant declarations

  // pointer types
  using RawPtr =
    g1_interfaces::action::DualArm_GetResult_Response_<ContainerAllocator> *;
  using ConstRawPtr =
    const g1_interfaces::action::DualArm_GetResult_Response_<ContainerAllocator> *;
  using SharedPtr =
    std::shared_ptr<g1_interfaces::action::DualArm_GetResult_Response_<ContainerAllocator>>;
  using ConstSharedPtr =
    std::shared_ptr<g1_interfaces::action::DualArm_GetResult_Response_<ContainerAllocator> const>;

  template<typename Deleter = std::default_delete<
      g1_interfaces::action::DualArm_GetResult_Response_<ContainerAllocator>>>
  using UniquePtrWithDeleter =
    std::unique_ptr<g1_interfaces::action::DualArm_GetResult_Response_<ContainerAllocator>, Deleter>;

  using UniquePtr = UniquePtrWithDeleter<>;

  template<typename Deleter = std::default_delete<
      g1_interfaces::action::DualArm_GetResult_Response_<ContainerAllocator>>>
  using ConstUniquePtrWithDeleter =
    std::unique_ptr<g1_interfaces::action::DualArm_GetResult_Response_<ContainerAllocator> const, Deleter>;
  using ConstUniquePtr = ConstUniquePtrWithDeleter<>;

  using WeakPtr =
    std::weak_ptr<g1_interfaces::action::DualArm_GetResult_Response_<ContainerAllocator>>;
  using ConstWeakPtr =
    std::weak_ptr<g1_interfaces::action::DualArm_GetResult_Response_<ContainerAllocator> const>;

  // pointer types similar to ROS 1, use SharedPtr / ConstSharedPtr instead
  // NOTE: Can't use 'using' here because GNU C++ can't parse attributes properly
  typedef DEPRECATED__g1_interfaces__action__DualArm_GetResult_Response
    std::shared_ptr<g1_interfaces::action::DualArm_GetResult_Response_<ContainerAllocator>>
    Ptr;
  typedef DEPRECATED__g1_interfaces__action__DualArm_GetResult_Response
    std::shared_ptr<g1_interfaces::action::DualArm_GetResult_Response_<ContainerAllocator> const>
    ConstPtr;

  // comparison operators
  bool operator==(const DualArm_GetResult_Response_ & other) const
  {
    if (this->status != other.status) {
      return false;
    }
    if (this->result != other.result) {
      return false;
    }
    return true;
  }
  bool operator!=(const DualArm_GetResult_Response_ & other) const
  {
    return !this->operator==(other);
  }
};  // struct DualArm_GetResult_Response_

// alias to use template instance with default allocator
using DualArm_GetResult_Response =
  g1_interfaces::action::DualArm_GetResult_Response_<std::allocator<void>>;

// constant definitions

}  // namespace action

}  // namespace g1_interfaces

namespace g1_interfaces
{

namespace action
{

struct DualArm_GetResult
{
  using Request = g1_interfaces::action::DualArm_GetResult_Request;
  using Response = g1_interfaces::action::DualArm_GetResult_Response;
};

}  // namespace action

}  // namespace g1_interfaces


// Include directives for member types
// Member 'goal_id'
// already included above
// #include "unique_identifier_msgs/msg/detail/uuid__struct.hpp"
// Member 'feedback'
// already included above
// #include "g1_interfaces/action/detail/dual_arm__struct.hpp"

#ifndef _WIN32
# define DEPRECATED__g1_interfaces__action__DualArm_FeedbackMessage __attribute__((deprecated))
#else
# define DEPRECATED__g1_interfaces__action__DualArm_FeedbackMessage __declspec(deprecated)
#endif

namespace g1_interfaces
{

namespace action
{

// message struct
template<class ContainerAllocator>
struct DualArm_FeedbackMessage_
{
  using Type = DualArm_FeedbackMessage_<ContainerAllocator>;

  explicit DualArm_FeedbackMessage_(rosidl_runtime_cpp::MessageInitialization _init = rosidl_runtime_cpp::MessageInitialization::ALL)
  : goal_id(_init),
    feedback(_init)
  {
    (void)_init;
  }

  explicit DualArm_FeedbackMessage_(const ContainerAllocator & _alloc, rosidl_runtime_cpp::MessageInitialization _init = rosidl_runtime_cpp::MessageInitialization::ALL)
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
    g1_interfaces::action::DualArm_Feedback_<ContainerAllocator>;
  _feedback_type feedback;

  // setters for named parameter idiom
  Type & set__goal_id(
    const unique_identifier_msgs::msg::UUID_<ContainerAllocator> & _arg)
  {
    this->goal_id = _arg;
    return *this;
  }
  Type & set__feedback(
    const g1_interfaces::action::DualArm_Feedback_<ContainerAllocator> & _arg)
  {
    this->feedback = _arg;
    return *this;
  }

  // constant declarations

  // pointer types
  using RawPtr =
    g1_interfaces::action::DualArm_FeedbackMessage_<ContainerAllocator> *;
  using ConstRawPtr =
    const g1_interfaces::action::DualArm_FeedbackMessage_<ContainerAllocator> *;
  using SharedPtr =
    std::shared_ptr<g1_interfaces::action::DualArm_FeedbackMessage_<ContainerAllocator>>;
  using ConstSharedPtr =
    std::shared_ptr<g1_interfaces::action::DualArm_FeedbackMessage_<ContainerAllocator> const>;

  template<typename Deleter = std::default_delete<
      g1_interfaces::action::DualArm_FeedbackMessage_<ContainerAllocator>>>
  using UniquePtrWithDeleter =
    std::unique_ptr<g1_interfaces::action::DualArm_FeedbackMessage_<ContainerAllocator>, Deleter>;

  using UniquePtr = UniquePtrWithDeleter<>;

  template<typename Deleter = std::default_delete<
      g1_interfaces::action::DualArm_FeedbackMessage_<ContainerAllocator>>>
  using ConstUniquePtrWithDeleter =
    std::unique_ptr<g1_interfaces::action::DualArm_FeedbackMessage_<ContainerAllocator> const, Deleter>;
  using ConstUniquePtr = ConstUniquePtrWithDeleter<>;

  using WeakPtr =
    std::weak_ptr<g1_interfaces::action::DualArm_FeedbackMessage_<ContainerAllocator>>;
  using ConstWeakPtr =
    std::weak_ptr<g1_interfaces::action::DualArm_FeedbackMessage_<ContainerAllocator> const>;

  // pointer types similar to ROS 1, use SharedPtr / ConstSharedPtr instead
  // NOTE: Can't use 'using' here because GNU C++ can't parse attributes properly
  typedef DEPRECATED__g1_interfaces__action__DualArm_FeedbackMessage
    std::shared_ptr<g1_interfaces::action::DualArm_FeedbackMessage_<ContainerAllocator>>
    Ptr;
  typedef DEPRECATED__g1_interfaces__action__DualArm_FeedbackMessage
    std::shared_ptr<g1_interfaces::action::DualArm_FeedbackMessage_<ContainerAllocator> const>
    ConstPtr;

  // comparison operators
  bool operator==(const DualArm_FeedbackMessage_ & other) const
  {
    if (this->goal_id != other.goal_id) {
      return false;
    }
    if (this->feedback != other.feedback) {
      return false;
    }
    return true;
  }
  bool operator!=(const DualArm_FeedbackMessage_ & other) const
  {
    return !this->operator==(other);
  }
};  // struct DualArm_FeedbackMessage_

// alias to use template instance with default allocator
using DualArm_FeedbackMessage =
  g1_interfaces::action::DualArm_FeedbackMessage_<std::allocator<void>>;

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

struct DualArm
{
  /// The goal message defined in the action definition.
  using Goal = g1_interfaces::action::DualArm_Goal;
  /// The result message defined in the action definition.
  using Result = g1_interfaces::action::DualArm_Result;
  /// The feedback message defined in the action definition.
  using Feedback = g1_interfaces::action::DualArm_Feedback;

  struct Impl
  {
    /// The send_goal service using a wrapped version of the goal message as a request.
    using SendGoalService = g1_interfaces::action::DualArm_SendGoal;
    /// The get_result service using a wrapped version of the result message as a response.
    using GetResultService = g1_interfaces::action::DualArm_GetResult;
    /// The feedback message with generic fields which wraps the feedback message.
    using FeedbackMessage = g1_interfaces::action::DualArm_FeedbackMessage;

    /// The generic service to cancel a goal.
    using CancelGoalService = action_msgs::srv::CancelGoal;
    /// The generic message for the status of a goal.
    using GoalStatusMessage = action_msgs::msg::GoalStatusArray;
  };
};

typedef struct DualArm DualArm;

}  // namespace action

}  // namespace g1_interfaces

#endif  // G1_INTERFACES__ACTION__DETAIL__DUAL_ARM__STRUCT_HPP_
