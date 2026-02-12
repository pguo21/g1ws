// generated from rosidl_generator_py/resource/_idl_support.c.em
// with input from g1_interfaces:msg/TrajComp.idl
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
#include "g1_interfaces/msg/detail/traj_comp__struct.h"
#include "g1_interfaces/msg/detail/traj_comp__functions.h"

#include "rosidl_runtime_c/string.h"
#include "rosidl_runtime_c/string_functions.h"

bool g1_interfaces__msg__traj_segment__convert_from_py(PyObject * _pymsg, void * _ros_message);
PyObject * g1_interfaces__msg__traj_segment__convert_to_py(void * raw_ros_message);

ROSIDL_GENERATOR_C_EXPORT
bool g1_interfaces__msg__traj_comp__convert_from_py(PyObject * _pymsg, void * _ros_message)
{
  // check that the passed message is of the expected Python class
  {
    char full_classname_dest[38];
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
    assert(strncmp("g1_interfaces.msg._traj_comp.TrajComp", full_classname_dest, 37) == 0);
  }
  g1_interfaces__msg__TrajComp * ros_message = _ros_message;
  {  // traj_planner
    PyObject * field = PyObject_GetAttrString(_pymsg, "traj_planner");
    if (!field) {
      return false;
    }
    assert(PyUnicode_Check(field));
    PyObject * encoded_field = PyUnicode_AsUTF8String(field);
    if (!encoded_field) {
      Py_DECREF(field);
      return false;
    }
    rosidl_runtime_c__String__assign(&ros_message->traj_planner, PyBytes_AS_STRING(encoded_field));
    Py_DECREF(encoded_field);
    Py_DECREF(field);
  }
  {  // plan_time
    PyObject * field = PyObject_GetAttrString(_pymsg, "plan_time");
    if (!field) {
      return false;
    }
    assert(PyFloat_Check(field));
    ros_message->plan_time = PyFloat_AS_DOUBLE(field);
    Py_DECREF(field);
  }
  {  // traj_distance
    PyObject * field = PyObject_GetAttrString(_pymsg, "traj_distance");
    if (!field) {
      return false;
    }
    assert(PyFloat_Check(field));
    ros_message->traj_distance = PyFloat_AS_DOUBLE(field);
    Py_DECREF(field);
  }
  {  // traj_duration
    PyObject * field = PyObject_GetAttrString(_pymsg, "traj_duration");
    if (!field) {
      return false;
    }
    assert(PyFloat_Check(field));
    ros_message->traj_duration = PyFloat_AS_DOUBLE(field);
    Py_DECREF(field);
  }
  {  // max_velocity
    PyObject * field = PyObject_GetAttrString(_pymsg, "max_velocity");
    if (!field) {
      return false;
    }
    assert(PyFloat_Check(field));
    ros_message->max_velocity = PyFloat_AS_DOUBLE(field);
    Py_DECREF(field);
  }
  {  // avg_velocity
    PyObject * field = PyObject_GetAttrString(_pymsg, "avg_velocity");
    if (!field) {
      return false;
    }
    assert(PyFloat_Check(field));
    ros_message->avg_velocity = PyFloat_AS_DOUBLE(field);
    Py_DECREF(field);
  }
  {  // max_acceleration
    PyObject * field = PyObject_GetAttrString(_pymsg, "max_acceleration");
    if (!field) {
      return false;
    }
    assert(PyFloat_Check(field));
    ros_message->max_acceleration = PyFloat_AS_DOUBLE(field);
    Py_DECREF(field);
  }
  {  // avg_acceleration
    PyObject * field = PyObject_GetAttrString(_pymsg, "avg_acceleration");
    if (!field) {
      return false;
    }
    assert(PyFloat_Check(field));
    ros_message->avg_acceleration = PyFloat_AS_DOUBLE(field);
    Py_DECREF(field);
  }
  {  // num_points
    PyObject * field = PyObject_GetAttrString(_pymsg, "num_points");
    if (!field) {
      return false;
    }
    assert(PyLong_Check(field));
    ros_message->num_points = (int32_t)PyLong_AsLong(field);
    Py_DECREF(field);
  }
  {  // planning_stage
    PyObject * field = PyObject_GetAttrString(_pymsg, "planning_stage");
    if (!field) {
      return false;
    }
    assert(PyUnicode_Check(field));
    PyObject * encoded_field = PyUnicode_AsUTF8String(field);
    if (!encoded_field) {
      Py_DECREF(field);
      return false;
    }
    rosidl_runtime_c__String__assign(&ros_message->planning_stage, PyBytes_AS_STRING(encoded_field));
    Py_DECREF(encoded_field);
    Py_DECREF(field);
  }
  {  // segment_name
    PyObject * field = PyObject_GetAttrString(_pymsg, "segment_name");
    if (!field) {
      return false;
    }
    assert(PyUnicode_Check(field));
    PyObject * encoded_field = PyUnicode_AsUTF8String(field);
    if (!encoded_field) {
      Py_DECREF(field);
      return false;
    }
    rosidl_runtime_c__String__assign(&ros_message->segment_name, PyBytes_AS_STRING(encoded_field));
    Py_DECREF(encoded_field);
    Py_DECREF(field);
  }
  {  // is_stored
    PyObject * field = PyObject_GetAttrString(_pymsg, "is_stored");
    if (!field) {
      return false;
    }
    assert(PyBool_Check(field));
    ros_message->is_stored = (Py_True == field);
    Py_DECREF(field);
  }
  {  // traj_segment
    PyObject * field = PyObject_GetAttrString(_pymsg, "traj_segment");
    if (!field) {
      return false;
    }
    if (!g1_interfaces__msg__traj_segment__convert_from_py(field, &ros_message->traj_segment)) {
      Py_DECREF(field);
      return false;
    }
    Py_DECREF(field);
  }

  return true;
}

