// generated from rosidl_typesupport_introspection_cpp/resource/idl__type_support.cpp.em
// with input from g1_interfaces:msg/TrajData.idl
// generated code does not contain a copyright notice

#include "array"
#include "cstddef"
#include "string"
#include "vector"
#include "rosidl_runtime_c/message_type_support_struct.h"
#include "rosidl_typesupport_cpp/message_type_support.hpp"
#include "rosidl_typesupport_interface/macros.h"
#include "g1_interfaces/msg/detail/traj_data__struct.hpp"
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

void TrajData_init_function(
  void * message_memory, rosidl_runtime_cpp::MessageInitialization _init)
{
  new (message_memory) g1_interfaces::msg::TrajData(_init);
}

void TrajData_fini_function(void * message_memory)
{
  auto typed_message = static_cast<g1_interfaces::msg::TrajData *>(message_memory);
  typed_message->~TrajData();
}

size_t size_function__TrajData__joint_names(const void * untyped_member)
{
  const auto * member = reinterpret_cast<const std::vector<std::string> *>(untyped_member);
  return member->size();
}

const void * get_const_function__TrajData__joint_names(const void * untyped_member, size_t index)
{
  const auto & member =
    *reinterpret_cast<const std::vector<std::string> *>(untyped_member);
  return &member[index];
}

void * get_function__TrajData__joint_names(void * untyped_member, size_t index)
{
  auto & member =
    *reinterpret_cast<std::vector<std::string> *>(untyped_member);
  return &member[index];
}

void fetch_function__TrajData__joint_names(
  const void * untyped_member, size_t index, void * untyped_value)
{
  const auto & item = *reinterpret_cast<const std::string *>(
    get_const_function__TrajData__joint_names(untyped_member, index));
  auto & value = *reinterpret_cast<std::string *>(untyped_value);
  value = item;
}

void assign_function__TrajData__joint_names(
  void * untyped_member, size_t index, const void * untyped_value)
{
  auto & item = *reinterpret_cast<std::string *>(
    get_function__TrajData__joint_names(untyped_member, index));
  const auto & value = *reinterpret_cast<const std::string *>(untyped_value);
  item = value;
}

void resize_function__TrajData__joint_names(void * untyped_member, size_t size)
{
  auto * member =
    reinterpret_cast<std::vector<std::string> *>(untyped_member);
  member->resize(size);
}

size_t size_function__TrajData__q_traj_start(const void * untyped_member)
{
  const auto * member = reinterpret_cast<const std::vector<double> *>(untyped_member);
  return member->size();
}

const void * get_const_function__TrajData__q_traj_start(const void * untyped_member, size_t index)
{
  const auto & member =
    *reinterpret_cast<const std::vector<double> *>(untyped_member);
  return &member[index];
}

void * get_function__TrajData__q_traj_start(void * untyped_member, size_t index)
{
  auto & member =
    *reinterpret_cast<std::vector<double> *>(untyped_member);
  return &member[index];
}

void fetch_function__TrajData__q_traj_start(
  const void * untyped_member, size_t index, void * untyped_value)
{
  const auto & item = *reinterpret_cast<const double *>(
    get_const_function__TrajData__q_traj_start(untyped_member, index));
  auto & value = *reinterpret_cast<double *>(untyped_value);
  value = item;
}

void assign_function__TrajData__q_traj_start(
  void * untyped_member, size_t index, const void * untyped_value)
{
  auto & item = *reinterpret_cast<double *>(
    get_function__TrajData__q_traj_start(untyped_member, index));
  const auto & value = *reinterpret_cast<const double *>(untyped_value);
  item = value;
}

void resize_function__TrajData__q_traj_start(void * untyped_member, size_t size)
{
  auto * member =
    reinterpret_cast<std::vector<double> *>(untyped_member);
  member->resize(size);
}

size_t size_function__TrajData__q_traj_end(const void * untyped_member)
{
  const auto * member = reinterpret_cast<const std::vector<double> *>(untyped_member);
  return member->size();
}

