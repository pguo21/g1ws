# generated from rosidl_generator_py/resource/_idl.py.em
# with input from g1_interfaces:msg/ExecuteStatus.idl
# generated code does not contain a copyright notice


# Import statements for member types

import builtins  # noqa: E402, I100

import math  # noqa: E402, I100

import rosidl_parser.definition  # noqa: E402, I100


class Metaclass_ExecuteStatus(type):
    """Metaclass of message 'ExecuteStatus'."""

    _CREATE_ROS_MESSAGE = None
    _CONVERT_FROM_PY = None
    _CONVERT_TO_PY = None
    _DESTROY_ROS_MESSAGE = None
    _TYPE_SUPPORT = None

    __constants = {
        'PHASE_IDLE': 0,
        'PHASE_1_GRASP_APPROACH': 1,
        'PHASE_2_GRIPPER_CLOSE': 2,
        'PHASE_3_RETREAT_APPROACH': 3,
        'PHASE_4_GRIPPER_OPEN': 4,
        'PHASE_5_PLACE_RETREAT': 5,
        'PHASE_COMPLETE': 6,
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
                'g1_interfaces.msg.ExecuteStatus')
            logger.debug(
                'Failed to import needed modules for type support:\n' +
                traceback.format_exc())
        else:
            cls._CREATE_ROS_MESSAGE = module.create_ros_message_msg__msg__execute_status
            cls._CONVERT_FROM_PY = module.convert_from_py_msg__msg__execute_status
            cls._CONVERT_TO_PY = module.convert_to_py_msg__msg__execute_status
            cls._TYPE_SUPPORT = module.type_support_msg__msg__execute_status
            cls._DESTROY_ROS_MESSAGE = module.destroy_ros_message_msg__msg__execute_status

            from g1_interfaces.msg import ArmStates
            if ArmStates.__class__._TYPE_SUPPORT is None:
                ArmStates.__class__.__import_type_support__()

            from g1_interfaces.msg import ErrMsg
            if ErrMsg.__class__._TYPE_SUPPORT is None:
                ErrMsg.__class__.__import_type_support__()

            from g1_interfaces.msg import ObjectInfo
            if ObjectInfo.__class__._TYPE_SUPPORT is None:
                ObjectInfo.__class__.__import_type_support__()

    @classmethod
    def __prepare__(cls, name, bases, **kwargs):
        # list constant names here so that they appear in the help text of
        # the message class under "Data and other attributes defined here:"
        # as well as populate each message instance
        return {
            'PHASE_IDLE': cls.__constants['PHASE_IDLE'],
            'PHASE_1_GRASP_APPROACH': cls.__constants['PHASE_1_GRASP_APPROACH'],
            'PHASE_2_GRIPPER_CLOSE': cls.__constants['PHASE_2_GRIPPER_CLOSE'],
            'PHASE_3_RETREAT_APPROACH': cls.__constants['PHASE_3_RETREAT_APPROACH'],
            'PHASE_4_GRIPPER_OPEN': cls.__constants['PHASE_4_GRIPPER_OPEN'],
            'PHASE_5_PLACE_RETREAT': cls.__constants['PHASE_5_PLACE_RETREAT'],
            'PHASE_COMPLETE': cls.__constants['PHASE_COMPLETE'],
        }

    @property
    def PHASE_IDLE(self):
        """Message constant 'PHASE_IDLE'."""
        return Metaclass_ExecuteStatus.__constants['PHASE_IDLE']

    @property
    def PHASE_1_GRASP_APPROACH(self):
        """Message constant 'PHASE_1_GRASP_APPROACH'."""
        return Metaclass_ExecuteStatus.__constants['PHASE_1_GRASP_APPROACH']

    @property
    def PHASE_2_GRIPPER_CLOSE(self):
        """Message constant 'PHASE_2_GRIPPER_CLOSE'."""
        return Metaclass_ExecuteStatus.__constants['PHASE_2_GRIPPER_CLOSE']

    @property
    def PHASE_3_RETREAT_APPROACH(self):
        """Message constant 'PHASE_3_RETREAT_APPROACH'."""
        return Metaclass_ExecuteStatus.__constants['PHASE_3_RETREAT_APPROACH']

    @property
    def PHASE_4_GRIPPER_OPEN(self):
        """Message constant 'PHASE_4_GRIPPER_OPEN'."""
        return Metaclass_ExecuteStatus.__constants['PHASE_4_GRIPPER_OPEN']

    @property
    def PHASE_5_PLACE_RETREAT(self):
        """Message constant 'PHASE_5_PLACE_RETREAT'."""
        return Metaclass_ExecuteStatus.__constants['PHASE_5_PLACE_RETREAT']

    @property
    def PHASE_COMPLETE(self):
        """Message constant 'PHASE_COMPLETE'."""
        return Metaclass_ExecuteStatus.__constants['PHASE_COMPLETE']


