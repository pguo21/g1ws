// generated from rosidl_generator_cpp/resource/idl__builder.hpp.em
// with input from g1_interfaces:msg/ObjectClass.idl
// generated code does not contain a copyright notice

#ifndef G1_INTERFACES__MSG__DETAIL__OBJECT_CLASS__BUILDER_HPP_
#define G1_INTERFACES__MSG__DETAIL__OBJECT_CLASS__BUILDER_HPP_

#include <algorithm>
#include <utility>

#include "g1_interfaces/msg/detail/object_class__struct.hpp"
#include "rosidl_runtime_cpp/message_initialization.hpp"


namespace g1_interfaces
{

namespace msg
{

namespace builder
{

class Init_ObjectClass_type
{
public:
  explicit Init_ObjectClass_type(::g1_interfaces::msg::ObjectClass & msg)
  : msg_(msg)
  {}
  ::g1_interfaces::msg::ObjectClass type(::g1_interfaces::msg::ObjectClass::_type_type arg)
  {
    msg_.type = std::move(arg);
    return std::move(msg_);
  }

private:
  ::g1_interfaces::msg::ObjectClass msg_;
};

class Init_ObjectClass_name
{
public:
  Init_ObjectClass_name()
  : msg_(::rosidl_runtime_cpp::MessageInitialization::SKIP)
  {}
  Init_ObjectClass_type name(::g1_interfaces::msg::ObjectClass::_name_type arg)
  {
    msg_.name = std::move(arg);
    return Init_ObjectClass_type(msg_);
  }

private:
  ::g1_interfaces::msg::ObjectClass msg_;
};

}  // namespace builder

}  // namespace msg

template<typename MessageType>
auto build();

template<>
inline
auto build<::g1_interfaces::msg::ObjectClass>()
{
  return g1_interfaces::msg::builder::Init_ObjectClass_name();
}

}  // namespace g1_interfaces

#endif  // G1_INTERFACES__MSG__DETAIL__OBJECT_CLASS__BUILDER_HPP_
