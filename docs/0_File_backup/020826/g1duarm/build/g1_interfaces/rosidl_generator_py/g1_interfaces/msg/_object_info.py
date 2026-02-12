# generated from rosidl_generator_py/resource/_idl.py.em
# with input from g1_interfaces:msg/ObjectInfo.idl
# generated code does not contain a copyright notice


# Import statements for member types

import builtins  # noqa: E402, I100

import rosidl_parser.definition  # noqa: E402, I100


class Metaclass_ObjectInfo(type):
    """Metaclass of message 'ObjectInfo'."""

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
                'g1_interfaces.msg.ObjectInfo')
            logger.debug(
                'Failed to import needed modules for type support:\n' +
                traceback.format_exc())
        else:
            cls._CREATE_ROS_MESSAGE = module.create_ros_message_msg__msg__object_info
            cls._CONVERT_FROM_PY = module.convert_from_py_msg__msg__object_info
            cls._CONVERT_TO_PY = module.convert_to_py_msg__msg__object_info
            cls._TYPE_SUPPORT = module.type_support_msg__msg__object_info
            cls._DESTROY_ROS_MESSAGE = module.destroy_ros_message_msg__msg__object_info

            from g1_interfaces.msg import ObjectClass
            if ObjectClass.__class__._TYPE_SUPPORT is None:
                ObjectClass.__class__.__import_type_support__()

    @classmethod
    def __prepare__(cls, name, bases, **kwargs):
        # list constant names here so that they appear in the help text of
        # the message class under "Data and other attributes defined here:"
        # as well as populate each message instance
        return {
        }


class ObjectInfo(metaclass=Metaclass_ObjectInfo):
    """Message class 'ObjectInfo'."""

    __slots__ = [
        '_object_id',
        '_object_class',
    ]

    _fields_and_field_types = {
        'object_id': 'int32',
        'object_class': 'g1_interfaces/ObjectClass',
    }

    SLOT_TYPES = (
        rosidl_parser.definition.BasicType('int32'),  # noqa: E501
        rosidl_parser.definition.NamespacedType(['g1_interfaces', 'msg'], 'ObjectClass'),  # noqa: E501
    )

    def __init__(self, **kwargs):
        assert all('_' + key in self.__slots__ for key in kwargs.keys()), \
            'Invalid arguments passed to constructor: %s' % \
            ', '.join(sorted(k for k in kwargs.keys() if '_' + k not in self.__slots__))
        self.object_id = kwargs.get('object_id', int())
        from g1_interfaces.msg import ObjectClass
        self.object_class = kwargs.get('object_class', ObjectClass())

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
        if self.object_id != other.object_id:
            return False
        if self.object_class != other.object_class:
            return False
        return True

    @classmethod
    def get_fields_and_field_types(cls):
        from copy import copy
        return copy(cls._fields_and_field_types)

    @builtins.property
    def object_id(self):
        """Message field 'object_id'."""
        return self._object_id

    @object_id.setter
    def object_id(self, value):
        if __debug__:
            assert \
                isinstance(value, int), \
                "The 'object_id' field must be of type 'int'"
            assert value >= -2147483648 and value < 2147483648, \
                "The 'object_id' field must be an integer in [-2147483648, 2147483647]"
        self._object_id = value

    @builtins.property
    def object_class(self):
        """Message field 'object_class'."""
        return self._object_class

    @object_class.setter
    def object_class(self, value):
        if __debug__:
            from g1_interfaces.msg import ObjectClass
            assert \
                isinstance(value, ObjectClass), \
                "The 'object_class' field must be a sub message of type 'ObjectClass'"
        self._object_class = value
