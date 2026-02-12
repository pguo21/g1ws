# generated from rosidl_generator_py/resource/_idl.py.em
# with input from g1_interfaces:msg/ExecuteMsg.idl
# generated code does not contain a copyright notice


# Import statements for member types

import builtins  # noqa: E402, I100

import rosidl_parser.definition  # noqa: E402, I100


class Metaclass_ExecuteMsg(type):
    """Metaclass of message 'ExecuteMsg'."""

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
                'g1_interfaces.msg.ExecuteMsg')
            logger.debug(
                'Failed to import needed modules for type support:\n' +
                traceback.format_exc())
        else:
            cls._CREATE_ROS_MESSAGE = module.create_ros_message_msg__msg__execute_msg
            cls._CONVERT_FROM_PY = module.convert_from_py_msg__msg__execute_msg
            cls._CONVERT_TO_PY = module.convert_to_py_msg__msg__execute_msg
            cls._TYPE_SUPPORT = module.type_support_msg__msg__execute_msg
            cls._DESTROY_ROS_MESSAGE = module.destroy_ros_message_msg__msg__execute_msg

            from g1_interfaces.msg import PlanOneInfo
            if PlanOneInfo.__class__._TYPE_SUPPORT is None:
                PlanOneInfo.__class__.__import_type_support__()

    @classmethod
    def __prepare__(cls, name, bases, **kwargs):
        # list constant names here so that they appear in the help text of
        # the message class under "Data and other attributes defined here:"
        # as well as populate each message instance
        return {
        }


class ExecuteMsg(metaclass=Metaclass_ExecuteMsg):
    """Message class 'ExecuteMsg'."""

    __slots__ = [
        '_success',
        '_plan_info',
    ]

    _fields_and_field_types = {
        'success': 'boolean',
        'plan_info': 'g1_interfaces/PlanOneInfo',
    }

    SLOT_TYPES = (
        rosidl_parser.definition.BasicType('boolean'),  # noqa: E501
        rosidl_parser.definition.NamespacedType(['g1_interfaces', 'msg'], 'PlanOneInfo'),  # noqa: E501
    )

    def __init__(self, **kwargs):
        assert all('_' + key in self.__slots__ for key in kwargs.keys()), \
            'Invalid arguments passed to constructor: %s' % \
            ', '.join(sorted(k for k in kwargs.keys() if '_' + k not in self.__slots__))
        self.success = kwargs.get('success', bool())
        from g1_interfaces.msg import PlanOneInfo
        self.plan_info = kwargs.get('plan_info', PlanOneInfo())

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
        if self.success != other.success:
            return False
        if self.plan_info != other.plan_info:
            return False
        return True

    @classmethod
    def get_fields_and_field_types(cls):
        from copy import copy
        return copy(cls._fields_and_field_types)

    @builtins.property
    def success(self):
        """Message field 'success'."""
        return self._success

    @success.setter
    def success(self, value):
        if __debug__:
            assert \
                isinstance(value, bool), \
                "The 'success' field must be of type 'bool'"
        self._success = value

    @builtins.property
    def plan_info(self):
        """Message field 'plan_info'."""
        return self._plan_info

    @plan_info.setter
    def plan_info(self, value):
        if __debug__:
            from g1_interfaces.msg import PlanOneInfo
            assert \
                isinstance(value, PlanOneInfo), \
                "The 'plan_info' field must be a sub message of type 'PlanOneInfo'"
        self._plan_info = value
