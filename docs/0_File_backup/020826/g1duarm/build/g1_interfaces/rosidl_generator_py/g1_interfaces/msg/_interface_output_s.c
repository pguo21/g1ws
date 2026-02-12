// generated from rosidl_generator_py/resource/_idl_support.c.em
// with input from g1_interfaces:msg/InterfaceOutput.idl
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
#include "g1_interfaces/msg/detail/interface_output__struct.h"
#include "g1_interfaces/msg/detail/interface_output__functions.h"

#include "rosidl_runtime_c/string.h"
#include "rosidl_runtime_c/string_functions.h"

#include "rosidl_runtime_c/primitives_sequence.h"
#include "rosidl_runtime_c/primitives_sequence_functions.h"

// Nested array functions includes
#include "g1_interfaces/msg/detail/grasp_target__functions.h"
#include "g1_interfaces/msg/detail/place_target__functions.h"
// end nested array functions include
ROSIDL_GENERATOR_C_IMPORT
bool std_msgs__msg__header__convert_from_py(PyObject * _pymsg, void * _ros_message);
ROSIDL_GENERATOR_C_IMPORT
PyObject * std_msgs__msg__header__convert_to_py(void * raw_ros_message);
bool g1_interfaces__msg__grasp_target__convert_from_py(PyObject * _pymsg, void * _ros_message);
PyObject * g1_interfaces__msg__grasp_target__convert_to_py(void * raw_ros_message);
bool g1_interfaces__msg__place_target__convert_from_py(PyObject * _pymsg, void * _ros_message);
PyObject * g1_interfaces__msg__place_target__convert_to_py(void * raw_ros_message);

ROSIDL_GENERATOR_C_EXPORT
bool g1_interfaces__msg__interface_output__convert_from_py(PyObject * _pymsg, void * _ros_message)
{
  // check that the passed message is of the expected Python class
  {
    char full_classname_dest[52];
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
    assert(strncmp("g1_interfaces.msg._interface_output.InterfaceOutput", full_classname_dest, 51) == 0);
  }
  g1_interfaces__msg__InterfaceOutput * ros_message = _ros_message;
  {  // header
    PyObject * field = PyObject_GetAttrString(_pymsg, "header");
    if (!field) {
      return false;
    }
    if (!std_msgs__msg__header__convert_from_py(field, &ros_message->header)) {
      Py_DECREF(field);
      return false;
    }
    Py_DECREF(field);
  }
  {  // scene_id
    PyObject * field = PyObject_GetAttrString(_pymsg, "scene_id");
    if (!field) {
      return false;
    }
    assert(PyLong_Check(field));
    ros_message->scene_id = (int32_t)PyLong_AsLong(field);
    Py_DECREF(field);
  }
  {  // task_type
    PyObject * field = PyObject_GetAttrString(_pymsg, "task_type");
    if (!field) {
      return false;
    }
    assert(PyUnicode_Check(field));
    PyObject * encoded_field = PyUnicode_AsUTF8String(field);
    if (!encoded_field) {
      Py_DECREF(field);
      return false;
    }
    rosidl_runtime_c__String__assign(&ros_message->task_type, PyBytes_AS_STRING(encoded_field));
    Py_DECREF(encoded_field);
    Py_DECREF(field);
  }
  {  // arm_num
    PyObject * field = PyObject_GetAttrString(_pymsg, "arm_num");
    if (!field) {
      return false;
    }
    assert(PyUnicode_Check(field));
    PyObject * encoded_field = PyUnicode_AsUTF8String(field);
    if (!encoded_field) {
      Py_DECREF(field);
      return false;
    }
    rosidl_runtime_c__String__assign(&ros_message->arm_num, PyBytes_AS_STRING(encoded_field));
    Py_DECREF(encoded_field);
    Py_DECREF(field);
  }
  {  // grasp_targets
    PyObject * field = PyObject_GetAttrString(_pymsg, "grasp_targets");
    if (!field) {
      return false;
    }
    PyObject * seq_field = PySequence_Fast(field, "expected a sequence in 'grasp_targets'");
    if (!seq_field) {
      Py_DECREF(field);
      return false;
    }
    Py_ssize_t size = PySequence_Size(field);
    if (-1 == size) {
      Py_DECREF(seq_field);
      Py_DECREF(field);
      return false;
    }
    if (!g1_interfaces__msg__GraspTarget__Sequence__init(&(ros_message->grasp_targets), size)) {
      PyErr_SetString(PyExc_RuntimeError, "unable to create g1_interfaces__msg__GraspTarget__Sequence ros_message");
      Py_DECREF(seq_field);
      Py_DECREF(field);
      return false;
    }
    g1_interfaces__msg__GraspTarget * dest = ros_message->grasp_targets.data;
    for (Py_ssize_t i = 0; i < size; ++i) {
      if (!g1_interfaces__msg__grasp_target__convert_from_py(PySequence_Fast_GET_ITEM(seq_field, i), &dest[i])) {
        Py_DECREF(seq_field);
        Py_DECREF(field);
        return false;
      }
    }
    Py_DECREF(seq_field);
    Py_DECREF(field);
  }
  {  // place_targets
    PyObject * field = PyObject_GetAttrString(_pymsg, "place_targets");
    if (!field) {
      return false;
    }
    PyObject * seq_field = PySequence_Fast(field, "expected a sequence in 'place_targets'");
    if (!seq_field) {
      Py_DECREF(field);
      return false;
    }
    Py_ssize_t size = PySequence_Size(field);
    if (-1 == size) {
      Py_DECREF(seq_field);
      Py_DECREF(field);
      return false;
    }
    if (!g1_interfaces__msg__PlaceTarget__Sequence__init(&(ros_message->place_targets), size)) {
      PyErr_SetString(PyExc_RuntimeError, "unable to create g1_interfaces__msg__PlaceTarget__Sequence ros_message");
      Py_DECREF(seq_field);
      Py_DECREF(field);
      return false;
    }
    g1_interfaces__msg__PlaceTarget * dest = ros_message->place_targets.data;
    for (Py_ssize_t i = 0; i < size; ++i) {
      if (!g1_interfaces__msg__place_target__convert_from_py(PySequence_Fast_GET_ITEM(seq_field, i), &dest[i])) {
        Py_DECREF(seq_field);
        Py_DECREF(field);
        return false;
      }
    }
    Py_DECREF(seq_field);
    Py_DECREF(field);
  }

  return true;
}

