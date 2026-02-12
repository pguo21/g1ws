# generated from rosidl_generator_py/resource/_idl.py.em
# with input from g1_interfaces:msg/TrajComp.idl
# generated code does not contain a copyright notice


# Import statements for member types

import builtins  # noqa: E402, I100

import math  # noqa: E402, I100

import rosidl_parser.definition  # noqa: E402, I100


class Metaclass_TrajComp(type):
    """Metaclass of message 'TrajComp'."""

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
                'g1_interfaces.msg.TrajComp')
            logger.debug(
                'Failed to import needed modules for type support:\n' +
                traceback.format_exc())
        else:
            cls._CREATE_ROS_MESSAGE = module.create_ros_message_msg__msg__traj_comp
            cls._CONVERT_FROM_PY = module.convert_from_py_msg__msg__traj_comp
            cls._CONVERT_TO_PY = module.convert_to_py_msg__msg__traj_comp
            cls._TYPE_SUPPORT = module.type_support_msg__msg__traj_comp
            cls._DESTROY_ROS_MESSAGE = module.destroy_ros_message_msg__msg__traj_comp

            from g1_interfaces.msg import TrajSegment
            if TrajSegment.__class__._TYPE_SUPPORT is None:
                TrajSegment.__class__.__import_type_support__()

    @classmethod
    def __prepare__(cls, name, bases, **kwargs):
        # list constant names here so that they appear in the help text of
        # the message class under "Data and other attributes defined here:"
        # as well as populate each message instance
        return {
        }


class TrajComp(metaclass=Metaclass_TrajComp):
    """Message class 'TrajComp'."""

    __slots__ = [
        '_traj_planner',
        '_plan_time',
        '_traj_distance',
        '_traj_duration',
        '_max_velocity',
        '_avg_velocity',
        '_max_acceleration',
        '_avg_acceleration',
        '_num_points',
        '_planning_stage',
        '_segment_name',
        '_is_stored',
        '_traj_segment',
    ]

    _fields_and_field_types = {
        'traj_planner': 'string',
        'plan_time': 'double',
        'traj_distance': 'double',
        'traj_duration': 'double',
        'max_velocity': 'double',
        'avg_velocity': 'double',
        'max_acceleration': 'double',
        'avg_acceleration': 'double',
        'num_points': 'int32',
        'planning_stage': 'string',
        'segment_name': 'string',
        'is_stored': 'boolean',
        'traj_segment': 'g1_interfaces/TrajSegment',
    }

    SLOT_TYPES = (
        rosidl_parser.definition.UnboundedString(),  # noqa: E501
        rosidl_parser.definition.BasicType('double'),  # noqa: E501
        rosidl_parser.definition.BasicType('double'),  # noqa: E501
        rosidl_parser.definition.BasicType('double'),  # noqa: E501
        rosidl_parser.definition.BasicType('double'),  # noqa: E501
        rosidl_parser.definition.BasicType('double'),  # noqa: E501
        rosidl_parser.definition.BasicType('double'),  # noqa: E501
        rosidl_parser.definition.BasicType('double'),  # noqa: E501
        rosidl_parser.definition.BasicType('int32'),  # noqa: E501
        rosidl_parser.definition.UnboundedString(),  # noqa: E501
        rosidl_parser.definition.UnboundedString(),  # noqa: E501
        rosidl_parser.definition.BasicType('boolean'),  # noqa: E501
        rosidl_parser.definition.NamespacedType(['g1_interfaces', 'msg'], 'TrajSegment'),  # noqa: E501
    )

    def __init__(self, **kwargs):
        assert all('_' + key in self.__slots__ for key in kwargs.keys()), \
            'Invalid arguments passed to constructor: %s' % \
            ', '.join(sorted(k for k in kwargs.keys() if '_' + k not in self.__slots__))
        self.traj_planner = kwargs.get('traj_planner', str())
        self.plan_time = kwargs.get('plan_time', float())
        self.traj_distance = kwargs.get('traj_distance', float())
        self.traj_duration = kwargs.get('traj_duration', float())
        self.max_velocity = kwargs.get('max_velocity', float())
        self.avg_velocity = kwargs.get('avg_velocity', float())
        self.max_acceleration = kwargs.get('max_acceleration', float())
        self.avg_acceleration = kwargs.get('avg_acceleration', float())
        self.num_points = kwargs.get('num_points', int())
        self.planning_stage = kwargs.get('planning_stage', str())
        self.segment_name = kwargs.get('segment_name', str())
        self.is_stored = kwargs.get('is_stored', bool())
        from g1_interfaces.msg import TrajSegment
        self.traj_segment = kwargs.get('traj_segment', TrajSegment())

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
        if self.planning_stage != other.planning_stage:
            return False
        if self.segment_name != other.segment_name:
            return False
        if self.is_stored != other.is_stored:
            return False
        if self.traj_segment != other.traj_segment:
            return False
        return True

    @classmethod
    def get_fields_and_field_types(cls):
        from copy import copy
        return copy(cls._fields_and_field_types)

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

    @builtins.property
    def planning_stage(self):
        """Message field 'planning_stage'."""
        return self._planning_stage

    @planning_stage.setter
    def planning_stage(self, value):
        if __debug__:
            assert \
                isinstance(value, str), \
                "The 'planning_stage' field must be of type 'str'"
        self._planning_stage = value

    @builtins.property
    def segment_name(self):
        """Message field 'segment_name'."""
        return self._segment_name

    @segment_name.setter
    def segment_name(self, value):
        if __debug__:
            assert \
                isinstance(value, str), \
                "The 'segment_name' field must be of type 'str'"
        self._segment_name = value

    @builtins.property
    def is_stored(self):
        """Message field 'is_stored'."""
        return self._is_stored

    @is_stored.setter
    def is_stored(self, value):
        if __debug__:
            assert \
                isinstance(value, bool), \
                "The 'is_stored' field must be of type 'bool'"
        self._is_stored = value

    @builtins.property
    def traj_segment(self):
        """Message field 'traj_segment'."""
        return self._traj_segment

    @traj_segment.setter
    def traj_segment(self, value):
        if __debug__:
            from g1_interfaces.msg import TrajSegment
            assert \
                isinstance(value, TrajSegment), \
                "The 'traj_segment' field must be a sub message of type 'TrajSegment'"
        self._traj_segment = value
