# generated from rosidl_generator_py/resource/_idl.py.em
# with input from g1_interfaces:msg/ObjectIKSorted.idl
# generated code does not contain a copyright notice


# Import statements for member types

# Member 'q_grasp_target'
# Member 'q_grasp_offset'
# Member 'q_place_target'
# Member 'q_place_offset'
# Member 'q_offset'
# Member 'q_target'
import array  # noqa: E402, I100

import builtins  # noqa: E402, I100

import math  # noqa: E402, I100

import rosidl_parser.definition  # noqa: E402, I100


class Metaclass_ObjectIKSorted(type):
    """Metaclass of message 'ObjectIKSorted'."""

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
                'g1_interfaces.msg.ObjectIKSorted')
            logger.debug(
                'Failed to import needed modules for type support:\n' +
                traceback.format_exc())
        else:
            cls._CREATE_ROS_MESSAGE = module.create_ros_message_msg__msg__object_ik_sorted
            cls._CONVERT_FROM_PY = module.convert_from_py_msg__msg__object_ik_sorted
            cls._CONVERT_TO_PY = module.convert_to_py_msg__msg__object_ik_sorted
            cls._TYPE_SUPPORT = module.type_support_msg__msg__object_ik_sorted
            cls._DESTROY_ROS_MESSAGE = module.destroy_ros_message_msg__msg__object_ik_sorted

            from g1_interfaces.msg import ActionComp
            if ActionComp.__class__._TYPE_SUPPORT is None:
                ActionComp.__class__.__import_type_support__()

            from g1_interfaces.msg import ActionInfo
            if ActionInfo.__class__._TYPE_SUPPORT is None:
                ActionInfo.__class__.__import_type_support__()

            from g1_interfaces.msg import IKJointsComp
            if IKJointsComp.__class__._TYPE_SUPPORT is None:
                IKJointsComp.__class__.__import_type_support__()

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