ROSIDL_GENERATOR_C_EXPORT
PyObject * g1_interfaces__msg__interface_output__convert_to_py(void * raw_ros_message)
{
  /* NOTE(esteve): Call constructor of InterfaceOutput */
  PyObject * _pymessage = NULL;
  {
    PyObject * pymessage_module = PyImport_ImportModule("g1_interfaces.msg._interface_output");
    assert(pymessage_module);
    PyObject * pymessage_class = PyObject_GetAttrString(pymessage_module, "InterfaceOutput");
    assert(pymessage_class);
    Py_DECREF(pymessage_module);
    _pymessage = PyObject_CallObject(pymessage_class, NULL);
    Py_DECREF(pymessage_class);
    if (!_pymessage) {
      return NULL;
    }
  }
  g1_interfaces__msg__InterfaceOutput * ros_message = (g1_interfaces__msg__InterfaceOutput *)raw_ros_message;
  {  // header
    PyObject * field = NULL;
    field = std_msgs__msg__header__convert_to_py(&ros_message->header);
    if (!field) {
      return NULL;
    }
    {
      int rc = PyObject_SetAttrString(_pymessage, "header", field);
      Py_DECREF(field);
      if (rc) {
        return NULL;
      }
    }
  }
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
  {  // task_type
    PyObject * field = NULL;
    field = PyUnicode_DecodeUTF8(
      ros_message->task_type.data,
      strlen(ros_message->task_type.data),
      "replace");
    if (!field) {
      return NULL;
    }
    {
      int rc = PyObject_SetAttrString(_pymessage, "task_type", field);
      Py_DECREF(field);
      if (rc) {
        return NULL;
      }
    }
  }
  {  // arm_num
    PyObject * field = NULL;
    field = PyUnicode_DecodeUTF8(
      ros_message->arm_num.data,
      strlen(ros_message->arm_num.data),
      "replace");
    if (!field) {
      return NULL;
    }
    {
      int rc = PyObject_SetAttrString(_pymessage, "arm_num", field);
      Py_DECREF(field);
      if (rc) {
        return NULL;
      }
    }
  }
  {  // grasp_targets
    PyObject * field = NULL;
    size_t size = ros_message->grasp_targets.size;
    field = PyList_New(size);
    if (!field) {
      return NULL;
    }
    g1_interfaces__msg__GraspTarget * item;
    for (size_t i = 0; i < size; ++i) {
      item = &(ros_message->grasp_targets.data[i]);
      PyObject * pyitem = g1_interfaces__msg__grasp_target__convert_to_py(item);
      if (!pyitem) {
        Py_DECREF(field);
        return NULL;
      }
      int rc = PyList_SetItem(field, i, pyitem);
      (void)rc;
      assert(rc == 0);
    }
    assert(PySequence_Check(field));
    {
      int rc = PyObject_SetAttrString(_pymessage, "grasp_targets", field);
      Py_DECREF(field);
      if (rc) {
        return NULL;
      }
    }
  }
  {  // place_targets
    PyObject * field = NULL;
    size_t size = ros_message->place_targets.size;
    field = PyList_New(size);
    if (!field) {
      return NULL;
    }
    g1_interfaces__msg__PlaceTarget * item;
    for (size_t i = 0; i < size; ++i) {
      item = &(ros_message->place_targets.data[i]);
      PyObject * pyitem = g1_interfaces__msg__place_target__convert_to_py(item);
      if (!pyitem) {
        Py_DECREF(field);
        return NULL;
      }
      int rc = PyList_SetItem(field, i, pyitem);
      (void)rc;
      assert(rc == 0);
    }
    assert(PySequence_Check(field));
    {
      int rc = PyObject_SetAttrString(_pymessage, "place_targets", field);
      Py_DECREF(field);
      if (rc) {
        return NULL;
      }
    }
  }

  // ownership of _pymessage is transferred to the caller
  return _pymessage;
}
