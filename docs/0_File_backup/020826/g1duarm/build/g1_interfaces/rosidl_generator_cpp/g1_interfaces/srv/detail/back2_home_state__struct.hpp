// generated from rosidl_generator_cpp/resource/idl__struct.hpp.em
// with input from g1_interfaces:srv/Back2HomeState.idl
// generated code does not contain a copyright notice

#ifndef G1_INTERFACES__SRV__DETAIL__BACK2_HOME_STATE__STRUCT_HPP_
#define G1_INTERFACES__SRV__DETAIL__BACK2_HOME_STATE__STRUCT_HPP_

#include <algorithm>
#include <array>
#include <cstdint>
#include <memory>
#include <string>
#include <vector>

#include "rosidl_runtime_cpp/bounded_vector.hpp"
#include "rosidl_runtime_cpp/message_initialization.hpp"


#ifndef _WIN32
# define DEPRECATED__g1_interfaces__srv__Back2HomeState_Request __attribute__((deprecated))
#else
# define DEPRECATED__g1_interfaces__srv__Back2HomeState_Request __declspec(deprecated)
#endif

namespace g1_interfaces
{

namespace srv
{

// message struct
template<class ContainerAllocator>
struct Back2HomeState_Request_
{
  using Type = Back2HomeState_Request_<ContainerAllocator>;

  explicit Back2HomeState_Request_(rosidl_runtime_cpp::MessageInitialization _init = rosidl_runtime_cpp::MessageInitialization::ALL)
  {
    if (rosidl_runtime_cpp::MessageInitialization::ALL == _init ||
      rosidl_runtime_cpp::MessageInitialization::ZERO == _init)
    {
      this->structure_needs_at_least_one_member = 0;
    }
  }

  explicit Back2HomeState_Request_(const ContainerAllocator & _alloc, rosidl_runtime_cpp::MessageInitialization _init = rosidl_runtime_cpp::MessageInitialization::ALL)
  {
    (void)_alloc;
    if (rosidl_runtime_cpp::MessageInitialization::ALL == _init ||
      rosidl_runtime_cpp::MessageInitialization::ZERO == _init)
    {
      this->structure_needs_at_least_one_member = 0;
    }
  }

  // field types and members
  using _structure_needs_at_least_one_member_type =
    uint8_t;
  _structure_needs_at_least_one_member_type structure_needs_at_least_one_member;


  // constant declarations

  // pointer types
  using RawPtr =
    g1_interfaces::srv::Back2HomeState_Request_<ContainerAllocator> *;
  using ConstRawPtr =
    const g1_interfaces::srv::Back2HomeState_Request_<ContainerAllocator> *;
  using SharedPtr =
    std::shared_ptr<g1_interfaces::srv::Back2HomeState_Request_<ContainerAllocator>>;
  using ConstSharedPtr =
    std::shared_ptr<g1_interfaces::srv::Back2HomeState_Request_<ContainerAllocator> const>;

  template<typename Deleter = std::default_delete<
      g1_interfaces::srv::Back2HomeState_Request_<ContainerAllocator>>>
  using UniquePtrWithDeleter =
    std::unique_ptr<g1_interfaces::srv::Back2HomeState_Request_<ContainerAllocator>, Deleter>;

  using UniquePtr = UniquePtrWithDeleter<>;

  template<typename Deleter = std::default_delete<
      g1_interfaces::srv::Back2HomeState_Request_<ContainerAllocator>>>
  using ConstUniquePtrWithDeleter =
    std::unique_ptr<g1_interfaces::srv::Back2HomeState_Request_<ContainerAllocator> const, Deleter>;
  using ConstUniquePtr = ConstUniquePtrWithDeleter<>;

  using WeakPtr =
    std::weak_ptr<g1_interfaces::srv::Back2HomeState_Request_<ContainerAllocator>>;
  using ConstWeakPtr =
    std::weak_ptr<g1_interfaces::srv::Back2HomeState_Request_<ContainerAllocator> const>;

  // pointer types similar to ROS 1, use SharedPtr / ConstSharedPtr instead
  // NOTE: Can't use 'using' here because GNU C++ can't parse attributes properly
  typedef DEPRECATED__g1_interfaces__srv__Back2HomeState_Request
    std::shared_ptr<g1_interfaces::srv::Back2HomeState_Request_<ContainerAllocator>>
    Ptr;
  typedef DEPRECATED__g1_interfaces__srv__Back2HomeState_Request
    std::shared_ptr<g1_interfaces::srv::Back2HomeState_Request_<ContainerAllocator> const>
    ConstPtr;

  // comparison operators
  bool operator==(const Back2HomeState_Request_ & other) const
  {
    if (this->structure_needs_at_least_one_member != other.structure_needs_at_least_one_member) {
      return false;
    }
    return true;
  }
  bool operator!=(const Back2HomeState_Request_ & other) const
  {
    return !this->operator==(other);
  }
};  // struct Back2HomeState_Request_

// alias to use template instance with default allocator
using Back2HomeState_Request =
  g1_interfaces::srv::Back2HomeState_Request_<std::allocator<void>>;

// constant definitions

}  // namespace srv

}  // namespace g1_interfaces


