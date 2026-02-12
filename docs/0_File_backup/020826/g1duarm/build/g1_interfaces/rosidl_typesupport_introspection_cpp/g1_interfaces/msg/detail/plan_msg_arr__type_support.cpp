// generated from rosidl_typesupport_introspection_cpp/resource/idl__type_support.cpp.em
// with input from g1_interfaces:msg/PlanMsgArr.idl
// generated code does not contain a copyright notice

#include "array"
#include "cstddef"
#include "string"
#include "vector"
#include "rosidl_runtime_c/message_type_support_struct.h"
#include "rosidl_typesupport_cpp/message_type_support.hpp"
#include "rosidl_typesupport_interface/macros.h"
#include "g1_interfaces/msg/detail/plan_msg_arr__struct.hpp"
#include "rosidl_typesupport_introspection_cpp/field_types.hpp"
#include "rosidl_typesupport_introspection_cpp/identifier.hpp"
#include "rosidl_typesupport_introspection_cpp/message_introspection.hpp"
#include "rosidl_typesupport_introspection_cpp/message_type_support_decl.hpp"
#include "rosidl_typesupport_introspection_cpp/visibility_control.h"

namespace g1_interfaces
{

namespace msg
{

namespace rosidl_typesupport_introspection_cpp
{

void PlanMsgArr_init_function(
  void * message_memory, rosidl_runtime_cpp::MessageInitialization _init)
{
  new (message_memory) g1_interfaces::msg::PlanMsgArr(_init);
}

void PlanMsgArr_fini_function(void * message_memory)
{
  auto typed_message = static_cast<g1_interfaces::msg::PlanMsgArr *>(message_memory);
  typed_message->~PlanMsgArr();
}

size_t size_function__PlanMsgArr__plans(const void * untyped_member)
{
  const auto * member = reinterpret_cast<const std::vector<g1_interfaces::msg::PlanMsg> *>(untyped_member);
  return member->size();
}

const void * get_const_function__PlanMsgArr__plans(const void * untyped_member, size_t index)
{
  const auto & member =
    *reinterpret_cast<const std::vector<g1_interfaces::msg::PlanMsg> *>(untyped_member);
  return &member[index];
}

void * get_function__PlanMsgArr__plans(void * untyped_member, size_t index)
{
  auto & member =
    *reinterpret_cast<std::vector<g1_interfaces::msg::PlanMsg> *>(untyped_member);
  return &member[index];
}

void fetch_function__PlanMsgArr__plans(
  const void * untyped_member, size_t index, void * untyped_value)
{
  const auto & item = *reinterpret_cast<const g1_interfaces::msg::PlanMsg *>(
    get_const_function__PlanMsgArr__plans(untyped_member, index));
  auto & value = *reinterpret_cast<g1_interfaces::msg::PlanMsg *>(untyped_value);
  value = item;
}

void assign_function__PlanMsgArr__plans(
  void * untyped_member, size_t index, const void * untyped_value)
{
  auto & item = *reinterpret_cast<g1_interfaces::msg::PlanMsg *>(
    get_function__PlanMsgArr__plans(untyped_member, index));
  const auto & value = *reinterpret_cast<const g1_interfaces::msg::PlanMsg *>(untyped_value);
  item = value;
}

void resize_function__PlanMsgArr__plans(void * untyped_member, size_t size)
{
  auto * member =
    reinterpret_cast<std::vector<g1_interfaces::msg::PlanMsg> *>(untyped_member);
  member->resize(size);
}

static const ::rosidl_typesupport_introspection_cpp::MessageMember PlanMsgArr_message_member_array[1] = {
  {
    "plans",  // name
    ::rosidl_typesupport_introspection_cpp::ROS_TYPE_MESSAGE,  // type
    0,  // upper bound of string
    ::rosidl_typesupport_introspection_cpp::get_message_type_support_handle<g1_interfaces::msg::PlanMsg>(),  // members of sub message
    true,  // is array
    0,  // array size
    false,  // is upper bound
    offsetof(g1_interfaces::msg::PlanMsgArr, plans),  // bytes offset in struct
    nullptr,  // default value
    size_function__PlanMsgArr__plans,  // size() function pointer
    get_const_function__PlanMsgArr__plans,  // get_const(index) function pointer
    get_function__PlanMsgArr__plans,  // get(index) function pointer
    fetch_function__PlanMsgArr__plans,  // fetch(index, &value) function pointer
    assign_function__PlanMsgArr__plans,  // assign(index, value) function pointer
    resize_function__PlanMsgArr__plans  // resize(index) function pointer
  }
};

static const ::rosidl_typesupport_introspection_cpp::MessageMembers PlanMsgArr_message_members = {
  "g1_interfaces::msg",  // message namespace
  "PlanMsgArr",  // message name
  1,  // number of fields
  sizeof(g1_interfaces::msg::PlanMsgArr),
  PlanMsgArr_message_member_array,  // message members
  PlanMsgArr_init_function,  // function to initialize message memory (memory has to be allocated)
  PlanMsgArr_fini_function  // function to terminate message instance (will not free memory)
};

static const rosidl_message_type_support_t PlanMsgArr_message_type_support_handle = {
  ::rosidl_typesupport_introspection_cpp::typesupport_identifier,
  &PlanMsgArr_message_members,
  get_message_typesupport_handle_function,
};

}  // namespace rosidl_typesupport_introspection_cpp

}  // namespace msg

}  // namespace g1_interfaces


namespace rosidl_typesupport_introspection_cpp
{

template<>
ROSIDL_TYPESUPPORT_INTROSPECTION_CPP_PUBLIC
const rosidl_message_type_support_t *
get_message_type_support_handle<g1_interfaces::msg::PlanMsgArr>()
{
  return &::g1_interfaces::msg::rosidl_typesupport_introspection_cpp::PlanMsgArr_message_type_support_handle;
}

}  // namespace rosidl_typesupport_introspection_cpp

#ifdef __cplusplus
extern "C"
{
#endif

ROSIDL_TYPESUPPORT_INTROSPECTION_CPP_PUBLIC
const rosidl_message_type_support_t *
ROSIDL_TYPESUPPORT_INTERFACE__MESSAGE_SYMBOL_NAME(rosidl_typesupport_introspection_cpp, g1_interfaces, msg, PlanMsgArr)() {
  return &::g1_interfaces::msg::rosidl_typesupport_introspection_cpp::PlanMsgArr_message_type_support_handle;
}

#ifdef __cplusplus
}
#endif
