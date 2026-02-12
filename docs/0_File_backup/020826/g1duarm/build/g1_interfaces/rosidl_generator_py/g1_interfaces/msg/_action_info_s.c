// generated from rosidl_generator_py/resource/_idl_support.c.em
// with input from g1_interfaces:msg/ActionInfo.idl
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
#include "g1_interfaces/msg/detail/action_info__struct.h"
#include "g1_interfaces/msg/detail/action_info__functions.h"


ROSIDL_GENERATOR_C_EXPORT
bool g1_interfaces__msg__action_info__convert_from_py(PyObject * _pymsg, void * _ros_message)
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
    assert(strncmp("g1_interfaces.msg._action_info.ActionInfo", full_classname_dest, 41) == 0);
  }
  g1_interfaces__msg__ActionInfo * ros_message = _ros_message;
  {  // scene_id
    PyObject * field = PyObject_GetAttrString(_pymsg, "scene_id");
    if (!field) {
      return false;
    }
    assert(PyLong_Check(field));
    ros_message->scene_id = (int32_t)PyLong_AsLong(field);
    Py_DECREF(field);
  }
  {  // stage_id
    PyObject * field = PyObject_GetAttrString(_pymsg, "stage_id");
    if (!field) {
      return false;
    }
    assert(PyLong_Check(field));
    ros_message->stage_id = (int32_t)PyLong_AsLong(field);
    Py_DECREF(field);
  }
  {  // op_id
    PyObject * field = PyObject_GetAttrString(_pymsg, "op_id");
    if (!field) {
      return false;
    }
    assert(PyLong_Check(field));
    ros_message->op_id = (int32_t)PyLong_AsLong(field);
    Py_DECREF(field);
  }

  return true;
}

ROSIDL_GENERATOR_C_EXPORT
PyObject * g1_interfaces__msg__action_info__convert_to_py(void * raw_ros_message)
{
  /* NOTE(esteve): Call constructor of ActionInfo */
  PyObject * _pymessage = NULL;
  {
    PyObject * pymessage_module = PyImport_ImportModule("g1_interfaces.msg._action_info");
    assert(pymessage_module);
    PyObject * pymessage_class = PyObject_GetAttrString(pymessage_module, "ActionInfo");
    assert(pymessage_class);
    Py_DECREF(pymessage_module);
    _pymessage = PyObject_CallObject(pymessage_class, NULL);
    Py_DECREF(pymessage_class);
    if (!_pymessage) {
      return NULL;
    }
  }
  g1_interfaces__msg__ActionInfo * ros_message = (g1_interfaces__msg__ActionInfo *)raw_ros_message;
  {  // scene_id
    PyObject * field = NULL;
    field = PyLong_FromLong(ros_message->scene_id);
    {
      int rc = PyObject_SetAttrString(_pymessage, "scene_id", field);
      Py_DECREF(field);
      if (rc) {
        return NULL;
      }
    }
  }
  {  // stage_id
    PyObject * field = NULL;
    field = PyLong_FromLong(ros_message->stage_id);
    {
      int rc = PyObject_SetAttrString(_pymessage, "stage_id", field);
      Py_DECREF(field);
      if (rc) {
        return NULL;
      }
    }
  }
  {  // op_id
    PyObject * field = NULL;
    field = PyLong_FromLong(ros_message->op_id);
    {
      int rc = PyObject_SetAttrString(_pymessage, "op_id", field);
      Py_DECREF(field);
      if (rc) {
        return NULL;
      }
    }
  }

  // ownership of _pymessage is transferred to the caller
  return _pymessage;
}
