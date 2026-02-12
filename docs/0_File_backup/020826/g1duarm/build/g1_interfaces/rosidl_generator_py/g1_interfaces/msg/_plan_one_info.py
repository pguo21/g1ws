# generated from rosidl_generator_py/resource/_idl.py.em
# with input from g1_interfaces:msg/PlanOneInfo.idl
# generated code does not contain a copyright notice


# Import statements for member types

import builtins  # noqa: E402, I100

import math  # noqa: E402, I100

import rosidl_parser.definition  # noqa: E402, I100


class Metaclass_PlanOneInfo(type):
    """Metaclass of message 'PlanOneInfo'."""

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
                'g1_interfaces.msg.PlanOneInfo')
            logger.debug(
                'Failed to import needed modules for type support:\n' +
                traceback.format_exc())
        else:
            cls._CREATE_ROS_MESSAGE = module.create_ros_message_msg__msg__plan_one_info
            cls._CONVERT_FROM_PY = module.convert_from_py_msg__msg__plan_one_info
            cls._CONVERT_TO_PY = module.convert_to_py_msg__msg__plan_one_info
            cls._TYPE_SUPPORT = module.type_support_msg__msg__plan_one_info
            cls._DESTROY_ROS_MESSAGE = module.destroy_ros_message_msg__msg__plan_one_info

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


