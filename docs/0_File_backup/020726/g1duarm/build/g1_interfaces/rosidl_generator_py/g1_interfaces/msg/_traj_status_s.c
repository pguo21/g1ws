// generated from rosidl_generator_py/resource/_idl_support.c.em
// with input from g1_interfaces:msg/TrajStatus.idl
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
#include "g1_interfaces/msg/detail/traj_status__struct.h"
#include "g1_interfaces/msg/detail/traj_status__functions.h"

#include "rosidl_runtime_c/primitives_sequence.h"
#include "rosidl_runtime_c/primitives_sequence_functions.h"
#include "rosidl_runtime_c/string.h"
#include "rosidl_runtime_c/string_functions.h"

// Nested array functions includes
#include "g1_interfaces/msg/detail/joint_quantity__functions.h"
// end nested array functions include
ROSIDL_GENERATOR_C_IMPORT
bool builtin_interfaces__msg__duration__convert_from_py(PyObject * _pymsg, void * _ros_message);
ROSIDL_GENERATOR_C_IMPORT
PyObject * builtin_interfaces__msg__duration__convert_to_py(void * raw_ros_message);
bool g1_interfaces__msg__joint_quantity__convert_from_py(PyObject * _pymsg, void * _ros_message);
PyObject * g1_interfaces__msg__joint_quantity__convert_to_py(void * raw_ros_message);
bool g1_interfaces__msg__joint_quantity__convert_from_py(PyObject * _pymsg, void * _ros_message);
PyObject * g1_interfaces__msg__joint_quantity__convert_to_py(void * raw_ros_message);
bool g1_interfaces__msg__joint_quantity__convert_from_py(PyObject * _pymsg, void * _ros_message);
PyObject * g1_interfaces__msg__joint_quantity__convert_to_py(void * raw_ros_message);

