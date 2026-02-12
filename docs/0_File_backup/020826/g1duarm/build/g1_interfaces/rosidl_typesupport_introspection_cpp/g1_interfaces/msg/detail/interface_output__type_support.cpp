// generated from rosidl_typesupport_introspection_cpp/resource/idl__type_support.cpp.em
// with input from g1_interfaces:msg/InterfaceOutput.idl
// generated code does not contain a copyright notice

#include "array"
#include "cstddef"
#include "string"
#include "vector"
#include "rosidl_runtime_c/message_type_support_struct.h"
#include "rosidl_typesupport_cpp/message_type_support.hpp"
#include "rosidl_typesupport_interface/macros.h"
#include "g1_interfaces/msg/detail/interface_output__struct.hpp"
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

void InterfaceOutput_init_function(
  void * message_memory, rosidl_runtime_cpp::MessageInitialization _init)
{
  new (message_memory) g1_interfaces::msg::InterfaceOutput(_init);
}

void InterfaceOutput_fini_function(void * message_memory)
{
  auto typed_message = static_cast<g1_interfaces::msg::InterfaceOutput *>(message_memory);
  typed_message->~InterfaceOutput();
}

size_t size_function__InterfaceOutput__grasp_targets(const void * untyped_member)
{
  const auto * member = reinterpret_cast<const std::vector<g1_interfaces::msg::GraspTarget> *>(untyped_member);
  return member->size();
}

const void * get_const_function__InterfaceOutput__grasp_targets(const void * untyped_member, size_t index)
{
  const auto & member =
    *reinterpret_cast<const std::vector<g1_interfaces::msg::GraspTarget> *>(untyped_member);
  return &member[index];
}

void * get_function__InterfaceOutput__grasp_targets(void * untyped_member, size_t index)
{
  auto & member =
    *reinterpret_cast<std::vector<g1_interfaces::msg::GraspTarget> *>(untyped_member);
  return &member[index];
}

void fetch_function__InterfaceOutput__grasp_targets(
  const void * untyped_member, size_t index, void * untyped_value)
{
  const auto & item = *reinterpret_cast<const g1_interfaces::msg::GraspTarget *>(
    get_const_function__InterfaceOutput__grasp_targets(untyped_member, index));
  auto & value = *reinterpret_cast<g1_interfaces::msg::GraspTarget *>(untyped_value);
  value = item;
}

void assign_function__InterfaceOutput__grasp_targets(
  void * untyped_member, size_t index, const void * untyped_value)
{
  auto & item = *reinterpret_cast<g1_interfaces::msg::GraspTarget *>(
    get_function__InterfaceOutput__grasp_targets(untyped_member, index));
  const auto & value = *reinterpret_cast<const g1_interfaces::msg::GraspTarget *>(untyped_value);
  item = value;
}

void resize_function__InterfaceOutput__grasp_targets(void * untyped_member, size_t size)
{
  auto * member =
    reinterpret_cast<std::vector<g1_interfaces::msg::GraspTarget> *>(untyped_member);
  member->resize(size);
}

size_t size_function__InterfaceOutput__place_targets(const void * untyped_member)
{
  const auto * member = reinterpret_cast<const std::vector<g1_interfaces::msg::PlaceTarget> *>(untyped_member);
  return member->size();
}

const void * get_const_function__InterfaceOutput__place_targets(const void * untyped_member, size_t index)
{
  const auto & member =
    *reinterpret_cast<const std::vector<g1_interfaces::msg::PlaceTarget> *>(untyped_member);
  return &member[index];
}

void * get_function__InterfaceOutput__place_targets(void * untyped_member, size_t index)
{
  auto & member =
    *reinterpret_cast<std::vector<g1_interfaces::msg::PlaceTarget> *>(untyped_member);
  return &member[index];
}

void fetch_function__InterfaceOutput__place_targets(
  const void * untyped_member, size_t index, void * untyped_value)
{
  const auto & item = *reinterpret_cast<const g1_interfaces::msg::PlaceTarget *>(
    get_const_function__InterfaceOutput__place_targets(untyped_member, index));
  auto & value = *reinterpret_cast<g1_interfaces::msg::PlaceTarget *>(untyped_value);
  value = item;
}

void assign_function__InterfaceOutput__place_targets(
  void * untyped_member, size_t index, const void * untyped_value)
{
  auto & item = *reinterpret_cast<g1_interfaces::msg::PlaceTarget *>(
    get_function__InterfaceOutput__place_targets(untyped_member, index));
  const auto & value = *reinterpret_cast<const g1_interfaces::msg::PlaceTarget *>(untyped_value);
  item = value;
}

void resize_function__InterfaceOutput__place_targets(void * untyped_member, size_t size)
{
  auto * member =
    reinterpret_cast<std::vector<g1_interfaces::msg::PlaceTarget> *>(untyped_member);
  member->resize(size);
}