class ObjectIKSorted(metaclass=Metaclass_ObjectIKSorted):
    """Message class 'ObjectIKSorted'."""

    __slots__ = [
        '_ik_success',
        '_object_info',
        '_action_info',
        '_action_comp',
        '_q_sol_id',
        '_grasp_target_variant',
        '_grasp_offset_variant',
        '_q_grasp_target',
        '_q_grasp_offset',
        '_ik_grasp_target_comp',
        '_ik_grasp_offset_comp',
        '_grasp_total_cost',
        '_place_target_variant',
        '_place_offset_variant',
        '_q_place_target',
        '_q_place_offset',
        '_ik_place_target_comp',
        '_ik_place_offset_comp',
        '_place_total_cost',
        '_q_offset',
        '_q_target',
        '_ik_offset_comp',
        '_ik_target_comp',
        '_sort_cost',
    ]

    _fields_and_field_types = {
        'ik_success': 'boolean',
        'object_info': 'g1_interfaces/ObjectInfo',
        'action_info': 'g1_interfaces/ActionInfo',
        'action_comp': 'g1_interfaces/ActionComp',
        'q_sol_id': 'int32',
        'grasp_target_variant': 'string',
        'grasp_offset_variant': 'string',
        'q_grasp_target': 'sequence<double>',
        'q_grasp_offset': 'sequence<double>',
        'ik_grasp_target_comp': 'g1_interfaces/IKJointsComp',
        'ik_grasp_offset_comp': 'g1_interfaces/IKJointsComp',
        'grasp_total_cost': 'double',
        'place_target_variant': 'string',
        'place_offset_variant': 'string',
        'q_place_target': 'sequence<double>',
        'q_place_offset': 'sequence<double>',
        'ik_place_target_comp': 'g1_interfaces/IKJointsComp',
        'ik_place_offset_comp': 'g1_interfaces/IKJointsComp',
        'place_total_cost': 'double',
        'q_offset': 'sequence<double>',
        'q_target': 'sequence<double>',
        'ik_offset_comp': 'g1_interfaces/IKJointsComp',
        'ik_target_comp': 'g1_interfaces/IKJointsComp',
        'sort_cost': 'double',
    }

    SLOT_TYPES = (
        rosidl_parser.definition.BasicType('boolean'),  # noqa: E501
        rosidl_parser.definition.NamespacedType(['g1_interfaces', 'msg'], 'ObjectInfo'),  # noqa: E501
        rosidl_parser.definition.NamespacedType(['g1_interfaces', 'msg'], 'ActionInfo'),  # noqa: E501
        rosidl_parser.definition.NamespacedType(['g1_interfaces', 'msg'], 'ActionComp'),  # noqa: E501
        rosidl_parser.definition.BasicType('int32'),  # noqa: E501
        rosidl_parser.definition.UnboundedString(),  # noqa: E501
        rosidl_parser.definition.UnboundedString(),  # noqa: E501
        rosidl_parser.definition.UnboundedSequence(rosidl_parser.definition.BasicType('double')),  # noqa: E501
        rosidl_parser.definition.UnboundedSequence(rosidl_parser.definition.BasicType('double')),  # noqa: E501
        rosidl_parser.definition.NamespacedType(['g1_interfaces', 'msg'], 'IKJointsComp'),  # noqa: E501
        rosidl_parser.definition.NamespacedType(['g1_interfaces', 'msg'], 'IKJointsComp'),  # noqa: E501
        rosidl_parser.definition.BasicType('double'),  # noqa: E501
        rosidl_parser.definition.UnboundedString(),  # noqa: E501
        rosidl_parser.definition.UnboundedString(),  # noqa: E501
        rosidl_parser.definition.UnboundedSequence(rosidl_parser.definition.BasicType('double')),  # noqa: E501
        rosidl_parser.definition.UnboundedSequence(rosidl_parser.definition.BasicType('double')),  # noqa: E501
        rosidl_parser.definition.NamespacedType(['g1_interfaces', 'msg'], 'IKJointsComp'),  # noqa: E501
        rosidl_parser.definition.NamespacedType(['g1_interfaces', 'msg'], 'IKJointsComp'),  # noqa: E501
        rosidl_parser.definition.BasicType('double'),  # noqa: E501
        rosidl_parser.definition.UnboundedSequence(rosidl_parser.definition.BasicType('double')),  # noqa: E501
        rosidl_parser.definition.UnboundedSequence(rosidl_parser.definition.BasicType('double')),  # noqa: E501
        rosidl_parser.definition.NamespacedType(['g1_interfaces', 'msg'], 'IKJointsComp'),  # noqa: E501
        rosidl_parser.definition.NamespacedType(['g1_interfaces', 'msg'], 'IKJointsComp'),  # noqa: E501
        rosidl_parser.definition.BasicType('double'),  # noqa: E501
    )

    def __init__(self, **kwargs):
        assert all('_' + key in self.__slots__ for key in kwargs.keys()), \
            'Invalid arguments passed to constructor: %s' % \
            ', '.join(sorted(k for k in kwargs.keys() if '_' + k not in self.__slots__))
        self.ik_success = kwargs.get('ik_success', bool())
        from g1_interfaces.msg import ObjectInfo
        self.object_info = kwargs.get('object_info', ObjectInfo())
        from g1_interfaces.msg import ActionInfo
        self.action_info = kwargs.get('action_info', ActionInfo())
        from g1_interfaces.msg import ActionComp
        self.action_comp = kwargs.get('action_comp', ActionComp())
        self.q_sol_id = kwargs.get('q_sol_id', int())
        self.grasp_target_variant = kwargs.get('grasp_target_variant', str())
        self.grasp_offset_variant = kwargs.get('grasp_offset_variant', str())
        self.q_grasp_target = array.array('d', kwargs.get('q_grasp_target', []))
        self.q_grasp_offset = array.array('d', kwargs.get('q_grasp_offset', []))
        from g1_interfaces.msg import IKJointsComp
        self.ik_grasp_target_comp = kwargs.get('ik_grasp_target_comp', IKJointsComp())
        from g1_interfaces.msg import IKJointsComp
        self.ik_grasp_offset_comp = kwargs.get('ik_grasp_offset_comp', IKJointsComp())
        self.grasp_total_cost = kwargs.get('grasp_total_cost', float())
        self.place_target_variant = kwargs.get('place_target_variant', str())
        self.place_offset_variant = kwargs.get('place_offset_variant', str())
        self.q_place_target = array.array('d', kwargs.get('q_place_target', []))
        self.q_place_offset = array.array('d', kwargs.get('q_place_offset', []))
        from g1_interfaces.msg import IKJointsComp
        self.ik_place_target_comp = kwargs.get('ik_place_target_comp', IKJointsComp())
        from g1_interfaces.msg import IKJointsComp
        self.ik_place_offset_comp = kwargs.get('ik_place_offset_comp', IKJointsComp())
        self.place_total_cost = kwargs.get('place_total_cost', float())
        self.q_offset = array.array('d', kwargs.get('q_offset', []))
        self.q_target = array.array('d', kwargs.get('q_target', []))
        from g1_interfaces.msg import IKJointsComp
        self.ik_offset_comp = kwargs.get('ik_offset_comp', IKJointsComp())
        from g1_interfaces.msg import IKJointsComp
        self.ik_target_comp = kwargs.get('ik_target_comp', IKJointsComp())
        self.sort_cost = kwargs.get('sort_cost', float())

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
        if self.ik_success != other.ik_success:
            return False
        if self.object_info != other.object_info:
            return False
        if self.action_info != other.action_info:
            return False
        if self.action_comp != other.action_comp:
            return False
        if self.q_sol_id != other.q_sol_id:
            return False
        if self.grasp_target_variant != other.grasp_target_variant:
            return False
        if self.grasp_offset_variant != other.grasp_offset_variant:
            return False
        if self.q_grasp_target != other.q_grasp_target:
            return False
        if self.q_grasp_offset != other.q_grasp_offset:
            return False
        if self.ik_grasp_target_comp != other.ik_grasp_target_comp:
            return False
        if self.ik_grasp_offset_comp != other.ik_grasp_offset_comp:
            return False
        if self.grasp_total_cost != other.grasp_total_cost:
            return False
        if self.place_target_variant != other.place_target_variant:
            return False
        if self.place_offset_variant != other.place_offset_variant:
            return False
        if self.q_place_target != other.q_place_target:
            return False
        if self.q_place_offset != other.q_place_offset:
            return False
        if self.ik_place_target_comp != other.ik_place_target_comp:
            return False
        if self.ik_place_offset_comp != other.ik_place_offset_comp:
            return False
        if self.place_total_cost != other.place_total_cost:
            return False
        if self.q_offset != other.q_offset:
            return False
        if self.q_target != other.q_target:
            return False
        if self.ik_offset_comp != other.ik_offset_comp:
            return False
        if self.ik_target_comp != other.ik_target_comp:
            return False
        if self.sort_cost != other.sort_cost:
            return False
        return True

    @classmethod
    def get_fields_and_field_types(cls):
        from copy import copy
        return copy(cls._fields_and_field_types)

    @builtins.property
    def ik_success(self):
        """Message field 'ik_success'."""
        return self._ik_success

    @ik_success.setter
    def ik_success(self, value):
        if __debug__:
            assert \
                isinstance(value, bool), \
                "The 'ik_success' field must be of type 'bool'"
        self._ik_success = value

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
    def grasp_target_variant(self):
        """Message field 'grasp_target_variant'."""
        return self._grasp_target_variant

    @grasp_target_variant.setter
    def grasp_target_variant(self, value):
        if __debug__:
            assert \
                isinstance(value, str), \
                "The 'grasp_target_variant' field must be of type 'str'"
        self._grasp_target_variant = value

    @builtins.property
    def grasp_offset_variant(self):
        """Message field 'grasp_offset_variant'."""
        return self._grasp_offset_variant

    @grasp_offset_variant.setter
    def grasp_offset_variant(self, value):
        if __debug__:
            assert \
                isinstance(value, str), \
                "The 'grasp_offset_variant' field must be of type 'str'"
        self._grasp_offset_variant = value

    @builtins.property
    def q_grasp_target(self):
        """Message field 'q_grasp_target'."""
        return self._q_grasp_target

    @q_grasp_target.setter
    def q_grasp_target(self, value):
        if isinstance(value, array.array):
            assert value.typecode == 'd', \
                "The 'q_grasp_target' array.array() must have the type code of 'd'"
            self._q_grasp_target = value
            return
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
                 all(isinstance(v, float) for v in value) and
                 all(not (val < -1.7976931348623157e+308 or val > 1.7976931348623157e+308) or math.isinf(val) for val in value)), \
                "The 'q_grasp_target' field must be a set or sequence and each value of type 'float' and each double in [-179769313486231570814527423731704356798070567525844996598917476803157260780028538760589558632766878171540458953514382464234321326889464182768467546703537516986049910576551282076245490090389328944075868508455133942304583236903222948165808559332123348274797826204144723168738177180919299881250404026184124858368.000000, 179769313486231570814527423731704356798070567525844996598917476803157260780028538760589558632766878171540458953514382464234321326889464182768467546703537516986049910576551282076245490090389328944075868508455133942304583236903222948165808559332123348274797826204144723168738177180919299881250404026184124858368.000000]"
        self._q_grasp_target = array.array('d', value)

    @builtins.property
    def q_grasp_offset(self):
        """Message field 'q_grasp_offset'."""
        return self._q_grasp_offset

    @q_grasp_offset.setter
    def q_grasp_offset(self, value):
        if isinstance(value, array.array):
            assert value.typecode == 'd', \
                "The 'q_grasp_offset' array.array() must have the type code of 'd'"
            self._q_grasp_offset = value
            return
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
                 all(isinstance(v, float) for v in value) and
                 all(not (val < -1.7976931348623157e+308 or val > 1.7976931348623157e+308) or math.isinf(val) for val in value)), \
                "The 'q_grasp_offset' field must be a set or sequence and each value of type 'float' and each double in [-179769313486231570814527423731704356798070567525844996598917476803157260780028538760589558632766878171540458953514382464234321326889464182768467546703537516986049910576551282076245490090389328944075868508455133942304583236903222948165808559332123348274797826204144723168738177180919299881250404026184124858368.000000, 179769313486231570814527423731704356798070567525844996598917476803157260780028538760589558632766878171540458953514382464234321326889464182768467546703537516986049910576551282076245490090389328944075868508455133942304583236903222948165808559332123348274797826204144723168738177180919299881250404026184124858368.000000]"
        self._q_grasp_offset = array.array('d', value)

    @builtins.property
    def ik_grasp_target_comp(self):
        """Message field 'ik_grasp_target_comp'."""
        return self._ik_grasp_target_comp

    @ik_grasp_target_comp.setter
    def ik_grasp_target_comp(self, value):
        if __debug__:
            from g1_interfaces.msg import IKJointsComp
            assert \
                isinstance(value, IKJointsComp), \
                "The 'ik_grasp_target_comp' field must be a sub message of type 'IKJointsComp'"
        self._ik_grasp_target_comp = value

    @builtins.property
    def ik_grasp_offset_comp(self):
        """Message field 'ik_grasp_offset_comp'."""
        return self._ik_grasp_offset_comp

    @ik_grasp_offset_comp.setter
    def ik_grasp_offset_comp(self, value):
        if __debug__:
            from g1_interfaces.msg import IKJointsComp
            assert \
                isinstance(value, IKJointsComp), \
                "The 'ik_grasp_offset_comp' field must be a sub message of type 'IKJointsComp'"
        self._ik_grasp_offset_comp = value

    @builtins.property
    def grasp_total_cost(self):
        """Message field 'grasp_total_cost'."""
        return self._grasp_total_cost

    @grasp_total_cost.setter
    def grasp_total_cost(self, value):
        if __debug__:
            assert \
                isinstance(value, float), \
                "The 'grasp_total_cost' field must be of type 'float'"
            assert not (value < -1.7976931348623157e+308 or value > 1.7976931348623157e+308) or math.isinf(value), \
                "The 'grasp_total_cost' field must be a double in [-1.7976931348623157e+308, 1.7976931348623157e+308]"
        self._grasp_total_cost = value

    @builtins.property
    def place_target_variant(self):
        """Message field 'place_target_variant'."""
        return self._place_target_variant

    @place_target_variant.setter
    def place_target_variant(self, value):
        if __debug__:
            assert \
                isinstance(value, str), \
                "The 'place_target_variant' field must be of type 'str'"
        self._place_target_variant = value

    @builtins.property
    def place_offset_variant(self):
        """Message field 'place_offset_variant'."""
        return self._place_offset_variant

    @place_offset_variant.setter
    def place_offset_variant(self, value):
        if __debug__:
            assert \
                isinstance(value, str), \
                "The 'place_offset_variant' field must be of type 'str'"
        self._place_offset_variant = value

    @builtins.property
    def q_place_target(self):
        """Message field 'q_place_target'."""
        return self._q_place_target

    @q_place_target.setter
    def q_place_target(self, value):
        if isinstance(value, array.array):
            assert value.typecode == 'd', \
                "The 'q_place_target' array.array() must have the type code of 'd'"
            self._q_place_target = value
            return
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
                 all(isinstance(v, float) for v in value) and
                 all(not (val < -1.7976931348623157e+308 or val > 1.7976931348623157e+308) or math.isinf(val) for val in value)), \
                "The 'q_place_target' field must be a set or sequence and each value of type 'float' and each double in [-179769313486231570814527423731704356798070567525844996598917476803157260780028538760589558632766878171540458953514382464234321326889464182768467546703537516986049910576551282076245490090389328944075868508455133942304583236903222948165808559332123348274797826204144723168738177180919299881250404026184124858368.000000, 179769313486231570814527423731704356798070567525844996598917476803157260780028538760589558632766878171540458953514382464234321326889464182768467546703537516986049910576551282076245490090389328944075868508455133942304583236903222948165808559332123348274797826204144723168738177180919299881250404026184124858368.000000]"
        self._q_place_target = array.array('d', value)

    @builtins.property
    def q_place_offset(self):
        """Message field 'q_place_offset'."""
        return self._q_place_offset

    @q_place_offset.setter
    def q_place_offset(self, value):
        if isinstance(value, array.array):
            assert value.typecode == 'd', \
                "The 'q_place_offset' array.array() must have the type code of 'd'"
            self._q_place_offset = value
            return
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
                 all(isinstance(v, float) for v in value) and
                 all(not (val < -1.7976931348623157e+308 or val > 1.7976931348623157e+308) or math.isinf(val) for val in value)), \
                "The 'q_place_offset' field must be a set or sequence and each value of type 'float' and each double in [-179769313486231570814527423731704356798070567525844996598917476803157260780028538760589558632766878171540458953514382464234321326889464182768467546703537516986049910576551282076245490090389328944075868508455133942304583236903222948165808559332123348274797826204144723168738177180919299881250404026184124858368.000000, 179769313486231570814527423731704356798070567525844996598917476803157260780028538760589558632766878171540458953514382464234321326889464182768467546703537516986049910576551282076245490090389328944075868508455133942304583236903222948165808559332123348274797826204144723168738177180919299881250404026184124858368.000000]"
        self._q_place_offset = array.array('d', value)

    @builtins.property
    def ik_place_target_comp(self):
        """Message field 'ik_place_target_comp'."""
        return self._ik_place_target_comp

    @ik_place_target_comp.setter
    def ik_place_target_comp(self, value):
        if __debug__:
            from g1_interfaces.msg import IKJointsComp
            assert \
                isinstance(value, IKJointsComp), \
                "The 'ik_place_target_comp' field must be a sub message of type 'IKJointsComp'"
        self._ik_place_target_comp = value

    @builtins.property
    def ik_place_offset_comp(self):
        """Message field 'ik_place_offset_comp'."""
        return self._ik_place_offset_comp

    @ik_place_offset_comp.setter
    def ik_place_offset_comp(self, value):
        if __debug__:
            from g1_interfaces.msg import IKJointsComp
            assert \
                isinstance(value, IKJointsComp), \
                "The 'ik_place_offset_comp' field must be a sub message of type 'IKJointsComp'"
        self._ik_place_offset_comp = value

    @builtins.property
    def place_total_cost(self):
        """Message field 'place_total_cost'."""
        return self._place_total_cost

    @place_total_cost.setter
    def place_total_cost(self, value):
        if __debug__:
            assert \
                isinstance(value, float), \
                "The 'place_total_cost' field must be of type 'float'"
            assert not (value < -1.7976931348623157e+308 or value > 1.7976931348623157e+308) or math.isinf(value), \
                "The 'place_total_cost' field must be a double in [-1.7976931348623157e+308, 1.7976931348623157e+308]"
        self._place_total_cost = value

    @builtins.property
    def q_offset(self):
        """Message field 'q_offset'."""
        return self._q_offset

    @q_offset.setter
    def q_offset(self, value):
        if isinstance(value, array.array):
            assert value.typecode == 'd', \
                "The 'q_offset' array.array() must have the type code of 'd'"
            self._q_offset = value
            return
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
                 all(isinstance(v, float) for v in value) and
                 all(not (val < -1.7976931348623157e+308 or val > 1.7976931348623157e+308) or math.isinf(val) for val in value)), \
                "The 'q_offset' field must be a set or sequence and each value of type 'float' and each double in [-179769313486231570814527423731704356798070567525844996598917476803157260780028538760589558632766878171540458953514382464234321326889464182768467546703537516986049910576551282076245490090389328944075868508455133942304583236903222948165808559332123348274797826204144723168738177180919299881250404026184124858368.000000, 179769313486231570814527423731704356798070567525844996598917476803157260780028538760589558632766878171540458953514382464234321326889464182768467546703537516986049910576551282076245490090389328944075868508455133942304583236903222948165808559332123348274797826204144723168738177180919299881250404026184124858368.000000]"
        self._q_offset = array.array('d', value)

    @builtins.property
    def q_target(self):
        """Message field 'q_target'."""
        return self._q_target

    @q_target.setter
    def q_target(self, value):
        if isinstance(value, array.array):
            assert value.typecode == 'd', \
                "The 'q_target' array.array() must have the type code of 'd'"
            self._q_target = value
            return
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
                 all(isinstance(v, float) for v in value) and
                 all(not (val < -1.7976931348623157e+308 or val > 1.7976931348623157e+308) or math.isinf(val) for val in value)), \
                "The 'q_target' field must be a set or sequence and each value of type 'float' and each double in [-179769313486231570814527423731704356798070567525844996598917476803157260780028538760589558632766878171540458953514382464234321326889464182768467546703537516986049910576551282076245490090389328944075868508455133942304583236903222948165808559332123348274797826204144723168738177180919299881250404026184124858368.000000, 179769313486231570814527423731704356798070567525844996598917476803157260780028538760589558632766878171540458953514382464234321326889464182768467546703537516986049910576551282076245490090389328944075868508455133942304583236903222948165808559332123348274797826204144723168738177180919299881250404026184124858368.000000]"
        self._q_target = array.array('d', value)

    @builtins.property
    def ik_offset_comp(self):
        """Message field 'ik_offset_comp'."""
        return self._ik_offset_comp

    @ik_offset_comp.setter
    def ik_offset_comp(self, value):
        if __debug__:
            from g1_interfaces.msg import IKJointsComp
            assert \
                isinstance(value, IKJointsComp), \
                "The 'ik_offset_comp' field must be a sub message of type 'IKJointsComp'"
        self._ik_offset_comp = value

    @builtins.property
    def ik_target_comp(self):
        """Message field 'ik_target_comp'."""
        return self._ik_target_comp

    @ik_target_comp.setter
    def ik_target_comp(self, value):
        if __debug__:
            from g1_interfaces.msg import IKJointsComp
            assert \
                isinstance(value, IKJointsComp), \
                "The 'ik_target_comp' field must be a sub message of type 'IKJointsComp'"
        self._ik_target_comp = value

    @builtins.property
    def sort_cost(self):
        """Message field 'sort_cost'."""
        return self._sort_cost

    @sort_cost.setter
    def sort_cost(self, value):
        if __debug__:
            assert \
                isinstance(value, float), \
                "The 'sort_cost' field must be of type 'float'"
            assert not (value < -1.7976931348623157e+308 or value > 1.7976931348623157e+308) or math.isinf(value), \
                "The 'sort_cost' field must be a double in [-1.7976931348623157e+308, 1.7976931348623157e+308]"
        self._sort_cost = value
