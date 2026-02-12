# generated from rosidl_generator_py/resource/_idl.py.em
# with input from g1_interfaces:msg/IKJointsComp.idl
# generated code does not contain a copyright notice


# Import statements for member types

import builtins  # noqa: E402, I100

import math  # noqa: E402, I100

import rosidl_parser.definition  # noqa: E402, I100


class Metaclass_IKJointsComp(type):
    """Metaclass of message 'IKJointsComp'."""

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
                'g1_interfaces.msg.IKJointsComp')
            logger.debug(
                'Failed to import needed modules for type support:\n' +
                traceback.format_exc())
        else:
            cls._CREATE_ROS_MESSAGE = module.create_ros_message_msg__msg__ik_joints_comp
            cls._CONVERT_FROM_PY = module.convert_from_py_msg__msg__ik_joints_comp
            cls._CONVERT_TO_PY = module.convert_to_py_msg__msg__ik_joints_comp
            cls._TYPE_SUPPORT = module.type_support_msg__msg__ik_joints_comp
            cls._DESTROY_ROS_MESSAGE = module.destroy_ros_message_msg__msg__ik_joints_comp

            from g1_interfaces.msg import ActionComp
            if ActionComp.__class__._TYPE_SUPPORT is None:
                ActionComp.__class__.__import_type_support__()

    @classmethod
    def __prepare__(cls, name, bases, **kwargs):
        # list constant names here so that they appear in the help text of
        # the message class under "Data and other attributes defined here:"
        # as well as populate each message instance
        return {
        }


class IKJointsComp(metaclass=Metaclass_IKJointsComp):
    """Message class 'IKJointsComp'."""

    __slots__ = [
        '_cost_displ',
        '_cost_limit',
        '_cost_manip',
        '_cost_flip',
        '_cost_total',
        '_action_comp',
    ]

    _fields_and_field_types = {
        'cost_displ': 'double',
        'cost_limit': 'double',
        'cost_manip': 'double',
        'cost_flip': 'double',
        'cost_total': 'double',
        'action_comp': 'g1_interfaces/ActionComp',
    }

    SLOT_TYPES = (
        rosidl_parser.definition.BasicType('double'),  # noqa: E501
        rosidl_parser.definition.BasicType('double'),  # noqa: E501
        rosidl_parser.definition.BasicType('double'),  # noqa: E501
        rosidl_parser.definition.BasicType('double'),  # noqa: E501
        rosidl_parser.definition.BasicType('double'),  # noqa: E501
        rosidl_parser.definition.NamespacedType(['g1_interfaces', 'msg'], 'ActionComp'),  # noqa: E501
    )

    def __init__(self, **kwargs):
        assert all('_' + key in self.__slots__ for key in kwargs.keys()), \
            'Invalid arguments passed to constructor: %s' % \
            ', '.join(sorted(k for k in kwargs.keys() if '_' + k not in self.__slots__))
        self.cost_displ = kwargs.get('cost_displ', float())
        self.cost_limit = kwargs.get('cost_limit', float())
        self.cost_manip = kwargs.get('cost_manip', float())
        self.cost_flip = kwargs.get('cost_flip', float())
        self.cost_total = kwargs.get('cost_total', float())
        from g1_interfaces.msg import ActionComp
        self.action_comp = kwargs.get('action_comp', ActionComp())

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
        if self.cost_displ != other.cost_displ:
            return False
        if self.cost_limit != other.cost_limit:
            return False
        if self.cost_manip != other.cost_manip:
            return False
        if self.cost_flip != other.cost_flip:
            return False
        if self.cost_total != other.cost_total:
            return False
        if self.action_comp != other.action_comp:
            return False
        return True

    @classmethod
    def get_fields_and_field_types(cls):
        from copy import copy
        return copy(cls._fields_and_field_types)

    @builtins.property
    def cost_displ(self):
        """Message field 'cost_displ'."""
        return self._cost_displ

    @cost_displ.setter
    def cost_displ(self, value):
        if __debug__:
            assert \
                isinstance(value, float), \
                "The 'cost_displ' field must be of type 'float'"
            assert not (value < -1.7976931348623157e+308 or value > 1.7976931348623157e+308) or math.isinf(value), \
                "The 'cost_displ' field must be a double in [-1.7976931348623157e+308, 1.7976931348623157e+308]"
        self._cost_displ = value

    @builtins.property
    def cost_limit(self):
        """Message field 'cost_limit'."""
        return self._cost_limit

    @cost_limit.setter
    def cost_limit(self, value):
        if __debug__:
            assert \
                isinstance(value, float), \
                "The 'cost_limit' field must be of type 'float'"
            assert not (value < -1.7976931348623157e+308 or value > 1.7976931348623157e+308) or math.isinf(value), \
                "The 'cost_limit' field must be a double in [-1.7976931348623157e+308, 1.7976931348623157e+308]"
        self._cost_limit = value

    @builtins.property
    def cost_manip(self):
        """Message field 'cost_manip'."""
        return self._cost_manip

    @cost_manip.setter
    def cost_manip(self, value):
        if __debug__:
            assert \
                isinstance(value, float), \
                "The 'cost_manip' field must be of type 'float'"
            assert not (value < -1.7976931348623157e+308 or value > 1.7976931348623157e+308) or math.isinf(value), \
                "The 'cost_manip' field must be a double in [-1.7976931348623157e+308, 1.7976931348623157e+308]"
        self._cost_manip = value

    @builtins.property
    def cost_flip(self):
        """Message field 'cost_flip'."""
        return self._cost_flip

    @cost_flip.setter
    def cost_flip(self, value):
        if __debug__:
            assert \
                isinstance(value, float), \
                "The 'cost_flip' field must be of type 'float'"
            assert not (value < -1.7976931348623157e+308 or value > 1.7976931348623157e+308) or math.isinf(value), \
                "The 'cost_flip' field must be a double in [-1.7976931348623157e+308, 1.7976931348623157e+308]"
        self._cost_flip = value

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
