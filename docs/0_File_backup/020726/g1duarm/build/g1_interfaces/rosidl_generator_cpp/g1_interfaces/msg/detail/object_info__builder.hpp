// generated from rosidl_generator_cpp/resource/idl__builder.hpp.em
// with input from g1_interfaces:msg/ObjectInfo.idl
// generated code does not contain a copyright notice

#ifndef G1_INTERFACES__MSG__DETAIL__OBJECT_INFO__BUILDER_HPP_
#define G1_INTERFACES__MSG__DETAIL__OBJECT_INFO__BUILDER_HPP_

#include <algorithm>
#include <utility>

#include "g1_interfaces/msg/detail/object_info__struct.hpp"
#include "rosidl_runtime_cpp/message_initialization.hpp"


namespace g1_interfaces
{

namespace msg
{

namespace builder
{

class Init_ObjectInfo_object_class
{
public:
  explicit Init_ObjectInfo_object_class(::g1_interfaces::msg::ObjectInfo & msg)
  : msg_(msg)
  {}
  ::g1_interfaces::msg::ObjectInfo object_class(::g1_interfaces::msg::ObjectInfo::_object_class_type arg)
  {
    msg_.object_class = std::move(arg);
    return std::move(msg_);
  }

private:
  ::g1_interfaces::msg::ObjectInfo msg_;
};

class Init_ObjectInfo_object_id
{
public:
  Init_ObjectInfo_object_id()
  : msg_(::rosidl_runtime_cpp::MessageInitialization::SKIP)
  {}
  Init_ObjectInfo_object_class object_id(::g1_interfaces::msg::ObjectInfo::_object_id_type arg)
  {
    msg_.object_id = std::move(arg);
    return Init_ObjectInfo_object_class(msg_);
  }

private:
  ::g1_interfaces::msg::ObjectInfo msg_;
};

}  // namespace builder

}  // namespace msg

template<typename MessageType>
auto build();

template<>
inline
auto build<::g1_interfaces::msg::ObjectInfo>()
{
  return g1_interfaces::msg::builder::Init_ObjectInfo_object_id();
}

}  // namespace g1_interfaces

#endif  // G1_INTERFACES__MSG__DETAIL__OBJECT_INFO__BUILDER_HPP_