#ifndef _WIN32
# define DEPRECATED__g1_interfaces__srv__Back2HomeState_Response __attribute__((deprecated))
#else
# define DEPRECATED__g1_interfaces__srv__Back2HomeState_Response __declspec(deprecated)
#endif

namespace g1_interfaces
{

namespace srv
{

// message struct
template<class ContainerAllocator>
struct Back2HomeState_Response_
{
  using Type = Back2HomeState_Response_<ContainerAllocator>;

  explicit Back2HomeState_Response_(rosidl_runtime_cpp::MessageInitialization _init = rosidl_runtime_cpp::MessageInitialization::ALL)
  {
    if (rosidl_runtime_cpp::MessageInitialization::ALL == _init ||
      rosidl_runtime_cpp::MessageInitialization::ZERO == _init)
    {
      this->success = false;
      this->message = "";
    }
  }

  explicit Back2HomeState_Response_(const ContainerAllocator & _alloc, rosidl_runtime_cpp::MessageInitialization _init = rosidl_runtime_cpp::MessageInitialization::ALL)
  : message(_alloc)
  {
    if (rosidl_runtime_cpp::MessageInitialization::ALL == _init ||
      rosidl_runtime_cpp::MessageInitialization::ZERO == _init)
    {
      this->success = false;
      this->message = "";
    }
  }

  // field types and members
  using _success_type =
    bool;
  _success_type success;
  using _message_type =
    std::basic_string<char, std::char_traits<char>, typename std::allocator_traits<ContainerAllocator>::template rebind_alloc<char>>;
  _message_type message;

  // setters for named parameter idiom
  Type & set__success(
    const bool & _arg)
  {
    this->success = _arg;
    return *this;
  }
  Type & set__message(
    const std::basic_string<char, std::char_traits<char>, typename std::allocator_traits<ContainerAllocator>::template rebind_alloc<char>> & _arg)
  {
    this->message = _arg;
    return *this;
  }

  // constant declarations

  // pointer types
  using RawPtr =
    g1_interfaces::srv::Back2HomeState_Response_<ContainerAllocator> *;
  using ConstRawPtr =
    const g1_interfaces::srv::Back2HomeState_Response_<ContainerAllocator> *;
  using SharedPtr =
    std::shared_ptr<g1_interfaces::srv::Back2HomeState_Response_<ContainerAllocator>>;
  using ConstSharedPtr =
    std::shared_ptr<g1_interfaces::srv::Back2HomeState_Response_<ContainerAllocator> const>;

  template<typename Deleter = std::default_delete<
      g1_interfaces::srv::Back2HomeState_Response_<ContainerAllocator>>>
  using UniquePtrWithDeleter =
    std::unique_ptr<g1_interfaces::srv::Back2HomeState_Response_<ContainerAllocator>, Deleter>;

  using UniquePtr = UniquePtrWithDeleter<>;

  template<typename Deleter = std::default_delete<
      g1_interfaces::srv::Back2HomeState_Response_<ContainerAllocator>>>
  using ConstUniquePtrWithDeleter =
    std::unique_ptr<g1_interfaces::srv::Back2HomeState_Response_<ContainerAllocator> const, Deleter>;
  using ConstUniquePtr = ConstUniquePtrWithDeleter<>;

  using WeakPtr =
    std::weak_ptr<g1_interfaces::srv::Back2HomeState_Response_<ContainerAllocator>>;
  using ConstWeakPtr =
    std::weak_ptr<g1_interfaces::srv::Back2HomeState_Response_<ContainerAllocator> const>;

  // pointer types similar to ROS 1, use SharedPtr / ConstSharedPtr instead
  // NOTE: Can't use 'using' here because GNU C++ can't parse attributes properly
  typedef DEPRECATED__g1_interfaces__srv__Back2HomeState_Response
    std::shared_ptr<g1_interfaces::srv::Back2HomeState_Response_<ContainerAllocator>>
    Ptr;
  typedef DEPRECATED__g1_interfaces__srv__Back2HomeState_Response
    std::shared_ptr<g1_interfaces::srv::Back2HomeState_Response_<ContainerAllocator> const>
    ConstPtr;

  // comparison operators
  bool operator==(const Back2HomeState_Response_ & other) const
  {
    if (this->success != other.success) {
      return false;
    }
    if (this->message != other.message) {
      return false;
    }
    return true;
  }
  bool operator!=(const Back2HomeState_Response_ & other) const
  {
    return !this->operator==(other);
  }
};  // struct Back2HomeState_Response_

// alias to use template instance with default allocator
using Back2HomeState_Response =
  g1_interfaces::srv::Back2HomeState_Response_<std::allocator<void>>;

// constant definitions

}  // namespace srv

}  // namespace g1_interfaces

namespace g1_interfaces
{

namespace srv
{

struct Back2HomeState
{
  using Request = g1_interfaces::srv::Back2HomeState_Request;
  using Response = g1_interfaces::srv::Back2HomeState_Response;
};

}  // namespace srv

}  // namespace g1_interfaces

#endif  // G1_INTERFACES__SRV__DETAIL__BACK2_HOME_STATE__STRUCT_HPP_