const void * get_const_function__TrajData__q_traj_end(const void * untyped_member, size_t index)
{
  const auto & member =
    *reinterpret_cast<const std::vector<double> *>(untyped_member);
  return &member[index];
}

void * get_function__TrajData__q_traj_end(void * untyped_member, size_t index)
{
  auto & member =
    *reinterpret_cast<std::vector<double> *>(untyped_member);
  return &member[index];
}

void fetch_function__TrajData__q_traj_end(
  const void * untyped_member, size_t index, void * untyped_value)
{
  const auto & item = *reinterpret_cast<const double *>(
    get_const_function__TrajData__q_traj_end(untyped_member, index));
  auto & value = *reinterpret_cast<double *>(untyped_value);
  value = item;
}

void assign_function__TrajData__q_traj_end(
  void * untyped_member, size_t index, const void * untyped_value)
{
  auto & item = *reinterpret_cast<double *>(
    get_function__TrajData__q_traj_end(untyped_member, index));
  const auto & value = *reinterpret_cast<const double *>(untyped_value);
  item = value;
}

void resize_function__TrajData__q_traj_end(void * untyped_member, size_t size)
{
  auto * member =
    reinterpret_cast<std::vector<double> *>(untyped_member);
  member->resize(size);
}

size_t size_function__TrajData__points(const void * untyped_member)
{
  const auto * member = reinterpret_cast<const std::vector<g1_interfaces::msg::TrajPoint> *>(untyped_member);
  return member->size();
}

const void * get_const_function__TrajData__points(const void * untyped_member, size_t index)
{
  const auto & member =
    *reinterpret_cast<const std::vector<g1_interfaces::msg::TrajPoint> *>(untyped_member);
  return &member[index];
}

void * get_function__TrajData__points(void * untyped_member, size_t index)
{
  auto & member =
    *reinterpret_cast<std::vector<g1_interfaces::msg::TrajPoint> *>(untyped_member);
  return &member[index];
}

void fetch_function__TrajData__points(
  const void * untyped_member, size_t index, void * untyped_value)
{
  const auto & item = *reinterpret_cast<const g1_interfaces::msg::TrajPoint *>(
    get_const_function__TrajData__points(untyped_member, index));
  auto & value = *reinterpret_cast<g1_interfaces::msg::TrajPoint *>(untyped_value);
  value = item;
}

void assign_function__TrajData__points(
  void * untyped_member, size_t index, const void * untyped_value)
{
  auto & item = *reinterpret_cast<g1_interfaces::msg::TrajPoint *>(
    get_function__TrajData__points(untyped_member, index));
  const auto & value = *reinterpret_cast<const g1_interfaces::msg::TrajPoint *>(untyped_value);
  item = value;
}

void resize_function__TrajData__points(void * untyped_member, size_t size)
{
  auto * member =
    reinterpret_cast<std::vector<g1_interfaces::msg::TrajPoint> *>(untyped_member);
  member->resize(size);
}

