# generated from rosidl_generator_py/resource/_idl.py.em
# with input from g1_interfaces:msg/TaskStatus.idl
# generated code does not contain a copyright notice


# Import statements for member types

import builtins  # noqa: E402, I100

import math  # noqa: E402, I100

import rosidl_parser.definition  # noqa: E402, I100


class Metaclass_TaskStatus(type):
    """Metaclass of message 'TaskStatus'."""

    _CREATE_ROS_MESSAGE = None
    _CONVERT_FROM_PY = None
    _CONVERT_TO_PY = None
    _DESTROY_ROS_MESSAGE = None
    _TYPE_SUPPORT = None

    __constants = {
    }

    @classmethod
    def __import_type_support__(cls):
        try:
            from rosidl_generator_py import import_type_support
            module = import_type_support('g1_interfaces')
        except ImportError:
            import logging
            import traceback
            logger = logging.getLogger(
                'g1_interfaces.msg.TaskStatus')
            logger.debug(
                'Failed to import needed modules for type support:\n' +
                traceback.format_exc())
        else:
            cls._CREATE_ROS_MESSAGE = module.create_ros_message_msg__msg__task_status
            cls._CONVERT_FROM_PY = module.convert_from_py_msg__msg__task_status
            cls._CONVERT_TO_PY = module.convert_to_py_msg__msg__task_status
            cls._TYPE_SUPPORT = module.type_support_msg__msg__task_status
            cls._DESTROY_ROS_MESSAGE = module.destroy_ros_message_msg__msg__task_status

    @classmethod
    def __prepare__(cls, name, bases, **kwargs):
        # list constant names here so that they appear in the help text of
        # the message class under "Data and other attributes defined here:"
        # as well as populate each message instance
        return {
        }


class TaskStatus(metaclass=Metaclass_TaskStatus):
    """Message class 'TaskStatus'."""

    __slots__ = [
        '_process_time',
        '_object_completed',
        '_objects_total',
        '_status_msg',
    ]

    _fields_and_field_types = {
        'process_time': 'float',
        'object_completed': 'int32',
        'objects_total': 'int32',
        'status_msg': 'string',
    }

    SLOT_TYPES = (
        rosidl_parser.definition.BasicType('float'),  # noqa: E501
        rosidl_parser.definition.BasicType('int32'),  # noqa: E501
        rosidl_parser.definition.BasicType('int32'),  # noqa: E501
        rosidl_parser.definition.UnboundedString(),  # noqa: E501
    )

    def __init__(self, **kwargs):
        assert all('_' + key in self.__slots__ for key in kwargs.keys()), \
            'Invalid arguments passed to constructor: %s' % \
            ', '.join(sorted(k for k in kwargs.keys() if '_' + k not in self.__slots__))
        self.process_time = kwargs.get('process_time', float())
        self.object_completed = kwargs.get('object_completed', int())
        self.objects_total = kwargs.get('objects_total', int())
        self.status_msg = kwargs.get('status_msg', str())

    def __repr__(self):
        typename = self.__class__.__module__.split('.')
        typename.pop()
        typename.append(self.__class__.__name__)
        args = []
        for s, t in zip(self.__slots__, self.SLOT_TYPES):
            field = getattr(self, s)
            fieldstr = repr(field)
            # We use Python array type for fields that can be directly stored
            # in them, and "normal" sequences for everything else.  If it is
            # a type that we store in an array, strip off the 'array' portion.
            if (
                isinstance(t, rosidl_parser.definition.AbstractSequence) and
                isinstance(t.value_type, rosidl_parser.definition.BasicType) and
                t.value_type.typename in ['float', 'double', 'int8', 'uint8', 'int16', 'uint16', 'int32', 'uint32', 'int64', 'uint64']
            ):
                if len(field) == 0:
                    fieldstr = '[]'
                else:
                    assert fieldstr.startswith('array(')
                    prefix = "array('X', "
                    suffix = ')'
                    fieldstr = fieldstr[len(prefix):-len(suffix)]
            args.append(s[1:] + '=' + fieldstr)
        return '%s(%s)' % ('.'.join(typename), ', '.join(args))

    def __eq__(self, other):
        if not isinstance(other, self.__class__):
            return False
        if self.process_time != other.process_time:
            return False
        if self.object_completed != other.object_completed:
            return False
        if self.objects_total != other.objects_total:
            return False
        if self.status_msg != other.status_msg:
            return False
        return True

    @classmethod
    def get_fields_and_field_types(cls):
        from copy import copy
        return copy(cls._fields_and_field_types)

    @builtins.property
    def process_time(self):
        """Message field 'process_time'."""
        return self._process_time

    @process_time.setter
    def process_time(self, value):
        if __debug__:
            assert \
                isinstance(value, float), \
                "The 'process_time' field must be of type 'float'"
            assert not (value < -3.402823466e+38 or value > 3.402823466e+38) or math.isinf(value), \
                "The 'process_time' field must be a float in [-3.402823466e+38, 3.402823466e+38]"
        self._process_time = value

    @builtins.property
    def object_completed(self):
        """Message field 'object_completed'."""
        return self._object_completed

    @object_completed.setter
    def object_completed(self, value):
        if __debug__:
            assert \
                isinstance(value, int), \
                "The 'object_completed' field must be of type 'int'"
            assert value >= -2147483648 and value < 2147483648, \
                "The 'object_completed' field must be an integer in [-2147483648, 2147483647]"
        self._object_completed = value

    @builtins.property
    def objects_total(self):
        """Message field 'objects_total'."""
        return self._objects_total

    @objects_total.setter
    def objects_total(self, value):
        if __debug__:
            assert \
                isinstance(value, int), \
                "The 'objects_total' field must be of type 'int'"
            assert value >= -2147483648 and value < 2147483648, \
                "The 'objects_total' field must be an integer in [-2147483648, 2147483647]"
        self._objects_total = value

    @builtins.property
    def status_msg(self):
        """Message field 'status_msg'."""
        return self._status_msg

    @status_msg.setter
    def status_msg(self, value):
        if __debug__:
            assert \
                isinstance(value, str), \
                "The 'status_msg' field must be of type 'str'"
        self._status_msg = value