ROSIDL_GENERATOR_C_EXPORT
bool g1_interfaces__msg__traj_status__convert_from_py(PyObject * _pymsg, void * _ros_message)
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
    assert(strncmp("g1_interfaces.msg._traj_status.TrajStatus", full_classname_dest, 41) == 0);
  }
  g1_interfaces__msg__TrajStatus * ros_message = _ros_message;
  {  // time_use
    PyObject * field = PyObject_GetAttrString(_pymsg, "time_use");
    if (!field) {
      return false;
    }
    if (!builtin_interfaces__msg__duration__convert_from_py(field, &ros_message->time_use)) {
      Py_DECREF(field);
      return false;
    }
    Py_DECREF(field);
  }
  {  // joint_names
    PyObject * field = PyObject_GetAttrString(_pymsg, "joint_names");
    if (!field) {
      return false;
    }
    {
      PyObject * seq_field = PySequence_Fast(field, "expected a sequence in 'joint_names'");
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
      if (!rosidl_runtime_c__String__Sequence__init(&(ros_message->joint_names), size)) {
        PyErr_SetString(PyExc_RuntimeError, "unable to create String__Sequence ros_message");
        Py_DECREF(seq_field);
        Py_DECREF(field);
        return false;
      }
      rosidl_runtime_c__String * dest = ros_message->joint_names.data;
      for (Py_ssize_t i = 0; i < size; ++i) {
        PyObject * item = PySequence_Fast_GET_ITEM(seq_field, i);
        if (!item) {
          Py_DECREF(seq_field);
          Py_DECREF(field);
          return false;
        }
        assert(PyUnicode_Check(item));
        PyObject * encoded_item = PyUnicode_AsUTF8String(item);
        if (!encoded_item) {
          Py_DECREF(seq_field);
          Py_DECREF(field);
          return false;
        }
        rosidl_runtime_c__String__assign(&dest[i], PyBytes_AS_STRING(encoded_item));
        Py_DECREF(encoded_item);
      }
      Py_DECREF(seq_field);
    }
    Py_DECREF(field);
  }
  {  // joint_actual
    PyObject * field = PyObject_GetAttrString(_pymsg, "joint_actual");
    if (!field) {
      return false;
    }
    PyObject * seq_field = PySequence_Fast(field, "expected a sequence in 'joint_actual'");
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
    if (!g1_interfaces__msg__JointQuantity__Sequence__init(&(ros_message->joint_actual), size)) {
      PyErr_SetString(PyExc_RuntimeError, "unable to create g1_interfaces__msg__JointQuantity__Sequence ros_message");
      Py_DECREF(seq_field);
      Py_DECREF(field);
      return false;
    }
    g1_interfaces__msg__JointQuantity * dest = ros_message->joint_actual.data;
    for (Py_ssize_t i = 0; i < size; ++i) {
      if (!g1_interfaces__msg__joint_quantity__convert_from_py(PySequence_Fast_GET_ITEM(seq_field, i), &dest[i])) {
        Py_DECREF(seq_field);
        Py_DECREF(field);
        return false;
      }
    }
    Py_DECREF(seq_field);
    Py_DECREF(field);
  }
  {  // joint_desired
    PyObject * field = PyObject_GetAttrString(_pymsg, "joint_desired");
    if (!field) {
      return false;
    }
    PyObject * seq_field = PySequence_Fast(field, "expected a sequence in 'joint_desired'");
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
    if (!g1_interfaces__msg__JointQuantity__Sequence__init(&(ros_message->joint_desired), size)) {
      PyErr_SetString(PyExc_RuntimeError, "unable to create g1_interfaces__msg__JointQuantity__Sequence ros_message");
      Py_DECREF(seq_field);
      Py_DECREF(field);
      return false;
    }
    g1_interfaces__msg__JointQuantity * dest = ros_message->joint_desired.data;
    for (Py_ssize_t i = 0; i < size; ++i) {
      if (!g1_interfaces__msg__joint_quantity__convert_from_py(PySequence_Fast_GET_ITEM(seq_field, i), &dest[i])) {
        Py_DECREF(seq_field);
        Py_DECREF(field);
        return false;
      }
    }
    Py_DECREF(seq_field);
    Py_DECREF(field);
  }
  {  // joint_error
    PyObject * field = PyObject_GetAttrString(_pymsg, "joint_error");
    if (!field) {
      return false;
    }
    PyObject * seq_field = PySequence_Fast(field, "expected a sequence in 'joint_error'");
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
    if (!g1_interfaces__msg__JointQuantity__Sequence__init(&(ros_message->joint_error), size)) {
      PyErr_SetString(PyExc_RuntimeError, "unable to create g1_interfaces__msg__JointQuantity__Sequence ros_message");
      Py_DECREF(seq_field);
      Py_DECREF(field);
      return false;
    }
    g1_interfaces__msg__JointQuantity * dest = ros_message->joint_error.data;
    for (Py_ssize_t i = 0; i < size; ++i) {
      if (!g1_interfaces__msg__joint_quantity__convert_from_py(PySequence_Fast_GET_ITEM(seq_field, i), &dest[i])) {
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
PyObject * g1_interfaces__msg__traj_status__convert_to_py(void * raw_ros_message)
{
  /* NOTE(esteve): Call constructor of TrajStatus */
  PyObject * _pymessage = NULL;
  {
    PyObject * pymessage_module = PyImport_ImportModule("g1_interfaces.msg._traj_status");
    assert(pymessage_module);
    PyObject * pymessage_class = PyObject_GetAttrString(pymessage_module, "TrajStatus");
    assert(pymessage_class);
    Py_DECREF(pymessage_module);
    _pymessage = PyObject_CallObject(pymessage_class, NULL);
    Py_DECREF(pymessage_class);
    if (!_pymessage) {
      return NULL;
    }
  }
  g1_interfaces__msg__TrajStatus * ros_message = (g1_interfaces__msg__TrajStatus *)raw_ros_message;
  {  // time_use
    PyObject * field = NULL;
    field = builtin_interfaces__msg__duration__convert_to_py(&ros_message->time_use);
    if (!field) {
      return NULL;
    }
    {
      int rc = PyObject_SetAttrString(_pymessage, "time_use", field);
      Py_DECREF(field);
      if (rc) {
        return NULL;
      }
    }
  }
  {  // joint_names
    PyObject * field = NULL;
    size_t size = ros_message->joint_names.size;
    rosidl_runtime_c__String * src = ros_message->joint_names.data;
    field = PyList_New(size);
    if (!field) {
      return NULL;
    }
    for (size_t i = 0; i < size; ++i) {
      PyObject * decoded_item = PyUnicode_DecodeUTF8(src[i].data, strlen(src[i].data), "replace");
      if (!decoded_item) {
        return NULL;
      }
      int rc = PyList_SetItem(field, i, decoded_item);
      (void)rc;
      assert(rc == 0);
    }
    assert(PySequence_Check(field));
    {
      int rc = PyObject_SetAttrString(_pymessage, "joint_names", field);
      Py_DECREF(field);
      if (rc) {
        return NULL;
      }
    }
  }
  {  // joint_actual
    PyObject * field = NULL;
    size_t size = ros_message->joint_actual.size;
    field = PyList_New(size);
    if (!field) {
      return NULL;
    }
    g1_interfaces__msg__JointQuantity * item;
    for (size_t i = 0; i < size; ++i) {
      item = &(ros_message->joint_actual.data[i]);
      PyObject * pyitem = g1_interfaces__msg__joint_quantity__convert_to_py(item);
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
      int rc = PyObject_SetAttrString(_pymessage, "joint_actual", field);
      Py_DECREF(field);
      if (rc) {
        return NULL;
      }
    }
  }
  {  // joint_desired
    PyObject * field = NULL;
    size_t size = ros_message->joint_desired.size;
    field = PyList_New(size);
    if (!field) {
      return NULL;
    }
    g1_interfaces__msg__JointQuantity * item;
    for (size_t i = 0; i < size; ++i) {
      item = &(ros_message->joint_desired.data[i]);
      PyObject * pyitem = g1_interfaces__msg__joint_quantity__convert_to_py(item);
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
      int rc = PyObject_SetAttrString(_pymessage, "joint_desired", field);
      Py_DECREF(field);
      if (rc) {
        return NULL;
      }
    }
  }
  {  // joint_error
    PyObject * field = NULL;
    size_t size = ros_message->joint_error.size;
    field = PyList_New(size);
    if (!field) {
      return NULL;
    }
    g1_interfaces__msg__JointQuantity * item;
    for (size_t i = 0; i < size; ++i) {
      item = &(ros_message->joint_error.data[i]);
      PyObject * pyitem = g1_interfaces__msg__joint_quantity__convert_to_py(item);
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
      int rc = PyObject_SetAttrString(_pymessage, "joint_error", field);
      Py_DECREF(field);
      if (rc) {
        return NULL;
      }
    }
  }

  // ownership of _pymessage is transferred to the caller
  return _pymessage;
}
