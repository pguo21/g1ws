// generated from rosidl_typesupport_introspection_cpp/resource/idl__type_support.cpp.em
// with input from g1_interfaces:msg/TrajStatus.idl
// generated code does not contain a copyright notice

#include "array"
#include "cstddef"
#include "string"
#include "vector"
#include "rosidl_runtime_c/message_type_support_struct.h"
#include "rosidl_typesupport_cpp/message_type_support.hpp"
#include "rosidl_typesupport_interface/macros.h"
#include "g1_interfaces/msg/detail/traj_status__struct.hpp"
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

void TrajStatus_init_function(
  void * message_memory, rosidl_runtime_cpp::MessageInitialization _init)
{
  new (message_memory) g1_interfaces::msg::TrajStatus(_init);
}

void TrajStatus_fini_function(void * message_memory)
{
  auto typed_message = static_cast<g1_interfaces::msg::TrajStatus *>(message_memory);
  typed_message->~TrajStatus();
}

size_t size_function__TrajStatus__joint_names(const void * untyped_member)
{
  const auto * member = reinterpret_cast<const std::vector<std::string> *>(untyped_member);
  return member->size();
}

const void * get_const_function__TrajStatus__joint_names(const void * untyped_member, size_t index)
{
  const auto & member =
    *reinterpret_cast<const std::vector<std::string> *>(untyped_member);
  return &member[index];
}

void * get_function__TrajStatus__joint_names(void * untyped_member, size_t index)
{
  auto & member =
    *reinterpret_cast<std::vector<std::string> *>(untyped_member);
  return &member[index];
}

void fetch_function__TrajStatus__joint_names(
  const void * untyped_member, size_t index, void * untyped_value)
{
  const auto & item = *reinterpret_cast<const std::string *>(
    get_const_function__TrajStatus__joint_names(untyped_member, index));
  auto & value = *reinterpret_cast<std::string *>(untyped_value);
  value = item;
}

void assign_function__TrajStatus__joint_names(
  void * untyped_member, size_t index, const void * untyped_value)
{
  auto & item = *reinterpret_cast<std::string *>(
    get_function__TrajStatus__joint_names(untyped_member, index));
  const auto & value = *reinterpret_cast<const std::string *>(untyped_value);
  item = value;
}

void resize_function__TrajStatus__joint_names(void * untyped_member, size_t size)
{
  auto * member =
    reinterpret_cast<std::vector<std::string> *>(untyped_member);
  member->resize(size);
}

size_t size_function__TrajStatus__joint_actual(const void * untyped_member)
{
  const auto * member = reinterpret_cast<const std::vector<g1_interfaces::msg::JointQuantity> *>(untyped_member);
  return member->size();
}

const void * get_const_function__TrajStatus__joint_actual(const void * untyped_member, size_t index)
{
  const auto & member =
    *reinterpret_cast<const std::vector<g1_interfaces::msg::JointQuantity> *>(untyped_member);
  return &member[index];
}

void * get_function__TrajStatus__joint_actual(void * untyped_member, size_t index)
{
  auto & member =
    *reinterpret_cast<std::vector<g1_interfaces::msg::JointQuantity> *>(untyped_member);
  return &member[index];
}

void fetch_function__TrajStatus__joint_actual(
  const void * untyped_member, size_t index, void * untyped_value)
{
  const auto & item = *reinterpret_cast<const g1_interfaces::msg::JointQuantity *>(
    get_const_function__TrajStatus__joint_actual(untyped_member, index));
  auto & value = *reinterpret_cast<g1_interfaces::msg::JointQuantity *>(untyped_value);
  value = item;
}

void assign_function__TrajStatus__joint_actual(
  void * untyped_member, size_t index, const void * untyped_value)
{
  auto & item = *reinterpret_cast<g1_interfaces::msg::JointQuantity *>(
    get_function__TrajStatus__joint_actual(untyped_member, index));
  const auto & value = *reinterpret_cast<const g1_interfaces::msg::JointQuantity *>(untyped_value);
  item = value;
}

void resize_function__TrajStatus__joint_actual(void * untyped_member, size_t size)
{
  auto * member =
    reinterpret_cast<std::vector<g1_interfaces::msg::JointQuantity> *>(untyped_member);
  member->resize(size);
}

size_t size_function__TrajStatus__joint_desired(const void * untyped_member)
{
  const auto * member = reinterpret_cast<const std::vector<g1_interfaces::msg::JointQuantity> *>(untyped_member);
  return member->size();
}

const void * get_const_function__TrajStatus__joint_desired(const void * untyped_member, size_t index)
{
  const auto & member =
    *reinterpret_cast<const std::vector<g1_interfaces::msg::JointQuantity> *>(untyped_member);
  return &member[index];
}

