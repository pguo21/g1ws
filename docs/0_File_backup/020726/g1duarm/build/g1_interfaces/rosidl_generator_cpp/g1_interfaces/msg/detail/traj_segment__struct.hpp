// generated from rosidl_generator_cpp/resource/idl__struct.hpp.em
// with input from g1_interfaces:msg/TrajSegment.idl
// generated code does not contain a copyright notice

#ifndef G1_INTERFACES__MSG__DETAIL__TRAJ_SEGMENT__STRUCT_HPP_
#define G1_INTERFACES__MSG__DETAIL__TRAJ_SEGMENT__STRUCT_HPP_

#include <algorithm>
#include <array>
#include <cstdint>
#include <memory>
#include <string>
#include <vector>

#include "rosidl_runtime_cpp/bounded_vector.hpp"
#include "rosidl_runtime_cpp/message_initialization.hpp"


#ifndef _WIN32
# define DEPRECATED__g1_interfaces__msg__TrajSegment __attribute__((deprecated))
#else
# define DEPRECATED__g1_interfaces__msg__TrajSegment __declspec(deprecated)
#endif

namespace g1_interfaces
{

namespace msg
{

// message struct
template<class ContainerAllocator>
struct TrajSegment_
{
  using Type = TrajSegment_<ContainerAllocator>;

  explicit TrajSegment_(rosidl_runtime_cpp::MessageInitialization _init = rosidl_runtime_cpp::MessageInitialization::ALL)
  {
    if (rosidl_runtime_cpp::MessageInitialization::ALL == _init ||
      rosidl_runtime_cpp::MessageInitialization::ZERO == _init)
    {
      this->segment_type = 0;
      this->boundary_index = 0l;
    }
  }

  explicit TrajSegment_(const ContainerAllocator & _alloc, rosidl_runtime_cpp::MessageInitialization _init = rosidl_runtime_cpp::MessageInitialization::ALL)
  {
    (void)_alloc;
    if (rosidl_runtime_cpp::MessageInitialization::ALL == _init ||
      rosidl_runtime_cpp::MessageInitialization::ZERO == _init)
    {
      this->segment_type = 0;
      this->boundary_index = 0l;
    }
  }

  // field types and members
  using _segment_type_type =
    uint8_t;
  _segment_type_type segment_type;
  using _boundary_index_type =
    int32_t;
  _boundary_index_type boundary_index;

  // setters for named parameter idiom
  Type & set__segment_type(
    const uint8_t & _arg)
  {
    this->segment_type = _arg;
    return *this;
  }
  Type & set__boundary_index(
    const int32_t & _arg)
  {
    this->boundary_index = _arg;
    return *this;
  }

  // constant declarations
  static constexpr uint8_t FREE_SPACE =
    0u;
  static constexpr uint8_t LINEAR_SEG1 =
    1u;
  static constexpr uint8_t LINEAR_SEG2 =
    2u;

  // pointer types
  using RawPtr =
    g1_interfaces::msg::TrajSegment_<ContainerAllocator> *;
  using ConstRawPtr =
    const g1_interfaces::msg::TrajSegment_<ContainerAllocator> *;
  using SharedPtr =
    std::shared_ptr<g1_interfaces::msg::TrajSegment_<ContainerAllocator>>;
  using ConstSharedPtr =
    std::shared_ptr<g1_interfaces::msg::TrajSegment_<ContainerAllocator> const>;

  template<typename Deleter = std::default_delete<
      g1_interfaces::msg::TrajSegment_<ContainerAllocator>>>
  using UniquePtrWithDeleter =
    std::unique_ptr<g1_interfaces::msg::TrajSegment_<ContainerAllocator>, Deleter>;

  using UniquePtr = UniquePtrWithDeleter<>;

  template<typename Deleter = std::default_delete<
      g1_interfaces::msg::TrajSegment_<ContainerAllocator>>>
  using ConstUniquePtrWithDeleter =
    std::unique_ptr<g1_interfaces::msg::TrajSegment_<ContainerAllocator> const, Deleter>;
  using ConstUniquePtr = ConstUniquePtrWithDeleter<>;

  using WeakPtr =
    std::weak_ptr<g1_interfaces::msg::TrajSegment_<ContainerAllocator>>;
  using ConstWeakPtr =
    std::weak_ptr<g1_interfaces::msg::TrajSegment_<ContainerAllocator> const>;

  // pointer types similar to ROS 1, use SharedPtr / ConstSharedPtr instead
  // NOTE: Can't use 'using' here because GNU C++ can't parse attributes properly
  typedef DEPRECATED__g1_interfaces__msg__TrajSegment
    std::shared_ptr<g1_interfaces::msg::TrajSegment_<ContainerAllocator>>
    Ptr;
  typedef DEPRECATED__g1_interfaces__msg__TrajSegment
    std::shared_ptr<g1_interfaces::msg::TrajSegment_<ContainerAllocator> const>
    ConstPtr;

  // comparison operators
  bool operator==(const TrajSegment_ & other) const
  {
    if (this->segment_type != other.segment_type) {
      return false;
    }
    if (this->boundary_index != other.boundary_index) {
      return false;
    }
    return true;
  }
  bool operator!=(const TrajSegment_ & other) const
  {
    return !this->operator==(other);
  }
};  // struct TrajSegment_

// alias to use template instance with default allocator
using TrajSegment =
  g1_interfaces::msg::TrajSegment_<std::allocator<void>>;

// constant definitions
#if __cplusplus < 201703L
// static constexpr member variable definitions are only needed in C++14 and below, deprecated in C++17
template<typename ContainerAllocator>
constexpr uint8_t TrajSegment_<ContainerAllocator>::FREE_SPACE;
#endif  // __cplusplus < 201703L
#if __cplusplus < 201703L
// static constexpr member variable definitions are only needed in C++14 and below, deprecated in C++17
template<typename ContainerAllocator>
constexpr uint8_t TrajSegment_<ContainerAllocator>::LINEAR_SEG1;
#endif  // __cplusplus < 201703L
#if __cplusplus < 201703L
// static constexpr member variable definitions are only needed in C++14 and below, deprecated in C++17
template<typename ContainerAllocator>
constexpr uint8_t TrajSegment_<ContainerAllocator>::LINEAR_SEG2;
#endif  // __cplusplus < 201703L

}  // namespace msg

}  // namespace g1_interfaces

#endif  // G1_INTERFACES__MSG__DETAIL__TRAJ_SEGMENT__STRUCT_HPP_