ROSIDL_GENERATOR_C_EXPORT
PyObject * g1_interfaces__msg__traj_comp__convert_to_py(void * raw_ros_message)
{
  /* NOTE(esteve): Call constructor of TrajComp */
  PyObject * _pymessage = NULL;
  {
    PyObject * pymessage_module = PyImport_ImportModule("g1_interfaces.msg._traj_comp");
    assert(pymessage_module);
    PyObject * pymessage_class = PyObject_GetAttrString(pymessage_module, "TrajComp");
    assert(pymessage_class);
    Py_DECREF(pymessage_module);
    _pymessage = PyObject_CallObject(pymessage_class, NULL);
    Py_DECREF(pymessage_class);
    if (!_pymessage) {
      return NULL;
    }
  }
  g1_interfaces__msg__TrajComp * ros_message = (g1_interfaces__msg__TrajComp *)raw_ros_message;
  {  // traj_planner
    PyObject * field = NULL;
    field = PyUnicode_DecodeUTF8(
      ros_message->traj_planner.data,
      strlen(ros_message->traj_planner.data),
      "replace");
    if (!field) {
      return NULL;
    }
    {
      int rc = PyObject_SetAttrString(_pymessage, "traj_planner", field);
      Py_DECREF(field);
      if (rc) {
        return NULL;
      }
    }
  }
  {  // plan_time
    PyObject * field = NULL;
    field = PyFloat_FromDouble(ros_message->plan_time);
    {
      int rc = PyObject_SetAttrString(_pymessage, "plan_time", field);
      Py_DECREF(field);
      if (rc) {
        return NULL;
      }
    }
  }
  {  // traj_distance
    PyObject * field = NULL;
    field = PyFloat_FromDouble(ros_message->traj_distance);
    {
      int rc = PyObject_SetAttrString(_pymessage, "traj_distance", field);
      Py_DECREF(field);
      if (rc) {
        return NULL;
      }
    }
  }
  {  // traj_duration
    PyObject * field = NULL;
    field = PyFloat_FromDouble(ros_message->traj_duration);
    {
      int rc = PyObject_SetAttrString(_pymessage, "traj_duration", field);
      Py_DECREF(field);
      if (rc) {
        return NULL;
      }
    }
  }
  {  // max_velocity
    PyObject * field = NULL;
    field = PyFloat_FromDouble(ros_message->max_velocity);
    {
      int rc = PyObject_SetAttrString(_pymessage, "max_velocity", field);
      Py_DECREF(field);
      if (rc) {
        return NULL;
      }
    }
  }
  {  // avg_velocity
    PyObject * field = NULL;
    field = PyFloat_FromDouble(ros_message->avg_velocity);
    {
      int rc = PyObject_SetAttrString(_pymessage, "avg_velocity", field);
      Py_DECREF(field);
      if (rc) {
        return NULL;
      }
    }
  }
  {  // max_acceleration
    PyObject * field = NULL;
    field = PyFloat_FromDouble(ros_message->max_acceleration);
    {
      int rc = PyObject_SetAttrString(_pymessage, "max_acceleration", field);
      Py_DECREF(field);
      if (rc) {
        return NULL;
      }
    }
  }
  {  // avg_acceleration
    PyObject * field = NULL;
    field = PyFloat_FromDouble(ros_message->avg_acceleration);
    {
      int rc = PyObject_SetAttrString(_pymessage, "avg_acceleration", field);
      Py_DECREF(field);
      if (rc) {
        return NULL;
      }
    }
  }
  {  // num_points
    PyObject * field = NULL;
    field = PyLong_FromLong(ros_message->num_points);
    {
      int rc = PyObject_SetAttrString(_pymessage, "num_points", field);
      Py_DECREF(field);
      if (rc) {
        return NULL;
      }
    }
  }
  {  // planning_stage
    PyObject * field = NULL;
    field = PyUnicode_DecodeUTF8(
      ros_message->planning_stage.data,
      strlen(ros_message->planning_stage.data),
      "replace");
    if (!field) {
      return NULL;
    }
    {
      int rc = PyObject_SetAttrString(_pymessage, "planning_stage", field);
      Py_DECREF(field);
      if (rc) {
        return NULL;
      }
    }
  }
  {  // segment_name
    PyObject * field = NULL;
    field = PyUnicode_DecodeUTF8(
      ros_message->segment_name.data,
      strlen(ros_message->segment_name.data),
      "replace");
    if (!field) {
      return NULL;
    }
    {
      int rc = PyObject_SetAttrString(_pymessage, "segment_name", field);
      Py_DECREF(field);
      if (rc) {
        return NULL;
      }
    }
  }
  {  // is_stored
    PyObject * field = NULL;
    field = PyBool_FromLong(ros_message->is_stored ? 1 : 0);
    {
      int rc = PyObject_SetAttrString(_pymessage, "is_stored", field);
      Py_DECREF(field);
      if (rc) {
        return NULL;
      }
    }
  }
  {  // traj_segment
    PyObject * field = NULL;
    field = g1_interfaces__msg__traj_segment__convert_to_py(&ros_message->traj_segment);
    if (!field) {
      return NULL;
    }
    {
      int rc = PyObject_SetAttrString(_pymessage, "traj_segment", field);
      Py_DECREF(field);
      if (rc) {
        return NULL;
      }
    }
  }

  // ownership of _pymessage is transferred to the caller
  return _pymessage;
}