static const ::rosidl_typesupport_introspection_cpp::MessageMember TrajData_message_member_array[4] = {
  {
    "joint_names",  // name
    ::rosidl_typesupport_introspection_cpp::ROS_TYPE_STRING,  // type
    0,  // upper bound of string
    nullptr,  // members of sub message
    true,  // is array
    0,  // array size
    false,  // is upper bound
    offsetof(g1_interfaces::msg::TrajData, joint_names),  // bytes offset in struct
    nullptr,  // default value
    size_function__TrajData__joint_names,  // size() function pointer
    get_const_function__TrajData__joint_names,  // get_const(index) function pointer
    get_function__TrajData__joint_names,  // get(index) function pointer
    fetch_function__TrajData__joint_names,  // fetch(index, &value) function pointer
    assign_function__TrajData__joint_names,  // assign(index, value) function pointer
    resize_function__TrajData__joint_names  // resize(index) function pointer
  },
  {
    "q_traj_start",  // name
    ::rosidl_typesupport_introspection_cpp::ROS_TYPE_DOUBLE,  // type
    0,  // upper bound of string
    nullptr,  // members of sub message
    true,  // is array
    0,  // array size
    false,  // is upper bound
    offsetof(g1_interfaces::msg::TrajData, q_traj_start),  // bytes offset in struct
    nullptr,  // default value
    size_function__TrajData__q_traj_start,  // size() function pointer
    get_const_function__TrajData__q_traj_start,  // get_const(index) function pointer
    get_function__TrajData__q_traj_start,  // get(index) function pointer
    fetch_function__TrajData__q_traj_start,  // fetch(index, &value) function pointer
    assign_function__TrajData__q_traj_start,  // assign(index, value) function pointer
    resize_function__TrajData__q_traj_start  // resize(index) function pointer
  },
  {
    "q_traj_end",  // name
    ::rosidl_typesupport_introspection_cpp::ROS_TYPE_DOUBLE,  // type
    0,  // upper bound of string
    nullptr,  // members of sub message
    true,  // is array
    0,  // array size
    false,  // is upper bound
    offsetof(g1_interfaces::msg::TrajData, q_traj_end),  // bytes offset in struct
    nullptr,  // default value
    size_function__TrajData__q_traj_end,  // size() function pointer
    get_const_function__TrajData__q_traj_end,  // get_const(index) function pointer
    get_function__TrajData__q_traj_end,  // get(index) function pointer
    fetch_function__TrajData__q_traj_end,  // fetch(index, &value) function pointer
    assign_function__TrajData__q_traj_end,  // assign(index, value) function pointer
    resize_function__TrajData__q_traj_end  // resize(index) function pointer
  },
  {
    "points",  // name
    ::rosidl_typesupport_introspection_cpp::ROS_TYPE_MESSAGE,  // type
    0,  // upper bound of string
    ::rosidl_typesupport_introspection_cpp::get_message_type_support_handle<g1_interfaces::msg::TrajPoint>(),  // members of sub message
    true,  // is array
    0,  // array size
    false,  // is upper bound
    offsetof(g1_interfaces::msg::TrajData, points),  // bytes offset in struct
    nullptr,  // default value
    size_function__TrajData__points,  // size() function pointer
    get_const_function__TrajData__points,  // get_const(index) function pointer
    get_function__TrajData__points,  // get(index) function pointer
    fetch_function__TrajData__points,  // fetch(index, &value) function pointer
    assign_function__TrajData__points,  // assign(index, value) function pointer
    resize_function__TrajData__points  // resize(index) function pointer
  }
};

static const ::rosidl_typesupport_introspection_cpp::MessageMembers TrajData_message_members = {
  "g1_interfaces::msg",  // message namespace
  "TrajData",  // message name
  4,  // number of fields
  sizeof(g1_interfaces::msg::TrajData),
  TrajData_message_member_array,  // message members
  TrajData_init_function,  // function to initialize message memory (memory has to be allocated)
  TrajData_fini_function  // function to terminate message instance (will not free memory)
};

static const rosidl_message_type_support_t TrajData_message_type_support_handle = {
  ::rosidl_typesupport_introspection_cpp::typesupport_identifier,
  &TrajData_message_members,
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
get_message_type_support_handle<g1_interfaces::msg::TrajData>()
{
  return &::g1_interfaces::msg::rosidl_typesupport_introspection_cpp::TrajData_message_type_support_handle;
}

}  // namespace rosidl_typesupport_introspection_cpp

#ifdef __cplusplus
extern "C"
{
#endif

ROSIDL_TYPESUPPORT_INTROSPECTION_CPP_PUBLIC
const rosidl_message_type_support_t *
ROSIDL_TYPESUPPORT_INTERFACE__MESSAGE_SYMBOL_NAME(rosidl_typesupport_introspection_cpp, g1_interfaces, msg, TrajData)() {
  return &::g1_interfaces::msg::rosidl_typesupport_introspection_cpp::TrajData_message_type_support_handle;
}

#ifdef __cplusplus
}
#endif
