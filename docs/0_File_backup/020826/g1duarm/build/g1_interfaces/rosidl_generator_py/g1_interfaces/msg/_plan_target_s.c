// generated from rosidl_generator_py/resource/_idl_support.c.em
// with input from g1_interfaces:msg/PlanTarget.idl
// generated code does not contain a copyright notice
#define NPY_NO_DEPRECATED_API NPY_1_7_API_VERSION
#include <Python.h>
#include <stdbool.h>
#ifndef _WIN32
# pragma GCC diagnostic push
# pragma GCC diagnostic ignored "-Wunused-function"
#endif
#include "numpy/ndarrayobject.h"
#ifndef _WIN32
# pragma GCC diagnostic pop
#endif
#include "rosidl_runtime_c/visibility_control.h"
#include "g1_interfaces/msg/detail/plan_target__struct.h"
#include "g1_interfaces/msg/detail/plan_target__functions.h"

#include "rosidl_runtime_c/string.h"
#include "rosidl_runtime_c/string_functions.h"

bool g1_interfaces__msg__object_info__convert_from_py(PyObject * _pymsg, void * _ros_message);
PyObject * g1_interfaces__msg__object_info__convert_to_py(void * raw_ros_message);
ROSIDL_GENERATOR_C_IMPORT
bool geometry_msgs__msg__pose_stamped__convert_from_py(PyObject * _pymsg, void * _ros_message);
ROSIDL_GENERATOR_C_IMPORT
PyObject * geometry_msgs__msg__pose_stamped__convert_to_py(void * raw_ros_message);

ROSIDL_GENERATOR_C_EXPORT
bool g1_interfaces__msg__plan_target__convert_from_py(PyObject * _pymsg, void * _ros_message)
{
  // check that the passed message is of the expected Python class
  {
    char full_classname_dest[42];
    {
      char * class_name = NULL;
      char * module_name = NULL;
      {
        PyObject * class_attr = PyObject_GetAttrString(_pymsg, "__class__");
        if (class_attr) {
          PyObject * name_attr = PyObject_GetAttrString(class_attr, "__name__");
          if (name_attr) {
            class_name = (char *)PyUnicode_1BYTE_DATA(name_attr);
            Py_DECREF(name_attr);
          }
          PyObject * module_attr = PyObject_GetAttrString(class_attr, "__module__");
          if (module_attr) {
            module_name = (char *)PyUnicode_1BYTE_DATA(module_attr);
            Py_DECREF(module_attr);
          }
          Py_DECREF(class_attr);
        }
      }
      if (!class_name || !module_name) {
        return false;
      }
      snprintf(full_classname_dest, sizeof(full_classname_dest), "%s.%s", module_name, class_name);
    }
    assert(strncmp("g1_interfaces.msg._plan_target.PlanTarget", full_classname_dest, 41) == 0);
  }
  g1_interfaces__msg__PlanTarget * ros_message = _ros_message;
  {  // object_info
    PyObject * field = PyObject_GetAttrString(_pymsg, "object_info");
    if (!field) {
      return false;
    }
    if (!g1_interfaces__msg__object_info__convert_from_py(field, &ros_message->object_info)) {
      Py_DECREF(field);
      return false;
    }
    Py_DECREF(field);
  }
  {  // object_pose
    PyObject * field = PyObject_GetAttrString(_pymsg, "object_pose");
    if (!field) {
      return false;
    }
    if (!geometry_msgs__msg__pose_stamped__convert_from_py(field, &ros_message->object_pose)) {
      Py_DECREF(field);
      return false;
    }
    Py_DECREF(field);
  }
  {  // pose_type
    PyObject * field = PyObject_GetAttrString(_pymsg, "pose_type");
    if (!field) {
      return false;
    }
    assert(PyUnicode_Check(field));
    PyObject * encoded_field = PyUnicode_AsUTF8String(field);
    if (!encoded_field) {
      Py_DECREF(field);
      return false;
    }
    rosidl_runtime_c__String__assign(&ros_message->pose_type, PyBytes_AS_STRING(encoded_field));
    Py_DECREF(encoded_field);
    Py_DECREF(field);
  }
  {  // action_type
    PyObject * field = PyObject_GetAttrString(_pymsg, "action_type");
    if (!field) {
      return false;
    }
    assert(PyUnicode_Check(field));
    PyObject * encoded_field = PyUnicode_AsUTF8String(field);
    if (!encoded_field) {
      Py_DECREF(field);
      return false;
    }
    rosidl_runtime_c__String__assign(&ros_message->action_type, PyBytes_AS_STRING(encoded_field));
    Py_DECREF(encoded_field);
    Py_DECREF(field);
  }
  {  // pose_variant
    PyObject * field = PyObject_GetAttrString(_pymsg, "pose_variant");
    if (!field) {
      return false;
    }
    assert(PyUnicode_Check(field));
    PyObject * encoded_field = PyUnicode_AsUTF8String(field);
    if (!encoded_field) {
      Py_DECREF(field);
      return false;
    }
    rosidl_runtime_c__String__assign(&ros_message->pose_variant, PyBytes_AS_STRING(encoded_field));
    Py_DECREF(encoded_field);
    Py_DECREF(field);
  }
  {  // arm
    PyObject * field = PyObject_GetAttrString(_pymsg, "arm");
    if (!field) {
      return false;
    }
    assert(PyUnicode_Check(field));
    PyObject * encoded_field = PyUnicode_AsUTF8String(field);
    if (!encoded_field) {
      Py_DECREF(field);
      return false;
    }
    rosidl_runtime_c__String__assign(&ros_message->arm, PyBytes_AS_STRING(encoded_field));
    Py_DECREF(encoded_field);
    Py_DECREF(field);
  }
  {  // h_offset_enable
    PyObject * field = PyObject_GetAttrString(_pymsg, "h_offset_enable");
    if (!field) {
      return false;
    }
    assert(PyBool_Check(field));
    ros_message->h_offset_enable = (Py_True == field);
    Py_DECREF(field);
  }
  {  // h_offset_distance
    PyObject * field = PyObject_GetAttrString(_pymsg, "h_offset_distance");
    if (!field) {
      return false;
    }
    assert(PyFloat_Check(field));
    ros_message->h_offset_distance = PyFloat_AS_DOUBLE(field);
    Py_DECREF(field);
  }

  return true;
}

