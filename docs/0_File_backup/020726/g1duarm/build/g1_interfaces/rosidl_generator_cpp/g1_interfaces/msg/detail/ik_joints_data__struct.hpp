// generated from rosidl_generator_cpp/resource/idl__struct.hpp.em
// with input from g1_interfaces:msg/IKJointsData.idl
// generated code does not contain a copyright notice

#ifndef G1_INTERFACES__MSG__DETAIL__IK_JOINTS_DATA__STRUCT_HPP_
#define G1_INTERFACES__MSG__DETAIL__IK_JOINTS_DATA__STRUCT_HPP_

#include <algorithm>
#include <array>
#include <cstdint>
#include <memory>
#include <string>
#include <vector>

#include "rosidl_runtime_cpp/bounded_vector.hpp"
#include "rosidl_runtime_cpp/message_initialization.hpp"


#ifndef _WIN32
# define DEPRECATED__g1_interfaces__msg__IKJointsData __attribute__((deprecated))
#else
# define DEPRECATED__g1_interfaces__msg__IKJointsData __declspec(deprecated)
#endif

namespace g1_interfaces
{

namespace msg
{

// message struct
template<class ContainerAllocator>
struct IKJointsData_
{
  using Type = IKJointsData_<ContainerAllocator>;

  explicit IKJointsData_(rosidl_runtime_cpp::MessageInitialization _init = rosidl_runtime_cpp::MessageInitialization::ALL)
  {
    (void)_init;
  }

  explicit IKJointsData_(const ContainerAllocator & _alloc, rosidl_runtime_cpp::MessageInitialization _init = rosidl_runtime_cpp::MessageInitialization::ALL)
  {
    (void)_init;
    (void)_alloc;
  }

  // field types and members
  using _joint_names_type =
    std::vector<std::basic_string<char, std::char_traits<char>, typename std::allocator_traits<ContainerAllocator>::template rebind_alloc<char>>, typename std::allocator_traits<ContainerAllocator>::template rebind_alloc<std::basic_string<char, std::char_traits<char>, typename std::allocator_traits<ContainerAllocator>::template rebind_alloc<char>>>>;
  _joint_names_type joint_names;
  using _positions_type =
    std::vector<double, typename std::allocator_traits<ContainerAllocator>::template rebind_alloc<double>>;
  _positions_type positions;

  // setters for named parameter idiom
  Type & set__joint_names(
    const std::vector<std::basic_string<char, std::char_traits<char>, typename std::allocator_traits<ContainerAllocator>::template rebind_alloc<char>>, typename std::allocator_traits<ContainerAllocator>::template rebind_alloc<std::basic_string<char, std::char_traits<char>, typename std::allocator_traits<ContainerAllocator>::template rebind_alloc<char>>>> & _arg)
  {
    this->joint_names = _arg;
    return *this;
  }
  Type & set__positions(
    const std::vector<double, typename std::allocator_traits<ContainerAllocator>::template rebind_alloc<double>> & _arg)
  {
    this->positions = _arg;
    return *this;
  }

  // constant declarations

  // pointer types
  using RawPtr =
    g1_interfaces::msg::IKJointsData_<ContainerAllocator> *;
  using ConstRawPtr =
    const g1_interfaces::msg::IKJointsData_<ContainerAllocator> *;
  using SharedPtr =
    std::shared_ptr<g1_interfaces::msg::IKJointsData_<ContainerAllocator>>;
  using ConstSharedPtr =
    std::shared_ptr<g1_interfaces::msg::IKJointsData_<ContainerAllocator> const>;

  template<typename Deleter = std::default_delete<
      g1_interfaces::msg::IKJointsData_<ContainerAllocator>>>
  using UniquePtrWithDeleter =
    std::unique_ptr<g1_interfaces::msg::IKJointsData_<ContainerAllocator>, Deleter>;

  using UniquePtr = UniquePtrWithDeleter<>;

  template<typename Deleter = std::default_delete<
      g1_interfaces::msg::IKJointsData_<ContainerAllocator>>>
  using ConstUniquePtrWithDeleter =
    std::unique_ptr<g1_interfaces::msg::IKJointsData_<ContainerAllocator> const, Deleter>;
  using ConstUniquePtr = ConstUniquePtrWithDeleter<>;

  using WeakPtr =
    std::weak_ptr<g1_interfaces::msg::IKJointsData_<ContainerAllocator>>;
  using ConstWeakPtr =
    std::weak_ptr<g1_interfaces::msg::IKJointsData_<ContainerAllocator> const>;

  // pointer types similar to ROS 1, use SharedPtr / ConstSharedPtr instead
  // NOTE: Can't use 'using' here because GNU C++ can't parse attributes properly
  typedef DEPRECATED__g1_interfaces__msg__IKJointsData
    std::shared_ptr<g1_interfaces::msg::IKJointsData_<ContainerAllocator>>
    Ptr;
  typedef DEPRECATED__g1_interfaces__msg__IKJointsData
    std::shared_ptr<g1_interfaces::msg::IKJointsData_<ContainerAllocator> const>
    ConstPtr;

  // comparison operators
  bool operator==(const IKJointsData_ & other) const
  {
    if (this->joint_names != other.joint_names) {
      return false;
    }
    if (this->positions != other.positions) {
      return false;
    }
    return true;
  }
  bool operator!=(const IKJointsData_ & other) const
  {
    return !this->operator==(other);
  }
};  // struct IKJointsData_

// alias to use template instance with default allocator
using IKJointsData =
  g1_interfaces::msg::IKJointsData_<std::allocator<void>>;

// constant definitions

}  // namespace msg

}  // namespace g1_interfaces

#endif  // G1_INTERFACES__MSG__DETAIL__IK_JOINTS_DATA__STRUCT_HPP_