void * get_function__TrajStatus__joint_desired(void * untyped_member, size_t index)
{
  auto & member =
    *reinterpret_cast<std::vector<g1_interfaces::msg::JointQuantity> *>(untyped_member);
  return &member[index];
}

void fetch_function__TrajStatus__joint_desired(
  const void * untyped_member, size_t index, void * untyped_value)
{
  const auto & item = *reinterpret_cast<const g1_interfaces::msg::JointQuantity *>(
    get_const_function__TrajStatus__joint_desired(untyped_member, index));
  auto & value = *reinterpret_cast<g1_interfaces::msg::JointQuantity *>(untyped_value);
  value = item;
}

void assign_function__TrajStatus__joint_desired(
  void * untyped_member, size_t index, const void * untyped_value)
{
  auto & item = *reinterpret_cast<g1_interfaces::msg::JointQuantity *>(
    get_function__TrajStatus__joint_desired(untyped_member, index));
  const auto & value = *reinterpret_cast<const g1_interfaces::msg::JointQuantity *>(untyped_value);
  item = value;
}

void resize_function__TrajStatus__joint_desired(void * untyped_member, size_t size)
{
  auto * member =
    reinterpret_cast<std::vector<g1_interfaces::msg::JointQuantity> *>(untyped_member);
  member->resize(size);
}

size_t size_function__TrajStatus__joint_error(const void * untyped_member)
{
  const auto * member = reinterpret_cast<const std::vector<g1_interfaces::msg::JointQuantity> *>(untyped_member);
  return member->size();
}

const void * get_const_function__TrajStatus__joint_error(const void * untyped_member, size_t index)
{
  const auto & member =
    *reinterpret_cast<const std::vector<g1_interfaces::msg::JointQuantity> *>(untyped_member);
  return &member[index];
}

void * get_function__TrajStatus__joint_error(void * untyped_member, size_t index)
{
  auto & member =
    *reinterpret_cast<std::vector<g1_interfaces::msg::JointQuantity> *>(untyped_member);
  return &member[index];
}

void fetch_function__TrajStatus__joint_error(
  const void * untyped_member, size_t index, void * untyped_value)
{
  const auto & item = *reinterpret_cast<const g1_interfaces::msg::JointQuantity *>(
    get_const_function__TrajStatus__joint_error(untyped_member, index));
  auto & value = *reinterpret_cast<g1_interfaces::msg::JointQuantity *>(untyped_value);
  value = item;
}

void assign_function__TrajStatus__joint_error(
  void * untyped_member, size_t index, const void * untyped_value)
{
  auto & item = *reinterpret_cast<g1_interfaces::msg::JointQuantity *>(
    get_function__TrajStatus__joint_error(untyped_member, index));
  const auto & value = *reinterpret_cast<const g1_interfaces::msg::JointQuantity *>(untyped_value);
  item = value;
}

void resize_function__TrajStatus__joint_error(void * untyped_member, size_t size)
{
  auto * member =
    reinterpret_cast<std::vector<g1_interfaces::msg::JointQuantity> *>(untyped_member);
  member->resize(size);
}

