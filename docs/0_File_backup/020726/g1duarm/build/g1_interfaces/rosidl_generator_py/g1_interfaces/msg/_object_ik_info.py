# generated from rosidl_generator_py/resource/_idl.py.em
# with input from g1_interfaces:msg/ObjectIKInfo.idl
# generated code does not contain a copyright notice


# Import statements for member types

import builtins  # noqa: E402, I100

import math  # noqa: E402, I100

import rosidl_parser.definition  # noqa: E402, I100


class Metaclass_ObjectIKInfo(type):
    """Metaclass of message 'ObjectIKInfo'."""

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
                'g1_interfaces.msg.ObjectIKInfo')
            logger.debug(
                'Failed to import needed modules for type support:\n' +
                traceback.format_exc())
        else:
            cls._CREATE_ROS_MESSAGE = module.create_ros_message_msg__msg__object_ik_info
            cls._CONVERT_FROM_PY = module.convert_from_py_msg__msg__object_ik_info
            cls._CONVERT_TO_PY = module.convert_to_py_msg__msg__object_ik_info
            cls._TYPE_SUPPORT = module.type_support_msg__msg__object_ik_info
            cls._DESTROY_ROS_MESSAGE = module.destroy_ros_message_msg__msg__object_ik_info

            from g1_interfaces.msg import ActionComp
            if ActionComp.__class__._TYPE_SUPPORT is None:
                ActionComp.__class__.__import_type_support__()

            from g1_interfaces.msg import ActionInfo
            if ActionInfo.__class__._TYPE_SUPPORT is None:
                ActionInfo.__class__.__import_type_support__()

            from g1_interfaces.msg import ObjectInfo
            if ObjectInfo.__class__._TYPE_SUPPORT is None:
                ObjectInfo.__class__.__import_type_support__()

    @classmethod
    def __prepare__(cls, name, bases, **kwargs):
        # list constant names here so that they appear in the help text of
        # the message class under "Data and other attributes defined here:"
        # as well as populate each message instance
        return {
        }


class ObjectIKInfo(metaclass=Metaclass_ObjectIKInfo):
    """Message class 'ObjectIKInfo'."""

    __slots__ = [
        '_object_info',
        '_action_info',
        '_action_comp',
        '_q_sol_id',
        '_cost_total',
    ]

    _fields_and_field_types = {
        'object_info': 'g1_interfaces/ObjectInfo',
        'action_info': 'g1_interfaces/ActionInfo',
        'action_comp': 'g1_interfaces/ActionComp',
        'q_sol_id': 'int32',
        'cost_total': 'double',
    }

    SLOT_TYPES = (
        rosidl_parser.definition.NamespacedType(['g1_interfaces', 'msg'], 'ObjectInfo'),  # noqa: E501
        rosidl_parser.definition.NamespacedType(['g1_interfaces', 'msg'], 'ActionInfo'),  # noqa: E501
        rosidl_parser.definition.NamespacedType(['g1_interfaces', 'msg'], 'ActionComp'),  # noqa: E501
        rosidl_parser.definition.BasicType('int32'),  # noqa: E501
        rosidl_parser.definition.BasicType('double'),  # noqa: E501
    )

    def __init__(self, **kwargs):
        assert all('_' + key in self.__slots__ for key in kwargs.keys()), \
            'Invalid arguments passed to constructor: %s' % \
            ', '.join(sorted(k for k in kwargs.keys() if '_' + k not in self.__slots__))
        from g1_interfaces.msg import ObjectInfo
        self.object_info = kwargs.get('object_info', ObjectInfo())
        from g1_interfaces.msg import ActionInfo
        self.action_info = kwargs.get('action_info', ActionInfo())
        from g1_interfaces.msg import ActionComp
        self.action_comp = kwargs.get('action_comp', ActionComp())
        self.q_sol_id = kwargs.get('q_sol_id', int())
        self.cost_total = kwargs.get('cost_total', float())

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
        if self.object_info != other.object_info:
            return False
        if self.action_info != other.action_info:
            return False
        if self.action_comp != other.action_comp:
            return False
        if self.q_sol_id != other.q_sol_id:
            return False
        if self.cost_total != other.cost_total:
            return False
        return True

    @classmethod
    def get_fields_and_field_types(cls):
        from copy import copy
        return copy(cls._fields_and_field_types)

    @builtins.property
    def object_info(self):
        """Message field 'object_info'."""
        return self._object_info

    @object_info.setter
    def object_info(self, value):
        if __debug__:
            from g1_interfaces.msg import ObjectInfo
            assert \
                isinstance(value, ObjectInfo), \
                "The 'object_info' field must be a sub message of type 'ObjectInfo'"
        self._object_info = value

    @builtins.property
    def action_info(self):
        """Message field 'action_info'."""
        return self._action_info

    @action_info.setter
    def action_info(self, value):
        if __debug__:
            from g1_interfaces.msg import ActionInfo
            assert \
                isinstance(value, ActionInfo), \
                "The 'action_info' field must be a sub message of type 'ActionInfo'"
        self._action_info = value

    @builtins.property
    def action_comp(self):
        """Message field 'action_comp'."""
        return self._action_comp

    @action_comp.setter
    def action_comp(self, value):
        if __debug__:
            from g1_interfaces.msg import ActionComp
            assert \
                isinstance(value, ActionComp), \
                "The 'action_comp' field must be a sub message of type 'ActionComp'"
        self._action_comp = value

    @builtins.property
    def q_sol_id(self):
        """Message field 'q_sol_id'."""
        return self._q_sol_id

    @q_sol_id.setter
    def q_sol_id(self, value):
        if __debug__:
            assert \
                isinstance(value, int), \
                "The 'q_sol_id' field must be of type 'int'"
            assert value >= -2147483648 and value < 2147483648, \
                "The 'q_sol_id' field must be an integer in [-2147483648, 2147483647]"
        self._q_sol_id = value

    @builtins.property
    def cost_total(self):
        """Message field 'cost_total'."""
        return self._cost_total

    @cost_total.setter
    def cost_total(self, value):
        if __debug__:
            assert \
                isinstance(value, float), \
                "The 'cost_total' field must be of type 'float'"
            assert not (value < -1.7976931348623157e+308 or value > 1.7976931348623157e+308) or math.isinf(value), \
                "The 'cost_total' field must be a double in [-1.7976931348623157e+308, 1.7976931348623157e+308]"
        self._cost_total = value
