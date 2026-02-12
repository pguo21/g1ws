# generated from rosidl_generator_py/resource/_idl.py.em
# with input from g1_interfaces:msg/ActionInfo.idl
# generated code does not contain a copyright notice


# Import statements for member types

import builtins  # noqa: E402, I100

import rosidl_parser.definition  # noqa: E402, I100


class Metaclass_ActionInfo(type):
    """Metaclass of message 'ActionInfo'."""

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
                'g1_interfaces.msg.ActionInfo')
            logger.debug(
                'Failed to import needed modules for type support:\n' +
                traceback.format_exc())
        else:
            cls._CREATE_ROS_MESSAGE = module.create_ros_message_msg__msg__action_info
            cls._CONVERT_FROM_PY = module.convert_from_py_msg__msg__action_info
            cls._CONVERT_TO_PY = module.convert_to_py_msg__msg__action_info
            cls._TYPE_SUPPORT = module.type_support_msg__msg__action_info
            cls._DESTROY_ROS_MESSAGE = module.destroy_ros_message_msg__msg__action_info

    @classmethod
    def __prepare__(cls, name, bases, **kwargs):
        # list constant names here so that they appear in the help text of
        # the message class under "Data and other attributes defined here:"
        # as well as populate each message instance
        return {
        }


class ActionInfo(metaclass=Metaclass_ActionInfo):
    """Message class 'ActionInfo'."""

    __slots__ = [
        '_scene_id',
        '_stage_id',
        '_op_id',
    ]

    _fields_and_field_types = {
        'scene_id': 'int32',
        'stage_id': 'int32',
        'op_id': 'int32',
    }

    SLOT_TYPES = (
        rosidl_parser.definition.BasicType('int32'),  # noqa: E501
        rosidl_parser.definition.BasicType('int32'),  # noqa: E501
        rosidl_parser.definition.BasicType('int32'),  # noqa: E501
    )

    def __init__(self, **kwargs):
        assert all('_' + key in self.__slots__ for key in kwargs.keys()), \
            'Invalid arguments passed to constructor: %s' % \
            ', '.join(sorted(k for k in kwargs.keys() if '_' + k not in self.__slots__))
        self.scene_id = kwargs.get('scene_id', int())
        self.stage_id = kwargs.get('stage_id', int())
        self.op_id = kwargs.get('op_id', int())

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
        if self.scene_id != other.scene_id:
            return False
        if self.stage_id != other.stage_id:
            return False
        if self.op_id != other.op_id:
            return False
        return True

    @classmethod
    def get_fields_and_field_types(cls):
        from copy import copy
        return copy(cls._fields_and_field_types)

    @builtins.property
    def scene_id(self):
        """Message field 'scene_id'."""
        return self._scene_id

    @scene_id.setter
    def scene_id(self, value):
        if __debug__:
            assert \
                isinstance(value, int), \
                "The 'scene_id' field must be of type 'int'"
            assert value >= -2147483648 and value < 2147483648, \
                "The 'scene_id' field must be an integer in [-2147483648, 2147483647]"
        self._scene_id = value

    @builtins.property
    def stage_id(self):
        """Message field 'stage_id'."""
        return self._stage_id

    @stage_id.setter
    def stage_id(self, value):
        if __debug__:
            assert \
                isinstance(value, int), \
                "The 'stage_id' field must be of type 'int'"
            assert value >= -2147483648 and value < 2147483648, \
                "The 'stage_id' field must be an integer in [-2147483648, 2147483647]"
        self._stage_id = value

    @builtins.property
    def op_id(self):
        """Message field 'op_id'."""
        return self._op_id

    @op_id.setter
    def op_id(self, value):
        if __debug__:
            assert \
                isinstance(value, int), \
                "The 'op_id' field must be of type 'int'"
            assert value >= -2147483648 and value < 2147483648, \
                "The 'op_id' field must be an integer in [-2147483648, 2147483647]"
        self._op_id = value