ROSIDL_GENERATOR_C_EXPORT
PyObject * g1_interfaces__msg__plan_target__convert_to_py(void * raw_ros_message)
{
  /* NOTE(esteve): Call constructor of PlanTarget */
  PyObject * _pymessage = NULL;
  {
    PyObject * pymessage_module = PyImport_ImportModule("g1_interfaces.msg._plan_target");
    assert(pymessage_module);
    PyObject * pymessage_class = PyObject_GetAttrString(pymessage_module, "PlanTarget");
    assert(pymessage_class);
    Py_DECREF(pymessage_module);
    _pymessage = PyObject_CallObject(pymessage_class, NULL);
    Py_DECREF(pymessage_class);
    if (!_pymessage) {
      return NULL;
    }
  }
  g1_interfaces__msg__PlanTarget * ros_message = (g1_interfaces__msg__PlanTarget *)raw_ros_message;
  {  // object_info
    PyObject * field = NULL;
    field = g1_interfaces__msg__object_info__convert_to_py(&ros_message->object_info);
    if (!field) {
      return NULL;
    }
    {
      int rc = PyObject_SetAttrString(_pymessage, "object_info", field);
      Py_DECREF(field);
      if (rc) {
        return NULL;
      }
    }
  }
  {  // object_pose
    PyObject * field = NULL;
    field = geometry_msgs__msg__pose_stamped__convert_to_py(&ros_message->object_pose);
    if (!field) {
      return NULL;
    }
    {
      int rc = PyObject_SetAttrString(_pymessage, "object_pose", field);
      Py_DECREF(field);
      if (rc) {
        return NULL;
      }
    }
  }
  {  // pose_type
    PyObject * field = NULL;
    field = PyUnicode_DecodeUTF8(
      ros_message->pose_type.data,
      strlen(ros_message->pose_type.data),
      "replace");
    if (!field) {
      return NULL;
    }
    {
      int rc = PyObject_SetAttrString(_pymessage, "pose_type", field);
      Py_DECREF(field);
      if (rc) {
        return NULL;
      }
    }
  }
  {  // action_type
    PyObject * field = NULL;
    field = PyUnicode_DecodeUTF8(
      ros_message->action_type.data,
      strlen(ros_message->action_type.data),
      "replace");
    if (!field) {
      return NULL;
    }
    {
      int rc = PyObject_SetAttrString(_pymessage, "action_type", field);
      Py_DECREF(field);
      if (rc) {
        return NULL;
      }
    }
  }
  {  // pose_variant
    PyObject * field = NULL;
    field = PyUnicode_DecodeUTF8(
      ros_message->pose_variant.data,
      strlen(ros_message->pose_variant.data),
      "replace");
    if (!field) {
      return NULL;
    }
    {
      int rc = PyObject_SetAttrString(_pymessage, "pose_variant", field);
      Py_DECREF(field);
      if (rc) {
        return NULL;
      }
    }
  }
  {  // arm
    PyObject * field = NULL;
    field = PyUnicode_DecodeUTF8(
      ros_message->arm.data,
      strlen(ros_message->arm.data),
      "replace");
    if (!field) {
      return NULL;
    }
    {
      int rc = PyObject_SetAttrString(_pymessage, "arm", field);
      Py_DECREF(field);
      if (rc) {
        return NULL;
      }
    }
  }
  {  // h_offset_enable
    PyObject * field = NULL;
    field = PyBool_FromLong(ros_message->h_offset_enable ? 1 : 0);
    {
      int rc = PyObject_SetAttrString(_pymessage, "h_offset_enable", field);
      Py_DECREF(field);
      if (rc) {
        return NULL;
      }
    }
  }
  {  // h_offset_distance
    PyObject * field = NULL;
    field = PyFloat_FromDouble(ros_message->h_offset_distance);
    {
      int rc = PyObject_SetAttrString(_pymessage, "h_offset_distance", field);
      Py_DECREF(field);
      if (rc) {
        return NULL;
      }
    }
  }

  // ownership of _pymessage is transferred to the caller
  return _pymessage;
}
