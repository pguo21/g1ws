# generated from rosidl_generator_py/resource/_idl.py.em
# with input from g1_interfaces:msg/PlanTarget.idl
# generated code does not contain a copyright notice


# Import statements for member types

import builtins  # noqa: E402, I100

import math  # noqa: E402, I100

import rosidl_parser.definition  # noqa: E402, I100


class Metaclass_PlanTarget(type):
    """Metaclass of message 'PlanTarget'."""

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
                'g1_interfaces.msg.PlanTarget')
            logger.debug(
                'Failed to import needed modules for type support:\n' +
                traceback.format_exc())
        else:
            cls._CREATE_ROS_MESSAGE = module.create_ros_message_msg__msg__plan_target
            cls._CONVERT_FROM_PY = module.convert_from_py_msg__msg__plan_target
            cls._CONVERT_TO_PY = module.convert_to_py_msg__msg__plan_target
            cls._TYPE_SUPPORT = module.type_support_msg__msg__plan_target
            cls._DESTROY_ROS_MESSAGE = module.destroy_ros_message_msg__msg__plan_target

            from g1_interfaces.msg import ObjectInfo
            if ObjectInfo.__class__._TYPE_SUPPORT is None:
                ObjectInfo.__class__.__import_type_support__()

            from geometry_msgs.msg import PoseStamped
            if PoseStamped.__class__._TYPE_SUPPORT is None:
                PoseStamped.__class__.__import_type_support__()

    @classmethod
    def __prepare__(cls, name, bases, **kwargs):
        # list constant names here so that they appear in the help text of
        # the message class under "Data and other attributes defined here:"
        # as well as populate each message instance
        return {
        }


class PlanTarget(metaclass=Metaclass_PlanTarget):
    """Message class 'PlanTarget'."""

    __slots__ = [
        '_object_info',
        '_object_pose',
        '_pose_type',
        '_action_type',
        '_pose_variant',
        '_arm',
        '_h_offset_enable',
        '_h_offset_distance',
    ]

    _fields_and_field_types = {
        'object_info': 'g1_interfaces/ObjectInfo',
        'object_pose': 'geometry_msgs/PoseStamped',
        'pose_type': 'string',
        'action_type': 'string',
        'pose_variant': 'string',
        'arm': 'string',
        'h_offset_enable': 'boolean',
        'h_offset_distance': 'double',
    }

    SLOT_TYPES = (
        rosidl_parser.definition.NamespacedType(['g1_interfaces', 'msg'], 'ObjectInfo'),  # noqa: E501
        rosidl_parser.definition.NamespacedType(['geometry_msgs', 'msg'], 'PoseStamped'),  # noqa: E501
        rosidl_parser.definition.UnboundedString(),  # noqa: E501
        rosidl_parser.definition.UnboundedString(),  # noqa: E501
        rosidl_parser.definition.UnboundedString(),  # noqa: E501
        rosidl_parser.definition.UnboundedString(),  # noqa: E501
        rosidl_parser.definition.BasicType('boolean'),  # noqa: E501
        rosidl_parser.definition.BasicType('double'),  # noqa: E501
    )

    def __init__(self, **kwargs):
        assert all('_' + key in self.__slots__ for key in kwargs.keys()), \
            'Invalid arguments passed to constructor: %s' % \
            ', '.join(sorted(k for k in kwargs.keys() if '_' + k not in self.__slots__))
        from g1_interfaces.msg import ObjectInfo
        self.object_info = kwargs.get('object_info', ObjectInfo())
        from geometry_msgs.msg import PoseStamped
        self.object_pose = kwargs.get('object_pose', PoseStamped())
        self.pose_type = kwargs.get('pose_type', str())
        self.action_type = kwargs.get('action_type', str())
        self.pose_variant = kwargs.get('pose_variant', str())
        self.arm = kwargs.get('arm', str())
        self.h_offset_enable = kwargs.get('h_offset_enable', bool())
        self.h_offset_distance = kwargs.get('h_offset_distance', float())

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
        if self.object_pose != other.object_pose:
            return False
        if self.pose_type != other.pose_type:
            return False
        if self.action_type != other.action_type:
            return False
        if self.pose_variant != other.pose_variant:
            return False
        if self.arm != other.arm:
            return False
        if self.h_offset_enable != other.h_offset_enable:
            return False
        if self.h_offset_distance != other.h_offset_distance:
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
    def object_pose(self):
        """Message field 'object_pose'."""
        return self._object_pose

    @object_pose.setter
    def object_pose(self, value):
        if __debug__:
            from geometry_msgs.msg import PoseStamped
            assert \
                isinstance(value, PoseStamped), \
                "The 'object_pose' field must be a sub message of type 'PoseStamped'"
        self._object_pose = value

    @builtins.property
    def pose_type(self):
        """Message field 'pose_type'."""
        return self._pose_type

    @pose_type.setter
    def pose_type(self, value):
        if __debug__:
            assert \
                isinstance(value, str), \
                "The 'pose_type' field must be of type 'str'"
        self._pose_type = value

    @builtins.property
    def action_type(self):
        """Message field 'action_type'."""
        return self._action_type

    @action_type.setter
    def action_type(self, value):
        if __debug__:
            assert \
                isinstance(value, str), \
                "The 'action_type' field must be of type 'str'"
        self._action_type = value

    @builtins.property
    def pose_variant(self):
        """Message field 'pose_variant'."""
        return self._pose_variant

    @pose_variant.setter
    def pose_variant(self, value):
        if __debug__:
            assert \
                isinstance(value, str), \
                "The 'pose_variant' field must be of type 'str'"
        self._pose_variant = value

    @builtins.property
    def arm(self):
        """Message field 'arm'."""
        return self._arm

    @arm.setter
    def arm(self, value):
        if __debug__:
            assert \
                isinstance(value, str), \
                "The 'arm' field must be of type 'str'"
        self._arm = value

    @builtins.property
    def h_offset_enable(self):
        """Message field 'h_offset_enable'."""
        return self._h_offset_enable

    @h_offset_enable.setter
    def h_offset_enable(self, value):
        if __debug__:
            assert \
                isinstance(value, bool), \
                "The 'h_offset_enable' field must be of type 'bool'"
        self._h_offset_enable = value

    @builtins.property
    def h_offset_distance(self):
        """Message field 'h_offset_distance'."""
        return self._h_offset_distance

    @h_offset_distance.setter
    def h_offset_distance(self, value):
        if __debug__:
            assert \
                isinstance(value, float), \
                "The 'h_offset_distance' field must be of type 'float'"
            assert not (value < -1.7976931348623157e+308 or value > 1.7976931348623157e+308) or math.isinf(value), \
                "The 'h_offset_distance' field must be a double in [-1.7976931348623157e+308, 1.7976931348623157e+308]"
        self._h_offset_distance = value