class PlanOneInfo(metaclass=Metaclass_PlanOneInfo):
    """Message class 'PlanOneInfo'."""

    __slots__ = [
        '_object_info',
        '_action_info',
        '_action_comp',
        '_traj_id',
        '_traj_planner',
        '_plan_time',
        '_traj_distance',
        '_traj_duration',
        '_max_velocity',
        '_avg_velocity',
        '_max_acceleration',
        '_avg_acceleration',
        '_num_points',
    ]

    _fields_and_field_types = {
        'object_info': 'g1_interfaces/ObjectInfo',
        'action_info': 'g1_interfaces/ActionInfo',
        'action_comp': 'g1_interfaces/ActionComp',
        'traj_id': 'int32',
        'traj_planner': 'string',
        'plan_time': 'double',
        'traj_distance': 'double',
        'traj_duration': 'double',
        'max_velocity': 'double',
        'avg_velocity': 'double',
        'max_acceleration': 'double',
        'avg_acceleration': 'double',
        'num_points': 'int32',
    }

    SLOT_TYPES = (
        rosidl_parser.definition.NamespacedType(['g1_interfaces', 'msg'], 'ObjectInfo'),  # noqa: E501
        rosidl_parser.definition.NamespacedType(['g1_interfaces', 'msg'], 'ActionInfo'),  # noqa: E501
        rosidl_parser.definition.NamespacedType(['g1_interfaces', 'msg'], 'ActionComp'),  # noqa: E501
        rosidl_parser.definition.BasicType('int32'),  # noqa: E501
        rosidl_parser.definition.UnboundedString(),  # noqa: E501
        rosidl_parser.definition.BasicType('double'),  # noqa: E501
        rosidl_parser.definition.BasicType('double'),  # noqa: E501
        rosidl_parser.definition.BasicType('double'),  # noqa: E501
        rosidl_parser.definition.BasicType('double'),  # noqa: E501
        rosidl_parser.definition.BasicType('double'),  # noqa: E501
        rosidl_parser.definition.BasicType('double'),  # noqa: E501
        rosidl_parser.definition.BasicType('double'),  # noqa: E501
        rosidl_parser.definition.BasicType('int32'),  # noqa: E501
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
        self.traj_id = kwargs.get('traj_id', int())
        self.traj_planner = kwargs.get('traj_planner', str())
        self.plan_time = kwargs.get('plan_time', float())
        self.traj_distance = kwargs.get('traj_distance', float())
        self.traj_duration = kwargs.get('traj_duration', float())
        self.max_velocity = kwargs.get('max_velocity', float())
        self.avg_velocity = kwargs.get('avg_velocity', float())
        self.max_acceleration = kwargs.get('max_acceleration', float())
        self.avg_acceleration = kwargs.get('avg_acceleration', float())
        self.num_points = kwargs.get('num_points', int())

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
        if self.traj_id != other.traj_id:
            return False
        if self.traj_planner != other.traj_planner:
            return False
        if self.plan_time != other.plan_time:
            return False
        if self.traj_distance != other.traj_distance:
            return False
        if self.traj_duration != other.traj_duration:
            return False
        if self.max_velocity != other.max_velocity:
            return False
        if self.avg_velocity != other.avg_velocity:
            return False
        if self.max_acceleration != other.max_acceleration:
            return False
        if self.avg_acceleration != other.avg_acceleration:
            return False
        if self.num_points != other.num_points:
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
    def traj_id(self):
        """Message field 'traj_id'."""
        return self._traj_id

    @traj_id.setter
    def traj_id(self, value):
        if __debug__:
            assert \
                isinstance(value, int), \
                "The 'traj_id' field must be of type 'int'"
            assert value >= -2147483648 and value < 2147483648, \
                "The 'traj_id' field must be an integer in [-2147483648, 2147483647]"
        self._traj_id = value

    @builtins.property
    def traj_planner(self):
        """Message field 'traj_planner'."""
        return self._traj_planner

    @traj_planner.setter
    def traj_planner(self, value):
        if __debug__:
            assert \
                isinstance(value, str), \
                "The 'traj_planner' field must be of type 'str'"
        self._traj_planner = value

    @builtins.property
    def plan_time(self):
        """Message field 'plan_time'."""
        return self._plan_time

    @plan_time.setter
    def plan_time(self, value):
        if __debug__:
            assert \
                isinstance(value, float), \
                "The 'plan_time' field must be of type 'float'"
            assert not (value < -1.7976931348623157e+308 or value > 1.7976931348623157e+308) or math.isinf(value), \
                "The 'plan_time' field must be a double in [-1.7976931348623157e+308, 1.7976931348623157e+308]"
        self._plan_time = value

    @builtins.property
    def traj_distance(self):
        """Message field 'traj_distance'."""
        return self._traj_distance

    @traj_distance.setter
    def traj_distance(self, value):
        if __debug__:
            assert \
                isinstance(value, float), \
                "The 'traj_distance' field must be of type 'float'"
            assert not (value < -1.7976931348623157e+308 or value > 1.7976931348623157e+308) or math.isinf(value), \
                "The 'traj_distance' field must be a double in [-1.7976931348623157e+308, 1.7976931348623157e+308]"
        self._traj_distance = value

    @builtins.property
    def traj_duration(self):
        """Message field 'traj_duration'."""
        return self._traj_duration

    @traj_duration.setter
    def traj_duration(self, value):
        if __debug__:
            assert \
                isinstance(value, float), \
                "The 'traj_duration' field must be of type 'float'"
            assert not (value < -1.7976931348623157e+308 or value > 1.7976931348623157e+308) or math.isinf(value), \
                "The 'traj_duration' field must be a double in [-1.7976931348623157e+308, 1.7976931348623157e+308]"
        self._traj_duration = value

    @builtins.property
    def max_velocity(self):
        """Message field 'max_velocity'."""
        return self._max_velocity

    @max_velocity.setter
    def max_velocity(self, value):
        if __debug__:
            assert \
                isinstance(value, float), \
                "The 'max_velocity' field must be of type 'float'"
            assert not (value < -1.7976931348623157e+308 or value > 1.7976931348623157e+308) or math.isinf(value), \
                "The 'max_velocity' field must be a double in [-1.7976931348623157e+308, 1.7976931348623157e+308]"
        self._max_velocity = value

    @builtins.property
    def avg_velocity(self):
        """Message field 'avg_velocity'."""
        return self._avg_velocity

    @avg_velocity.setter
    def avg_velocity(self, value):
        if __debug__:
            assert \
                isinstance(value, float), \
                "The 'avg_velocity' field must be of type 'float'"
            assert not (value < -1.7976931348623157e+308 or value > 1.7976931348623157e+308) or math.isinf(value), \
                "The 'avg_velocity' field must be a double in [-1.7976931348623157e+308, 1.7976931348623157e+308]"
        self._avg_velocity = value

    @builtins.property
    def max_acceleration(self):
        """Message field 'max_acceleration'."""
        return self._max_acceleration

    @max_acceleration.setter
    def max_acceleration(self, value):
        if __debug__:
            assert \
                isinstance(value, float), \
                "The 'max_acceleration' field must be of type 'float'"
            assert not (value < -1.7976931348623157e+308 or value > 1.7976931348623157e+308) or math.isinf(value), \
                "The 'max_acceleration' field must be a double in [-1.7976931348623157e+308, 1.7976931348623157e+308]"
        self._max_acceleration = value

    @builtins.property
    def avg_acceleration(self):
        """Message field 'avg_acceleration'."""
        return self._avg_acceleration

    @avg_acceleration.setter
    def avg_acceleration(self, value):
        if __debug__:
            assert \
                isinstance(value, float), \
                "The 'avg_acceleration' field must be of type 'float'"
            assert not (value < -1.7976931348623157e+308 or value > 1.7976931348623157e+308) or math.isinf(value), \
                "The 'avg_acceleration' field must be a double in [-1.7976931348623157e+308, 1.7976931348623157e+308]"
        self._avg_acceleration = value

    @builtins.property
    def num_points(self):
        """Message field 'num_points'."""
        return self._num_points

    @num_points.setter
    def num_points(self, value):
        if __debug__:
            assert \
                isinstance(value, int), \
                "The 'num_points' field must be of type 'int'"
            assert value >= -2147483648 and value < 2147483648, \
                "The 'num_points' field must be an integer in [-2147483648, 2147483647]"
        self._num_points = value
