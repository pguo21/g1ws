// generated from rosidl_generator_py/resource/_idl_support.c.em
// with input from g1_interfaces:msg/IKJointsComp.idl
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
#include "g1_interfaces/msg/detail/ik_joints_comp__struct.h"
#include "g1_interfaces/msg/detail/ik_joints_comp__functions.h"

bool g1_interfaces__msg__action_comp__convert_from_py(PyObject * _pymsg, void * _ros_message);
PyObject * g1_interfaces__msg__action_comp__convert_to_py(void * raw_ros_message);

ROSIDL_GENERATOR_C_EXPORT
bool g1_interfaces__msg__ik_joints_comp__convert_from_py(PyObject * _pymsg, void * _ros_message)
{
  // check that the passed message is of the expected Python class
  {
    char full_classname_dest[47];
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
    assert(strncmp("g1_interfaces.msg._ik_joints_comp.IKJointsComp", full_classname_dest, 46) == 0);
  }
  g1_interfaces__msg__IKJointsComp * ros_message = _ros_message;
  {  // cost_displ
    PyObject * field = PyObject_GetAttrString(_pymsg, "cost_displ");
    if (!field) {
      return false;
    }
    assert(PyFloat_Check(field));
    ros_message->cost_displ = PyFloat_AS_DOUBLE(field);
    Py_DECREF(field);
  }
  {  // cost_limit
    PyObject * field = PyObject_GetAttrString(_pymsg, "cost_limit");
    if (!field) {
      return false;
    }
    assert(PyFloat_Check(field));
    ros_message->cost_limit = PyFloat_AS_DOUBLE(field);
    Py_DECREF(field);
  }
  {  // cost_manip
    PyObject * field = PyObject_GetAttrString(_pymsg, "cost_manip");
    if (!field) {
      return false;
    }
    assert(PyFloat_Check(field));
    ros_message->cost_manip = PyFloat_AS_DOUBLE(field);
    Py_DECREF(field);
  }
  {  // cost_flip
    PyObject * field = PyObject_GetAttrString(_pymsg, "cost_flip");
    if (!field) {
      return false;
    }
    assert(PyFloat_Check(field));
    ros_message->cost_flip = PyFloat_AS_DOUBLE(field);
    Py_DECREF(field);
  }
  {  // cost_total
    PyObject * field = PyObject_GetAttrString(_pymsg, "cost_total");
    if (!field) {
      return false;
    }
    assert(PyFloat_Check(field));
    ros_message->cost_total = PyFloat_AS_DOUBLE(field);
    Py_DECREF(field);
  }
  {  // action_comp
    PyObject * field = PyObject_GetAttrString(_pymsg, "action_comp");
    if (!field) {
      return false;
    }
    if (!g1_interfaces__msg__action_comp__convert_from_py(field, &ros_message->action_comp)) {
      Py_DECREF(field);
      return false;
    }
    Py_DECREF(field);
  }

  return true;
}

ROSIDL_GENERATOR_C_EXPORT
PyObject * g1_interfaces__msg__ik_joints_comp__convert_to_py(void * raw_ros_message)
{
  /* NOTE(esteve): Call constructor of IKJointsComp */
  PyObject * _pymessage = NULL;
  {
    PyObject * pymessage_module = PyImport_ImportModule("g1_interfaces.msg._ik_joints_comp");
    assert(pymessage_module);
    PyObject * pymessage_class = PyObject_GetAttrString(pymessage_module, "IKJointsComp");
    assert(pymessage_class);
    Py_DECREF(pymessage_module);
    _pymessage = PyObject_CallObject(pymessage_class, NULL);
    Py_DECREF(pymessage_class);
    if (!_pymessage) {
      return NULL;
    }
  }
  g1_interfaces__msg__IKJointsComp * ros_message = (g1_interfaces__msg__IKJointsComp *)raw_ros_message;
  {  // cost_displ
    PyObject * field = NULL;
    field = PyFloat_FromDouble(ros_message->cost_displ);
    {
      int rc = PyObject_SetAttrString(_pymessage, "cost_displ", field);
      Py_DECREF(field);
      if (rc) {
        return NULL;
      }
    }
  }
  {  // cost_limit
    PyObject * field = NULL;
    field = PyFloat_FromDouble(ros_message->cost_limit);
    {
      int rc = PyObject_SetAttrString(_pymessage, "cost_limit", field);
      Py_DECREF(field);
      if (rc) {
        return NULL;
      }
    }
  }
  {  // cost_manip
    PyObject * field = NULL;
    field = PyFloat_FromDouble(ros_message->cost_manip);
    {
      int rc = PyObject_SetAttrString(_pymessage, "cost_manip", field);
      Py_DECREF(field);
      if (rc) {
        return NULL;
      }
    }
  }
  {  // cost_flip
    PyObject * field = NULL;
    field = PyFloat_FromDouble(ros_message->cost_flip);
    {
      int rc = PyObject_SetAttrString(_pymessage, "cost_flip", field);
      Py_DECREF(field);
      if (rc) {
        return NULL;
      }
    }
  }
  {  // cost_total
    PyObject * field = NULL;
    field = PyFloat_FromDouble(ros_message->cost_total);
    {
      int rc = PyObject_SetAttrString(_pymessage, "cost_total", field);
      Py_DECREF(field);
      if (rc) {
        return NULL;
      }
    }
  }
  {  // action_comp
    PyObject * field = NULL;
    field = g1_interfaces__msg__action_comp__convert_to_py(&ros_message->action_comp);
    if (!field) {
      return NULL;
    }
    {
      int rc = PyObject_SetAttrString(_pymessage, "action_comp", field);
      Py_DECREF(field);
      if (rc) {
        return NULL;
      }
    }
  }

  // ownership of _pymessage is transferred to the caller
  return _pymessage;
}
