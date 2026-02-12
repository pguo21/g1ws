# generated from rosidl_generator_py/resource/_idl.py.em
# with input from g1_interfaces:msg/TrajStatus.idl
# generated code does not contain a copyright notice


# Import statements for member types

import builtins  # noqa: E402, I100

import rosidl_parser.definition  # noqa: E402, I100


class Metaclass_TrajStatus(type):
    """Metaclass of message 'TrajStatus'."""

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
                'g1_interfaces.msg.TrajStatus')
            logger.debug(
                'Failed to import needed modules for type support:\n' +
                traceback.format_exc())
        else:
            cls._CREATE_ROS_MESSAGE = module.create_ros_message_msg__msg__traj_status
            cls._CONVERT_FROM_PY = module.convert_from_py_msg__msg__traj_status
            cls._CONVERT_TO_PY = module.convert_to_py_msg__msg__traj_status
            cls._TYPE_SUPPORT = module.type_support_msg__msg__traj_status
            cls._DESTROY_ROS_MESSAGE = module.destroy_ros_message_msg__msg__traj_status

            from builtin_interfaces.msg import Duration
            if Duration.__class__._TYPE_SUPPORT is None:
                Duration.__class__.__import_type_support__()

            from g1_interfaces.msg import JointQuantity
            if JointQuantity.__class__._TYPE_SUPPORT is None:
                JointQuantity.__class__.__import_type_support__()

    @classmethod
    def __prepare__(cls, name, bases, **kwargs):
        # list constant names here so that they appear in the help text of
        # the message class under "Data and other attributes defined here:"
        # as well as populate each message instance
        return {
        }


class TrajStatus(metaclass=Metaclass_TrajStatus):
    """Message class 'TrajStatus'."""

    __slots__ = [
        '_time_use',
        '_joint_names',
        '_joint_actual',
        '_joint_desired',
        '_joint_error',
    ]

    _fields_and_field_types = {
        'time_use': 'builtin_interfaces/Duration',
        'joint_names': 'sequence<string>',
        'joint_actual': 'sequence<g1_interfaces/JointQuantity>',
        'joint_desired': 'sequence<g1_interfaces/JointQuantity>',
        'joint_error': 'sequence<g1_interfaces/JointQuantity>',
    }

    SLOT_TYPES = (
        rosidl_parser.definition.NamespacedType(['builtin_interfaces', 'msg'], 'Duration'),  # noqa: E501
        rosidl_parser.definition.UnboundedSequence(rosidl_parser.definition.UnboundedString()),  # noqa: E501
        rosidl_parser.definition.UnboundedSequence(rosidl_parser.definition.NamespacedType(['g1_interfaces', 'msg'], 'JointQuantity')),  # noqa: E501
        rosidl_parser.definition.UnboundedSequence(rosidl_parser.definition.NamespacedType(['g1_interfaces', 'msg'], 'JointQuantity')),  # noqa: E501
        rosidl_parser.definition.UnboundedSequence(rosidl_parser.definition.NamespacedType(['g1_interfaces', 'msg'], 'JointQuantity')),  # noqa: E501
    )

    def __init__(self, **kwargs):
        assert all('_' + key in self.__slots__ for key in kwargs.keys()), \
            'Invalid arguments passed to constructor: %s' % \
            ', '.join(sorted(k for k in kwargs.keys() if '_' + k not in self.__slots__))
        from builtin_interfaces.msg import Duration
        self.time_use = kwargs.get('time_use', Duration())
        self.joint_names = kwargs.get('joint_names', [])
        self.joint_actual = kwargs.get('joint_actual', [])
        self.joint_desired = kwargs.get('joint_desired', [])
        self.joint_error = kwargs.get('joint_error', [])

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
        if self.time_use != other.time_use:
            return False
        if self.joint_names != other.joint_names:
            return False
        if self.joint_actual != other.joint_actual:
            return False
        if self.joint_desired != other.joint_desired:
            return False
        if self.joint_error != other.joint_error:
            return False
        return True

    @classmethod
    def get_fields_and_field_types(cls):
        from copy import copy
        return copy(cls._fields_and_field_types)

    @builtins.property
    def time_use(self):
        """Message field 'time_use'."""
        return self._time_use

    @time_use.setter
    def time_use(self, value):
        if __debug__:
            from builtin_interfaces.msg import Duration
            assert \
                isinstance(value, Duration), \
                "The 'time_use' field must be a sub message of type 'Duration'"
        self._time_use = value

    @builtins.property
    def joint_names(self):
        """Message field 'joint_names'."""
        return self._joint_names

    @joint_names.setter
    def joint_names(self, value):
        if __debug__:
            from collections.abc import Sequence
            from collections.abc import Set
            from collections import UserList
            from collections import UserString
            assert \
                ((isinstance(value, Sequence) or
                  isinstance(value, Set) or
                  isinstance(value, UserList)) and
                 not isinstance(value, str) and
                 not isinstance(value, UserString) and
                 all(isinstance(v, str) for v in value) and
                 True), \
                "The 'joint_names' field must be a set or sequence and each value of type 'str'"
        self._joint_names = value

    @builtins.property
    def joint_actual(self):
        """Message field 'joint_actual'."""
        return self._joint_actual

    @joint_actual.setter
    def joint_actual(self, value):
        if __debug__:
            from g1_interfaces.msg import JointQuantity
            from collections.abc import Sequence
            from collections.abc import Set
            from collections import UserList
            from collections import UserString
            assert \
                ((isinstance(value, Sequence) or
                  isinstance(value, Set) or
                  isinstance(value, UserList)) and
                 not isinstance(value, str) and
                 not isinstance(value, UserString) and
                 all(isinstance(v, JointQuantity) for v in value) and
                 True), \
                "The 'joint_actual' field must be a set or sequence and each value of type 'JointQuantity'"
        self._joint_actual = value

    @builtins.property
    def joint_desired(self):
        """Message field 'joint_desired'."""
        return self._joint_desired

    @joint_desired.setter
    def joint_desired(self, value):
        if __debug__:
            from g1_interfaces.msg import JointQuantity
            from collections.abc import Sequence
            from collections.abc import Set
            from collections import UserList
            from collections import UserString
            assert \
                ((isinstance(value, Sequence) or
                  isinstance(value, Set) or
                  isinstance(value, UserList)) and
                 not isinstance(value, str) and
                 not isinstance(value, UserString) and
                 all(isinstance(v, JointQuantity) for v in value) and
                 True), \
                "The 'joint_desired' field must be a set or sequence and each value of type 'JointQuantity'"
        self._joint_desired = value

    @builtins.property
    def joint_error(self):
        """Message field 'joint_error'."""
        return self._joint_error

    @joint_error.setter
    def joint_error(self, value):
        if __debug__:
            from g1_interfaces.msg import JointQuantity
            from collections.abc import Sequence
            from collections.abc import Set
            from collections import UserList
            from collections import UserString
            assert \
                ((isinstance(value, Sequence) or
                  isinstance(value, Set) or
                  isinstance(value, UserList)) and
                 not isinstance(value, str) and
                 not isinstance(value, UserString) and
                 all(isinstance(v, JointQuantity) for v in value) and
                 True), \
                "The 'joint_error' field must be a set or sequence and each value of type 'JointQuantity'"
        self._joint_error = value
