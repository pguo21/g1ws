# generated from rosidl_generator_py/resource/_idl.py.em
# with input from g1_interfaces:msg/InterfaceOutput.idl
# generated code does not contain a copyright notice


# Import statements for member types

import builtins  # noqa: E402, I100

import rosidl_parser.definition  # noqa: E402, I100


class Metaclass_InterfaceOutput(type):
    """Metaclass of message 'InterfaceOutput'."""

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
                'g1_interfaces.msg.InterfaceOutput')
            logger.debug(
                'Failed to import needed modules for type support:\n' +
                traceback.format_exc())
        else:
            cls._CREATE_ROS_MESSAGE = module.create_ros_message_msg__msg__interface_output
            cls._CONVERT_FROM_PY = module.convert_from_py_msg__msg__interface_output
            cls._CONVERT_TO_PY = module.convert_to_py_msg__msg__interface_output
            cls._TYPE_SUPPORT = module.type_support_msg__msg__interface_output
            cls._DESTROY_ROS_MESSAGE = module.destroy_ros_message_msg__msg__interface_output

            from g1_interfaces.msg import GraspTarget
            if GraspTarget.__class__._TYPE_SUPPORT is None:
                GraspTarget.__class__.__import_type_support__()

            from g1_interfaces.msg import PlaceTarget
            if PlaceTarget.__class__._TYPE_SUPPORT is None:
                PlaceTarget.__class__.__import_type_support__()

            from std_msgs.msg import Header
            if Header.__class__._TYPE_SUPPORT is None:
                Header.__class__.__import_type_support__()

    @classmethod
    def __prepare__(cls, name, bases, **kwargs):
        # list constant names here so that they appear in the help text of
        # the message class under "Data and other attributes defined here:"
        # as well as populate each message instance
        return {
        }


class InterfaceOutput(metaclass=Metaclass_InterfaceOutput):
    """Message class 'InterfaceOutput'."""

    __slots__ = [
        '_header',
        '_scene_id',
        '_task_type',
        '_arm_num',
        '_grasp_targets',
        '_place_targets',
    ]

    _fields_and_field_types = {
        'header': 'std_msgs/Header',
        'scene_id': 'int32',
        'task_type': 'string',
        'arm_num': 'string',
        'grasp_targets': 'sequence<g1_interfaces/GraspTarget>',
        'place_targets': 'sequence<g1_interfaces/PlaceTarget>',
    }

    SLOT_TYPES = (
        rosidl_parser.definition.NamespacedType(['std_msgs', 'msg'], 'Header'),  # noqa: E501
        rosidl_parser.definition.BasicType('int32'),  # noqa: E501
        rosidl_parser.definition.UnboundedString(),  # noqa: E501
        rosidl_parser.definition.UnboundedString(),  # noqa: E501
        rosidl_parser.definition.UnboundedSequence(rosidl_parser.definition.NamespacedType(['g1_interfaces', 'msg'], 'GraspTarget')),  # noqa: E501
        rosidl_parser.definition.UnboundedSequence(rosidl_parser.definition.NamespacedType(['g1_interfaces', 'msg'], 'PlaceTarget')),  # noqa: E501
    )

    def __init__(self, **kwargs):
        assert all('_' + key in self.__slots__ for key in kwargs.keys()), \
            'Invalid arguments passed to constructor: %s' % \
            ', '.join(sorted(k for k in kwargs.keys() if '_' + k not in self.__slots__))
        from std_msgs.msg import Header
        self.header = kwargs.get('header', Header())
        self.scene_id = kwargs.get('scene_id', int())
        self.task_type = kwargs.get('task_type', str())
        self.arm_num = kwargs.get('arm_num', str())
        self.grasp_targets = kwargs.get('grasp_targets', [])
        self.place_targets = kwargs.get('place_targets', [])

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
        if self.header != other.header:
            return False
        if self.scene_id != other.scene_id:
            return False
        if self.task_type != other.task_type:
            return False
        if self.arm_num != other.arm_num:
            return False
        if self.grasp_targets != other.grasp_targets:
            return False
        if self.place_targets != other.place_targets:
            return False
        return True

    @classmethod
    def get_fields_and_field_types(cls):
        from copy import copy
        return copy(cls._fields_and_field_types)

    @builtins.property
    def header(self):
        """Message field 'header'."""
        return self._header

    @header.setter
    def header(self, value):
        if __debug__:
            from std_msgs.msg import Header
            assert \
                isinstance(value, Header), \
                "The 'header' field must be a sub message of type 'Header'"
        self._header = value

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
    def task_type(self):
        """Message field 'task_type'."""
        return self._task_type

    @task_type.setter
    def task_type(self, value):
        if __debug__:
            assert \
                isinstance(value, str), \
                "The 'task_type' field must be of type 'str'"
        self._task_type = value

    @builtins.property
    def arm_num(self):
        """Message field 'arm_num'."""
        return self._arm_num

    @arm_num.setter
    def arm_num(self, value):
        if __debug__:
            assert \
                isinstance(value, str), \
                "The 'arm_num' field must be of type 'str'"
        self._arm_num = value

    @builtins.property
    def grasp_targets(self):
        """Message field 'grasp_targets'."""
        return self._grasp_targets

    @grasp_targets.setter
    def grasp_targets(self, value):
        if __debug__:
            from g1_interfaces.msg import GraspTarget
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
                 all(isinstance(v, GraspTarget) for v in value) and
                 True), \
                "The 'grasp_targets' field must be a set or sequence and each value of type 'GraspTarget'"
        self._grasp_targets = value

    @builtins.property
    def place_targets(self):
        """Message field 'place_targets'."""
        return self._place_targets

    @place_targets.setter
    def place_targets(self, value):
        if __debug__:
            from g1_interfaces.msg import PlaceTarget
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
                 all(isinstance(v, PlaceTarget) for v in value) and
                 True), \
                "The 'place_targets' field must be a set or sequence and each value of type 'PlaceTarget'"
        self._place_targets = value