class ExecuteStatus(metaclass=Metaclass_ExecuteStatus):
    """
    Message class 'ExecuteStatus'.

    Constants:
      PHASE_IDLE
      PHASE_1_GRASP_APPROACH
      PHASE_2_GRIPPER_CLOSE
      PHASE_3_RETREAT_APPROACH
      PHASE_4_GRIPPER_OPEN
      PHASE_5_PLACE_RETREAT
      PHASE_COMPLETE
    """

    __slots__ = [
        '_object_info',
        '_time_use',
        '_info',
        '_current_phase',
        '_success',
        '_err',
        '_arm_states',
        '_retryable',
    ]

    _fields_and_field_types = {
        'object_info': 'g1_interfaces/ObjectInfo',
        'time_use': 'float',
        'info': 'string',
        'current_phase': 'uint8',
        'success': 'boolean',
        'err': 'g1_interfaces/ErrMsg',
        'arm_states': 'g1_interfaces/ArmStates',
        'retryable': 'string',
    }

    SLOT_TYPES = (
        rosidl_parser.definition.NamespacedType(['g1_interfaces', 'msg'], 'ObjectInfo'),  # noqa: E501
        rosidl_parser.definition.BasicType('float'),  # noqa: E501
        rosidl_parser.definition.UnboundedString(),  # noqa: E501
        rosidl_parser.definition.BasicType('uint8'),  # noqa: E501
        rosidl_parser.definition.BasicType('boolean'),  # noqa: E501
        rosidl_parser.definition.NamespacedType(['g1_interfaces', 'msg'], 'ErrMsg'),  # noqa: E501
        rosidl_parser.definition.NamespacedType(['g1_interfaces', 'msg'], 'ArmStates'),  # noqa: E501
        rosidl_parser.definition.UnboundedString(),  # noqa: E501
    )

    def __init__(self, **kwargs):
        assert all('_' + key in self.__slots__ for key in kwargs.keys()), \
            'Invalid arguments passed to constructor: %s' % \
            ', '.join(sorted(k for k in kwargs.keys() if '_' + k not in self.__slots__))
        from g1_interfaces.msg import ObjectInfo
        self.object_info = kwargs.get('object_info', ObjectInfo())
        self.time_use = kwargs.get('time_use', float())
        self.info = kwargs.get('info', str())
        self.current_phase = kwargs.get('current_phase', int())
        self.success = kwargs.get('success', bool())
        from g1_interfaces.msg import ErrMsg
        self.err = kwargs.get('err', ErrMsg())
        from g1_interfaces.msg import ArmStates
        self.arm_states = kwargs.get('arm_states', ArmStates())
        self.retryable = kwargs.get('retryable', str())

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
        if self.time_use != other.time_use:
            return False
        if self.info != other.info:
            return False
        if self.current_phase != other.current_phase:
            return False
        if self.success != other.success:
            return False
        if self.err != other.err:
            return False
        if self.arm_states != other.arm_states:
            return False
        if self.retryable != other.retryable:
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
    def time_use(self):
        """Message field 'time_use'."""
        return self._time_use

    @time_use.setter
    def time_use(self, value):
        if __debug__:
            assert \
                isinstance(value, float), \
                "The 'time_use' field must be of type 'float'"
            assert not (value < -3.402823466e+38 or value > 3.402823466e+38) or math.isinf(value), \
                "The 'time_use' field must be a float in [-3.402823466e+38, 3.402823466e+38]"
        self._time_use = value

    @builtins.property
    def info(self):
        """Message field 'info'."""
        return self._info

    @info.setter
    def info(self, value):
        if __debug__:
            assert \
                isinstance(value, str), \
                "The 'info' field must be of type 'str'"
        self._info = value

    @builtins.property
    def current_phase(self):
        """Message field 'current_phase'."""
        return self._current_phase

    @current_phase.setter
    def current_phase(self, value):
        if __debug__:
            assert \
                isinstance(value, int), \
                "The 'current_phase' field must be of type 'int'"
            assert value >= 0 and value < 256, \
                "The 'current_phase' field must be an unsigned integer in [0, 255]"
        self._current_phase = value

    @builtins.property
    def success(self):
        """Message field 'success'."""
        return self._success

    @success.setter
    def success(self, value):
        if __debug__:
            assert \
                isinstance(value, bool), \
                "The 'success' field must be of type 'bool'"
        self._success = value

    @builtins.property
    def err(self):
        """Message field 'err'."""
        return self._err

    @err.setter
    def err(self, value):
        if __debug__:
            from g1_interfaces.msg import ErrMsg
            assert \
                isinstance(value, ErrMsg), \
                "The 'err' field must be a sub message of type 'ErrMsg'"
        self._err = value

    @builtins.property
    def arm_states(self):
        """Message field 'arm_states'."""
        return self._arm_states

    @arm_states.setter
    def arm_states(self, value):
        if __debug__:
            from g1_interfaces.msg import ArmStates
            assert \
                isinstance(value, ArmStates), \
                "The 'arm_states' field must be a sub message of type 'ArmStates'"
        self._arm_states = value

    @builtins.property
    def retryable(self):
        """Message field 'retryable'."""
        return self._retryable

    @retryable.setter
    def retryable(self, value):
        if __debug__:
            assert \
                isinstance(value, str), \
                "The 'retryable' field must be of type 'str'"
        self._retryable = value