static const ::rosidl_typesupport_introspection_cpp::MessageMember TrajStatus_message_member_array[5] = {
  {
    "time_use",  // name
    ::rosidl_typesupport_introspection_cpp::ROS_TYPE_MESSAGE,  // type
    0,  // upper bound of string
    ::rosidl_typesupport_introspection_cpp::get_message_type_support_handle<builtin_interfaces::msg::Duration>(),  // members of sub message
    false,  // is array
    0,  // array size
    false,  // is upper bound
    offsetof(g1_interfaces::msg::TrajStatus, time_use),  // bytes offset in struct
    nullptr,  // default value
    nullptr,  // size() function pointer
    nullptr,  // get_const(index) function pointer
    nullptr,  // get(index) function pointer
    nullptr,  // fetch(index, &value) function pointer
    nullptr,  // assign(index, value) function pointer
    nullptr  // resize(index) function pointer
  },
  {
    "joint_names",  // name
    ::rosidl_typesupport_introspection_cpp::ROS_TYPE_STRING,  // type
    0,  // upper bound of string
    nullptr,  // members of sub message
    true,  // is array
    0,  // array size
    false,  // is upper bound
    offsetof(g1_interfaces::msg::TrajStatus, joint_names),  // bytes offset in struct
    nullptr,  // default value
    size_function__TrajStatus__joint_names,  // size() function pointer
    get_const_function__TrajStatus__joint_names,  // get_const(index) function pointer
    get_function__TrajStatus__joint_names,  // get(index) function pointer
    fetch_function__TrajStatus__joint_names,  // fetch(index, &value) function pointer
    assign_function__TrajStatus__joint_names,  // assign(index, value) function pointer
    resize_function__TrajStatus__joint_names  // resize(index) function pointer
  },
  {
    "joint_actual",  // name
    ::rosidl_typesupport_introspection_cpp::ROS_TYPE_MESSAGE,  // type
    0,  // upper bound of string
    ::rosidl_typesupport_introspection_cpp::get_message_type_support_handle<g1_interfaces::msg::JointQuantity>(),  // members of sub message
    true,  // is array
    0,  // array size
    false,  // is upper bound
    offsetof(g1_interfaces::msg::TrajStatus, joint_actual),  // bytes offset in struct
    nullptr,  // default value
    size_function__TrajStatus__joint_actual,  // size() function pointer
    get_const_function__TrajStatus__joint_actual,  // get_const(index) function pointer
    get_function__TrajStatus__joint_actual,  // get(index) function pointer
    fetch_function__TrajStatus__joint_actual,  // fetch(index, &value) function pointer
    assign_function__TrajStatus__joint_actual,  // assign(index, value) function pointer
    resize_function__TrajStatus__joint_actual  // resize(index) function pointer
  },
  {
    "joint_desired",  // name
    ::rosidl_typesupport_introspection_cpp::ROS_TYPE_MESSAGE,  // type
    0,  // upper bound of string
    ::rosidl_typesupport_introspection_cpp::get_message_type_support_handle<g1_interfaces::msg::JointQuantity>(),  // members of sub message
    true,  // is array
    0,  // array size
    false,  // is upper bound
    offsetof(g1_interfaces::msg::TrajStatus, joint_desired),  // bytes offset in struct
    nullptr,  // default value
    size_function__TrajStatus__joint_desired,  // size() function pointer
    get_const_function__TrajStatus__joint_desired,  // get_const(index) function pointer
    get_function__TrajStatus__joint_desired,  // get(index) function pointer
    fetch_function__TrajStatus__joint_desired,  // fetch(index, &value) function pointer
    assign_function__TrajStatus__joint_desired,  // assign(index, value) function pointer
    resize_function__TrajStatus__joint_desired  // resize(index) function pointer
  },
  {
    "joint_error",  // name
    ::rosidl_typesupport_introspection_cpp::ROS_TYPE_MESSAGE,  // type
    0,  // upper bound of string
    ::rosidl_typesupport_introspection_cpp::get_message_type_support_handle<g1_interfaces::msg::JointQuantity>(),  // members of sub message
    true,  // is array
    0,  // array size
    false,  // is upper bound
    offsetof(g1_interfaces::msg::TrajStatus, joint_error),  // bytes offset in struct
    nullptr,  // default value
    size_function__TrajStatus__joint_error,  // size() function pointer
    get_const_function__TrajStatus__joint_error,  // get_const(index) function pointer
    get_function__TrajStatus__joint_error,  // get(index) function pointer
    fetch_function__TrajStatus__joint_error,  // fetch(index, &value) function pointer
    assign_function__TrajStatus__joint_error,  // assign(index, value) function pointer
    resize_function__TrajStatus__joint_error  // resize(index) function pointer
  }
};

static const ::rosidl_typesupport_introspection_cpp::MessageMembers TrajStatus_message_members = {
  "g1_interfaces::msg",  // message namespace
  "TrajStatus",  // message name
  5,  // number of fields
  sizeof(g1_interfaces::msg::TrajStatus),
  TrajStatus_message_member_array,  // message members
  TrajStatus_init_function,  // function to initialize message memory (memory has to be allocated)
  TrajStatus_fini_function  // function to terminate message instance (will not free memory)
};

static const rosidl_message_type_support_t TrajStatus_message_type_support_handle = {
  ::rosidl_typesupport_introspection_cpp::typesupport_identifier,
  &TrajStatus_message_members,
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
get_message_type_support_handle<g1_interfaces::msg::TrajStatus>()
{
  return &::g1_interfaces::msg::rosidl_typesupport_introspection_cpp::TrajStatus_message_type_support_handle;
}

}  // namespace rosidl_typesupport_introspection_cpp

#ifdef __cplusplus
extern "C"
{
#endif

ROSIDL_TYPESUPPORT_INTROSPECTION_CPP_PUBLIC
const rosidl_message_type_support_t *
ROSIDL_TYPESUPPORT_INTERFACE__MESSAGE_SYMBOL_NAME(rosidl_typesupport_introspection_cpp, g1_interfaces, msg, TrajStatus)() {
  return &::g1_interfaces::msg::rosidl_typesupport_introspection_cpp::TrajStatus_message_type_support_handle;
}

#ifdef __cplusplus
}
#endif