static const ::rosidl_typesupport_introspection_cpp::MessageMember InterfaceOutput_message_member_array[6] = {
  {
    "header",  // name
    ::rosidl_typesupport_introspection_cpp::ROS_TYPE_MESSAGE,  // type
    0,  // upper bound of string
    ::rosidl_typesupport_introspection_cpp::get_message_type_support_handle<std_msgs::msg::Header>(),  // members of sub message
    false,  // is array
    0,  // array size
    false,  // is upper bound
    offsetof(g1_interfaces::msg::InterfaceOutput, header),  // bytes offset in struct
    nullptr,  // default value
    nullptr,  // size() function pointer
    nullptr,  // get_const(index) function pointer
    nullptr,  // get(index) function pointer
    nullptr,  // fetch(index, &value) function pointer
    nullptr,  // assign(index, value) function pointer
    nullptr  // resize(index) function pointer
  },
  {
    "scene_id",  // name
    ::rosidl_typesupport_introspection_cpp::ROS_TYPE_INT32,  // type
    0,  // upper bound of string
    nullptr,  // members of sub message
    false,  // is array
    0,  // array size
    false,  // is upper bound
    offsetof(g1_interfaces::msg::InterfaceOutput, scene_id),  // bytes offset in struct
    nullptr,  // default value
    nullptr,  // size() function pointer
    nullptr,  // get_const(index) function pointer
    nullptr,  // get(index) function pointer
    nullptr,  // fetch(index, &value) function pointer
    nullptr,  // assign(index, value) function pointer
    nullptr  // resize(index) function pointer
  },
  {
    "task_type",  // name
    ::rosidl_typesupport_introspection_cpp::ROS_TYPE_STRING,  // type
    0,  // upper bound of string
    nullptr,  // members of sub message
    false,  // is array
    0,  // array size
    false,  // is upper bound
    offsetof(g1_interfaces::msg::InterfaceOutput, task_type),  // bytes offset in struct
    nullptr,  // default value
    nullptr,  // size() function pointer
    nullptr,  // get_const(index) function pointer
    nullptr,  // get(index) function pointer
    nullptr,  // fetch(index, &value) function pointer
    nullptr,  // assign(index, value) function pointer
    nullptr  // resize(index) function pointer
  },
  {
    "arm_num",  // name
    ::rosidl_typesupport_introspection_cpp::ROS_TYPE_STRING,  // type
    0,  // upper bound of string
    nullptr,  // members of sub message
    false,  // is array
    0,  // array size
    false,  // is upper bound
    offsetof(g1_interfaces::msg::InterfaceOutput, arm_num),  // bytes offset in struct
    nullptr,  // default value
    nullptr,  // size() function pointer
    nullptr,  // get_const(index) function pointer
    nullptr,  // get(index) function pointer
    nullptr,  // fetch(index, &value) function pointer
    nullptr,  // assign(index, value) function pointer
    nullptr  // resize(index) function pointer
  },
  {
    "grasp_targets",  // name
    ::rosidl_typesupport_introspection_cpp::ROS_TYPE_MESSAGE,  // type
    0,  // upper bound of string
    ::rosidl_typesupport_introspection_cpp::get_message_type_support_handle<g1_interfaces::msg::GraspTarget>(),  // members of sub message
    true,  // is array
    0,  // array size
    false,  // is upper bound
    offsetof(g1_interfaces::msg::InterfaceOutput, grasp_targets),  // bytes offset in struct
    nullptr,  // default value
    size_function__InterfaceOutput__grasp_targets,  // size() function pointer
    get_const_function__InterfaceOutput__grasp_targets,  // get_const(index) function pointer
    get_function__InterfaceOutput__grasp_targets,  // get(index) function pointer
    fetch_function__InterfaceOutput__grasp_targets,  // fetch(index, &value) function pointer
    assign_function__InterfaceOutput__grasp_targets,  // assign(index, value) function pointer
    resize_function__InterfaceOutput__grasp_targets  // resize(index) function pointer
  },
  {
    "place_targets",  // name
    ::rosidl_typesupport_introspection_cpp::ROS_TYPE_MESSAGE,  // type
    0,  // upper bound of string
    ::rosidl_typesupport_introspection_cpp::get_message_type_support_handle<g1_interfaces::msg::PlaceTarget>(),  // members of sub message
    true,  // is array
    0,  // array size
    false,  // is upper bound
    offsetof(g1_interfaces::msg::InterfaceOutput, place_targets),  // bytes offset in struct
    nullptr,  // default value
    size_function__InterfaceOutput__place_targets,  // size() function pointer
    get_const_function__InterfaceOutput__place_targets,  // get_const(index) function pointer
    get_function__InterfaceOutput__place_targets,  // get(index) function pointer
    fetch_function__InterfaceOutput__place_targets,  // fetch(index, &value) function pointer
    assign_function__InterfaceOutput__place_targets,  // assign(index, value) function pointer
    resize_function__InterfaceOutput__place_targets  // resize(index) function pointer
  }
};

static const ::rosidl_typesupport_introspection_cpp::MessageMembers InterfaceOutput_message_members = {
  "g1_interfaces::msg",  // message namespace
  "InterfaceOutput",  // message name
  6,  // number of fields
  sizeof(g1_interfaces::msg::InterfaceOutput),
  InterfaceOutput_message_member_array,  // message members
  InterfaceOutput_init_function,  // function to initialize message memory (memory has to be allocated)
  InterfaceOutput_fini_function  // function to terminate message instance (will not free memory)
};

static const rosidl_message_type_support_t InterfaceOutput_message_type_support_handle = {
  ::rosidl_typesupport_introspection_cpp::typesupport_identifier,
  &InterfaceOutput_message_members,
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
get_message_type_support_handle<g1_interfaces::msg::InterfaceOutput>()
{
  return &::g1_interfaces::msg::rosidl_typesupport_introspection_cpp::InterfaceOutput_message_type_support_handle;
}

}  // namespace rosidl_typesupport_introspection_cpp

#ifdef __cplusplus
extern "C"
{
#endif

ROSIDL_TYPESUPPORT_INTROSPECTION_CPP_PUBLIC
const rosidl_message_type_support_t *
ROSIDL_TYPESUPPORT_INTERFACE__MESSAGE_SYMBOL_NAME(rosidl_typesupport_introspection_cpp, g1_interfaces, msg, InterfaceOutput)() {
  return &::g1_interfaces::msg::rosidl_typesupport_introspection_cpp::InterfaceOutput_message_type_support_handle;
}

#ifdef __cplusplus
}
#endif
