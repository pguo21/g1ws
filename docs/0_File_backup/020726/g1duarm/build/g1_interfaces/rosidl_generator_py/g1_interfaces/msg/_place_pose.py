# generated from rosidl_generator_py/resource/_idl.py.em
# with input from g1_interfaces:msg/PlacePose.idl
# generated code does not contain a copyright notice


# Import statements for member types

import builtins  # noqa: E402, I100

import rosidl_parser.definition  # noqa: E402, I100


class Metaclass_PlacePose(type):
    """Metaclass of message 'PlacePose'."""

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
                'g1_interfaces.msg.PlacePose')
            logger.debug(
                'Failed to import needed modules for type support:\n' +
                traceback.format_exc())
        else:
            cls._CREATE_ROS_MESSAGE = module.create_ros_message_msg__msg__place_pose
            cls._CONVERT_FROM_PY = module.convert_from_py_msg__msg__place_pose
            cls._CONVERT_TO_PY = module.convert_to_py_msg__msg__place_pose
            cls._TYPE_SUPPORT = module.type_support_msg__msg__place_pose
            cls._DESTROY_ROS_MESSAGE = module.destroy_ros_message_msg__msg__place_pose

            from g1_interfaces.msg import PlaceCOMP
            if PlaceCOMP.__class__._TYPE_SUPPORT is None:
                PlaceCOMP.__class__.__import_type_support__()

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


class PlacePose(metaclass=Metaclass_PlacePose):
    """Message class 'PlacePose'."""

    __slots__ = [
        '_place_pose_stamped',
        '_place_comp',
    ]

    _fields_and_field_types = {
        'place_pose_stamped': 'geometry_msgs/PoseStamped',
        'place_comp': 'g1_interfaces/PlaceCOMP',
    }

    SLOT_TYPES = (
        rosidl_parser.definition.NamespacedType(['geometry_msgs', 'msg'], 'PoseStamped'),  # noqa: E501
        rosidl_parser.definition.NamespacedType(['g1_interfaces', 'msg'], 'PlaceCOMP'),  # noqa: E501
    )

    def __init__(self, **kwargs):
        assert all('_' + key in self.__slots__ for key in kwargs.keys()), \
            'Invalid arguments passed to constructor: %s' % \
            ', '.join(sorted(k for k in kwargs.keys() if '_' + k not in self.__slots__))
        from geometry_msgs.msg import PoseStamped
        self.place_pose_stamped = kwargs.get('place_pose_stamped', PoseStamped())
        from g1_interfaces.msg import PlaceCOMP
        self.place_comp = kwargs.get('place_comp', PlaceCOMP())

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
        if self.place_pose_stamped != other.place_pose_stamped:
            return False
        if self.place_comp != other.place_comp:
            return False
        return True

    @classmethod
    def get_fields_and_field_types(cls):
        from copy import copy
        return copy(cls._fields_and_field_types)

    @builtins.property
    def place_pose_stamped(self):
        """Message field 'place_pose_stamped'."""
        return self._place_pose_stamped

    @place_pose_stamped.setter
    def place_pose_stamped(self, value):
        if __debug__:
            from geometry_msgs.msg import PoseStamped
            assert \
                isinstance(value, PoseStamped), \
                "The 'place_pose_stamped' field must be a sub message of type 'PoseStamped'"
        self._place_pose_stamped = value

    @builtins.property
    def place_comp(self):
        """Message field 'place_comp'."""
        return self._place_comp

    @place_comp.setter
    def place_comp(self, value):
        if __debug__:
            from g1_interfaces.msg import PlaceCOMP
            assert \
                isinstance(value, PlaceCOMP), \
                "The 'place_comp' field must be a sub message of type 'PlaceCOMP'"
        self._place_comp = value
