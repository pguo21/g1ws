# generated from rosidl_generator_py/resource/_idl.py.em
# with input from g1_interfaces:action/ExecutionMotion.idl
# generated code does not contain a copyright notice


# Import statements for member types

import builtins  # noqa: E402, I100

import rosidl_parser.definition  # noqa: E402, I100


class Metaclass_ExecutionMotion_Goal(type):
    """Metaclass of message 'ExecutionMotion_Goal'."""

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
                'g1_interfaces.action.ExecutionMotion_Goal')
            logger.debug(
                'Failed to import needed modules for type support:\n' +
                traceback.format_exc())
        else:
            cls._CREATE_ROS_MESSAGE = module.create_ros_message_msg__action__execution_motion__goal
            cls._CONVERT_FROM_PY = module.convert_from_py_msg__action__execution_motion__goal
            cls._CONVERT_TO_PY = module.convert_to_py_msg__action__execution_motion__goal
            cls._TYPE_SUPPORT = module.type_support_msg__action__execution_motion__goal
            cls._DESTROY_ROS_MESSAGE = module.destroy_ros_message_msg__action__execution_motion__goal

            from g1_interfaces.msg import PlanOneInfo
            if PlanOneInfo.__class__._TYPE_SUPPORT is None:
                PlanOneInfo.__class__.__import_type_support__()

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


class ExecutionMotion_Goal(metaclass=Metaclass_ExecutionMotion_Goal):
    """Message class 'ExecutionMotion_Goal'."""

    __slots__ = [
        '_arm_num',
        '_header_a',
        '_plan_info_a',
        '_header_b',
        '_plan_info_b',
    ]

    _fields_and_field_types = {
        'arm_num': 'string',
        'header_a': 'std_msgs/Header',
        'plan_info_a': 'g1_interfaces/PlanOneInfo',
        'header_b': 'std_msgs/Header',
        'plan_info_b': 'g1_interfaces/PlanOneInfo',
    }

    SLOT_TYPES = (
        rosidl_parser.definition.UnboundedString(),  # noqa: E501
        rosidl_parser.definition.NamespacedType(['std_msgs', 'msg'], 'Header'),  # noqa: E501
        rosidl_parser.definition.NamespacedType(['g1_interfaces', 'msg'], 'PlanOneInfo'),  # noqa: E501
        rosidl_parser.definition.NamespacedType(['std_msgs', 'msg'], 'Header'),  # noqa: E501
        rosidl_parser.definition.NamespacedType(['g1_interfaces', 'msg'], 'PlanOneInfo'),  # noqa: E501
    )

    def __init__(self, **kwargs):
        assert all('_' + key in self.__slots__ for key in kwargs.keys()), \
            'Invalid arguments passed to constructor: %s' % \
            ', '.join(sorted(k for k in kwargs.keys() if '_' + k not in self.__slots__))
        self.arm_num = kwargs.get('arm_num', str())
        from std_msgs.msg import Header
        self.header_a = kwargs.get('header_a', Header())
        from g1_interfaces.msg import PlanOneInfo
        self.plan_info_a = kwargs.get('plan_info_a', PlanOneInfo())
        from std_msgs.msg import Header
        self.header_b = kwargs.get('header_b', Header())
        from g1_interfaces.msg import PlanOneInfo
        self.plan_info_b = kwargs.get('plan_info_b', PlanOneInfo())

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
        if self.arm_num != other.arm_num:
            return False
        if self.header_a != other.header_a:
            return False
        if self.plan_info_a != other.plan_info_a:
            return False
        if self.header_b != other.header_b:
            return False
        if self.plan_info_b != other.plan_info_b:
            return False
        return True

    @classmethod
    def get_fields_and_field_types(cls):
        from copy import copy
        return copy(cls._fields_and_field_types)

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
    def header_a(self):
        """Message field 'header_a'."""
        return self._header_a

    @header_a.setter
    def header_a(self, value):
        if __debug__:
            from std_msgs.msg import Header
            assert \
                isinstance(value, Header), \
                "The 'header_a' field must be a sub message of type 'Header'"
        self._header_a = value

    @builtins.property
    def plan_info_a(self):
        """Message field 'plan_info_a'."""
        return self._plan_info_a

    @plan_info_a.setter
    def plan_info_a(self, value):
        if __debug__:
            from g1_interfaces.msg import PlanOneInfo
            assert \
                isinstance(value, PlanOneInfo), \
                "The 'plan_info_a' field must be a sub message of type 'PlanOneInfo'"
        self._plan_info_a = value

    @builtins.property
    def header_b(self):
        """Message field 'header_b'."""
        return self._header_b

    @header_b.setter
    def header_b(self, value):
        if __debug__:
            from std_msgs.msg import Header
            assert \
                isinstance(value, Header), \
                "The 'header_b' field must be a sub message of type 'Header'"
        self._header_b = value

    @builtins.property
    def plan_info_b(self):
        """Message field 'plan_info_b'."""
        return self._plan_info_b

    @plan_info_b.setter
    def plan_info_b(self, value):
        if __debug__:
            from g1_interfaces.msg import PlanOneInfo
            assert \
                isinstance(value, PlanOneInfo), \
                "The 'plan_info_b' field must be a sub message of type 'PlanOneInfo'"
        self._plan_info_b = value


# Import statements for member types

# already imported above
# import builtins

# already imported above
# import rosidl_parser.definition


class Metaclass_ExecutionMotion_Result(type):
    """Metaclass of message 'ExecutionMotion_Result'."""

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
                'g1_interfaces.action.ExecutionMotion_Result')
            logger.debug(
                'Failed to import needed modules for type support:\n' +
                traceback.format_exc())
        else:
            cls._CREATE_ROS_MESSAGE = module.create_ros_message_msg__action__execution_motion__result
            cls._CONVERT_FROM_PY = module.convert_from_py_msg__action__execution_motion__result
            cls._CONVERT_TO_PY = module.convert_to_py_msg__action__execution_motion__result
            cls._TYPE_SUPPORT = module.type_support_msg__action__execution_motion__result
            cls._DESTROY_ROS_MESSAGE = module.destroy_ros_message_msg__action__execution_motion__result

            from g1_interfaces.msg import ExecuteMsg
            if ExecuteMsg.__class__._TYPE_SUPPORT is None:
                ExecuteMsg.__class__.__import_type_support__()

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


class ExecutionMotion_Result(metaclass=Metaclass_ExecutionMotion_Result):
    """Message class 'ExecutionMotion_Result'."""

    __slots__ = [
        '_header_a',
        '_execute_msg_a',
        '_header_b',
        '_execute_msg_b',
    ]

    _fields_and_field_types = {
        'header_a': 'std_msgs/Header',
        'execute_msg_a': 'g1_interfaces/ExecuteMsg',
        'header_b': 'std_msgs/Header',
        'execute_msg_b': 'g1_interfaces/ExecuteMsg',
    }

    SLOT_TYPES = (
        rosidl_parser.definition.NamespacedType(['std_msgs', 'msg'], 'Header'),  # noqa: E501
        rosidl_parser.definition.NamespacedType(['g1_interfaces', 'msg'], 'ExecuteMsg'),  # noqa: E501
        rosidl_parser.definition.NamespacedType(['std_msgs', 'msg'], 'Header'),  # noqa: E501
        rosidl_parser.definition.NamespacedType(['g1_interfaces', 'msg'], 'ExecuteMsg'),  # noqa: E501
    )

    def __init__(self, **kwargs):
        assert all('_' + key in self.__slots__ for key in kwargs.keys()), \
            'Invalid arguments passed to constructor: %s' % \
            ', '.join(sorted(k for k in kwargs.keys() if '_' + k not in self.__slots__))
        from std_msgs.msg import Header
        self.header_a = kwargs.get('header_a', Header())
        from g1_interfaces.msg import ExecuteMsg
        self.execute_msg_a = kwargs.get('execute_msg_a', ExecuteMsg())
        from std_msgs.msg import Header
        self.header_b = kwargs.get('header_b', Header())
        from g1_interfaces.msg import ExecuteMsg
        self.execute_msg_b = kwargs.get('execute_msg_b', ExecuteMsg())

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
        if self.header_a != other.header_a:
            return False
        if self.execute_msg_a != other.execute_msg_a:
            return False
        if self.header_b != other.header_b:
            return False
        if self.execute_msg_b != other.execute_msg_b:
            return False
        return True

    @classmethod
    def get_fields_and_field_types(cls):
        from copy import copy
        return copy(cls._fields_and_field_types)

    @builtins.property
    def header_a(self):
        """Message field 'header_a'."""
        return self._header_a

    @header_a.setter
    def header_a(self, value):
        if __debug__:
            from std_msgs.msg import Header
            assert \
                isinstance(value, Header), \
                "The 'header_a' field must be a sub message of type 'Header'"
        self._header_a = value

    @builtins.property
    def execute_msg_a(self):
        """Message field 'execute_msg_a'."""
        return self._execute_msg_a

    @execute_msg_a.setter
    def execute_msg_a(self, value):
        if __debug__:
            from g1_interfaces.msg import ExecuteMsg
            assert \
                isinstance(value, ExecuteMsg), \
                "The 'execute_msg_a' field must be a sub message of type 'ExecuteMsg'"
        self._execute_msg_a = value

    @builtins.property
    def header_b(self):
        """Message field 'header_b'."""
        return self._header_b

    @header_b.setter
    def header_b(self, value):
        if __debug__:
            from std_msgs.msg import Header
            assert \
                isinstance(value, Header), \
                "The 'header_b' field must be a sub message of type 'Header'"
        self._header_b = value

    @builtins.property
    def execute_msg_b(self):
        """Message field 'execute_msg_b'."""
        return self._execute_msg_b

    @execute_msg_b.setter
    def execute_msg_b(self, value):
        if __debug__:
            from g1_interfaces.msg import ExecuteMsg
            assert \
                isinstance(value, ExecuteMsg), \
                "The 'execute_msg_b' field must be a sub message of type 'ExecuteMsg'"
        self._execute_msg_b = value


# Import statements for member types

# already imported above
# import builtins

# already imported above
# import rosidl_parser.definition


class Metaclass_ExecutionMotion_Feedback(type):
    """Metaclass of message 'ExecutionMotion_Feedback'."""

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
                'g1_interfaces.action.ExecutionMotion_Feedback')
            logger.debug(
                'Failed to import needed modules for type support:\n' +
                traceback.format_exc())
        else:
            cls._CREATE_ROS_MESSAGE = module.create_ros_message_msg__action__execution_motion__feedback
            cls._CONVERT_FROM_PY = module.convert_from_py_msg__action__execution_motion__feedback
            cls._CONVERT_TO_PY = module.convert_to_py_msg__action__execution_motion__feedback
            cls._TYPE_SUPPORT = module.type_support_msg__action__execution_motion__feedback
            cls._DESTROY_ROS_MESSAGE = module.destroy_ros_message_msg__action__execution_motion__feedback

            from g1_interfaces.msg import ActionComp
            if ActionComp.__class__._TYPE_SUPPORT is None:
                ActionComp.__class__.__import_type_support__()

            from g1_interfaces.msg import ActionInfo
            if ActionInfo.__class__._TYPE_SUPPORT is None:
                ActionInfo.__class__.__import_type_support__()

            from g1_interfaces.msg import ExecuteStatus
            if ExecuteStatus.__class__._TYPE_SUPPORT is None:
                ExecuteStatus.__class__.__import_type_support__()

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


class ExecutionMotion_Feedback(metaclass=Metaclass_ExecutionMotion_Feedback):
    """Message class 'ExecutionMotion_Feedback'."""

    __slots__ = [
        '_header_a',
        '_action_info_a',
        '_action_comp_a',
        '_execute_status_a',
        '_header_b',
        '_action_info_b',
        '_action_comp_b',
        '_execute_status_b',
    ]

    _fields_and_field_types = {
        'header_a': 'std_msgs/Header',
        'action_info_a': 'g1_interfaces/ActionInfo',
        'action_comp_a': 'g1_interfaces/ActionComp',
        'execute_status_a': 'g1_interfaces/ExecuteStatus',
        'header_b': 'std_msgs/Header',
        'action_info_b': 'g1_interfaces/ActionInfo',
        'action_comp_b': 'g1_interfaces/ActionComp',
        'execute_status_b': 'g1_interfaces/ExecuteStatus',
    }

    SLOT_TYPES = (
        rosidl_parser.definition.NamespacedType(['std_msgs', 'msg'], 'Header'),  # noqa: E501
        rosidl_parser.definition.NamespacedType(['g1_interfaces', 'msg'], 'ActionInfo'),  # noqa: E501
        rosidl_parser.definition.NamespacedType(['g1_interfaces', 'msg'], 'ActionComp'),  # noqa: E501
        rosidl_parser.definition.NamespacedType(['g1_interfaces', 'msg'], 'ExecuteStatus'),  # noqa: E501
        rosidl_parser.definition.NamespacedType(['std_msgs', 'msg'], 'Header'),  # noqa: E501
        rosidl_parser.definition.NamespacedType(['g1_interfaces', 'msg'], 'ActionInfo'),  # noqa: E501
        rosidl_parser.definition.NamespacedType(['g1_interfaces', 'msg'], 'ActionComp'),  # noqa: E501
        rosidl_parser.definition.NamespacedType(['g1_interfaces', 'msg'], 'ExecuteStatus'),  # noqa: E501
    )

    def __init__(self, **kwargs):
        assert all('_' + key in self.__slots__ for key in kwargs.keys()), \
            'Invalid arguments passed to constructor: %s' % \
            ', '.join(sorted(k for k in kwargs.keys() if '_' + k not in self.__slots__))
        from std_msgs.msg import Header
        self.header_a = kwargs.get('header_a', Header())
        from g1_interfaces.msg import ActionInfo
        self.action_info_a = kwargs.get('action_info_a', ActionInfo())
        from g1_interfaces.msg import ActionComp
        self.action_comp_a = kwargs.get('action_comp_a', ActionComp())
        from g1_interfaces.msg import ExecuteStatus
        self.execute_status_a = kwargs.get('execute_status_a', ExecuteStatus())
        from std_msgs.msg import Header
        self.header_b = kwargs.get('header_b', Header())
        from g1_interfaces.msg import ActionInfo
        self.action_info_b = kwargs.get('action_info_b', ActionInfo())
        from g1_interfaces.msg import ActionComp
        self.action_comp_b = kwargs.get('action_comp_b', ActionComp())
        from g1_interfaces.msg import ExecuteStatus
        self.execute_status_b = kwargs.get('execute_status_b', ExecuteStatus())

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
        if self.header_a != other.header_a:
            return False
        if self.action_info_a != other.action_info_a:
            return False
        if self.action_comp_a != other.action_comp_a:
            return False
        if self.execute_status_a != other.execute_status_a:
            return False
        if self.header_b != other.header_b:
            return False
        if self.action_info_b != other.action_info_b:
            return False
        if self.action_comp_b != other.action_comp_b:
            return False
        if self.execute_status_b != other.execute_status_b:
            return False
        return True

    @classmethod
    def get_fields_and_field_types(cls):
        from copy import copy
        return copy(cls._fields_and_field_types)

    @builtins.property
    def header_a(self):
        """Message field 'header_a'."""
        return self._header_a

    @header_a.setter
    def header_a(self, value):
        if __debug__:
            from std_msgs.msg import Header
            assert \
                isinstance(value, Header), \
                "The 'header_a' field must be a sub message of type 'Header'"
        self._header_a = value

    @builtins.property
    def action_info_a(self):
        """Message field 'action_info_a'."""
        return self._action_info_a

    @action_info_a.setter
    def action_info_a(self, value):
        if __debug__:
            from g1_interfaces.msg import ActionInfo
            assert \
                isinstance(value, ActionInfo), \
                "The 'action_info_a' field must be a sub message of type 'ActionInfo'"
        self._action_info_a = value

    @builtins.property
    def action_comp_a(self):
        """Message field 'action_comp_a'."""
        return self._action_comp_a

    @action_comp_a.setter
    def action_comp_a(self, value):
        if __debug__:
            from g1_interfaces.msg import ActionComp
            assert \
                isinstance(value, ActionComp), \
                "The 'action_comp_a' field must be a sub message of type 'ActionComp'"
        self._action_comp_a = value

    @builtins.property
    def execute_status_a(self):
        """Message field 'execute_status_a'."""
        return self._execute_status_a

    @execute_status_a.setter
    def execute_status_a(self, value):
        if __debug__:
            from g1_interfaces.msg import ExecuteStatus
            assert \
                isinstance(value, ExecuteStatus), \
                "The 'execute_status_a' field must be a sub message of type 'ExecuteStatus'"
        self._execute_status_a = value

    @builtins.property
    def header_b(self):
        """Message field 'header_b'."""
        return self._header_b

    @header_b.setter
    def header_b(self, value):
        if __debug__:
            from std_msgs.msg import Header
            assert \
                isinstance(value, Header), \
                "The 'header_b' field must be a sub message of type 'Header'"
        self._header_b = value

    @builtins.property
    def action_info_b(self):
        """Message field 'action_info_b'."""
        return self._action_info_b

    @action_info_b.setter
    def action_info_b(self, value):
        if __debug__:
            from g1_interfaces.msg import ActionInfo
            assert \
                isinstance(value, ActionInfo), \
                "The 'action_info_b' field must be a sub message of type 'ActionInfo'"
        self._action_info_b = value

    @builtins.property
    def action_comp_b(self):
        """Message field 'action_comp_b'."""
        return self._action_comp_b

    @action_comp_b.setter
    def action_comp_b(self, value):
        if __debug__:
            from g1_interfaces.msg import ActionComp
            assert \
                isinstance(value, ActionComp), \
                "The 'action_comp_b' field must be a sub message of type 'ActionComp'"
        self._action_comp_b = value

    @builtins.property
    def execute_status_b(self):
        """Message field 'execute_status_b'."""
        return self._execute_status_b

    @execute_status_b.setter
    def execute_status_b(self, value):
        if __debug__:
            from g1_interfaces.msg import ExecuteStatus
            assert \
                isinstance(value, ExecuteStatus), \
                "The 'execute_status_b' field must be a sub message of type 'ExecuteStatus'"
        self._execute_status_b = value


# Import statements for member types

# already imported above
# import builtins

# already imported above
# import rosidl_parser.definition


class Metaclass_ExecutionMotion_SendGoal_Request(type):
    """Metaclass of message 'ExecutionMotion_SendGoal_Request'."""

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
                'g1_interfaces.action.ExecutionMotion_SendGoal_Request')
            logger.debug(
                'Failed to import needed modules for type support:\n' +
                traceback.format_exc())
        else:
            cls._CREATE_ROS_MESSAGE = module.create_ros_message_msg__action__execution_motion__send_goal__request
            cls._CONVERT_FROM_PY = module.convert_from_py_msg__action__execution_motion__send_goal__request
            cls._CONVERT_TO_PY = module.convert_to_py_msg__action__execution_motion__send_goal__request
            cls._TYPE_SUPPORT = module.type_support_msg__action__execution_motion__send_goal__request
            cls._DESTROY_ROS_MESSAGE = module.destroy_ros_message_msg__action__execution_motion__send_goal__request

            from g1_interfaces.action import ExecutionMotion
            if ExecutionMotion.Goal.__class__._TYPE_SUPPORT is None:
                ExecutionMotion.Goal.__class__.__import_type_support__()

            from unique_identifier_msgs.msg import UUID
            if UUID.__class__._TYPE_SUPPORT is None:
                UUID.__class__.__import_type_support__()

    @classmethod
    def __prepare__(cls, name, bases, **kwargs):
        # list constant names here so that they appear in the help text of
        # the message class under "Data and other attributes defined here:"
        # as well as populate each message instance
        return {
        }


class ExecutionMotion_SendGoal_Request(metaclass=Metaclass_ExecutionMotion_SendGoal_Request):
    """Message class 'ExecutionMotion_SendGoal_Request'."""

    __slots__ = [
        '_goal_id',
        '_goal',
    ]

    _fields_and_field_types = {
        'goal_id': 'unique_identifier_msgs/UUID',
        'goal': 'g1_interfaces/ExecutionMotion_Goal',
    }

    SLOT_TYPES = (
        rosidl_parser.definition.NamespacedType(['unique_identifier_msgs', 'msg'], 'UUID'),  # noqa: E501
        rosidl_parser.definition.NamespacedType(['g1_interfaces', 'action'], 'ExecutionMotion_Goal'),  # noqa: E501
    )

    def __init__(self, **kwargs):
        assert all('_' + key in self.__slots__ for key in kwargs.keys()), \
            'Invalid arguments passed to constructor: %s' % \
            ', '.join(sorted(k for k in kwargs.keys() if '_' + k not in self.__slots__))
        from unique_identifier_msgs.msg import UUID
        self.goal_id = kwargs.get('goal_id', UUID())
        from g1_interfaces.action._execution_motion import ExecutionMotion_Goal
        self.goal = kwargs.get('goal', ExecutionMotion_Goal())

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
        if self.goal_id != other.goal_id:
            return False
        if self.goal != other.goal:
            return False
        return True

    @classmethod
    def get_fields_and_field_types(cls):
        from copy import copy
        return copy(cls._fields_and_field_types)

    @builtins.property
    def goal_id(self):
        """Message field 'goal_id'."""
        return self._goal_id

    @goal_id.setter
    def goal_id(self, value):
        if __debug__:
            from unique_identifier_msgs.msg import UUID
            assert \
                isinstance(value, UUID), \
                "The 'goal_id' field must be a sub message of type 'UUID'"
        self._goal_id = value

    @builtins.property
    def goal(self):
        """Message field 'goal'."""
        return self._goal

    @goal.setter
    def goal(self, value):
        if __debug__:
            from g1_interfaces.action._execution_motion import ExecutionMotion_Goal
            assert \
                isinstance(value, ExecutionMotion_Goal), \
                "The 'goal' field must be a sub message of type 'ExecutionMotion_Goal'"
        self._goal = value


# Import statements for member types

# already imported above
# import builtins

# already imported above
# import rosidl_parser.definition


class Metaclass_ExecutionMotion_SendGoal_Response(type):
    """Metaclass of message 'ExecutionMotion_SendGoal_Response'."""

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
                'g1_interfaces.action.ExecutionMotion_SendGoal_Response')
            logger.debug(
                'Failed to import needed modules for type support:\n' +
                traceback.format_exc())
        else:
            cls._CREATE_ROS_MESSAGE = module.create_ros_message_msg__action__execution_motion__send_goal__response
            cls._CONVERT_FROM_PY = module.convert_from_py_msg__action__execution_motion__send_goal__response
            cls._CONVERT_TO_PY = module.convert_to_py_msg__action__execution_motion__send_goal__response
            cls._TYPE_SUPPORT = module.type_support_msg__action__execution_motion__send_goal__response
            cls._DESTROY_ROS_MESSAGE = module.destroy_ros_message_msg__action__execution_motion__send_goal__response

            from builtin_interfaces.msg import Time
            if Time.__class__._TYPE_SUPPORT is None:
                Time.__class__.__import_type_support__()

    @classmethod
    def __prepare__(cls, name, bases, **kwargs):
        # list constant names here so that they appear in the help text of
        # the message class under "Data and other attributes defined here:"
        # as well as populate each message instance
        return {
        }


class ExecutionMotion_SendGoal_Response(metaclass=Metaclass_ExecutionMotion_SendGoal_Response):
    """Message class 'ExecutionMotion_SendGoal_Response'."""

    __slots__ = [
        '_accepted',
        '_stamp',
    ]

    _fields_and_field_types = {
        'accepted': 'boolean',
        'stamp': 'builtin_interfaces/Time',
    }

    SLOT_TYPES = (
        rosidl_parser.definition.BasicType('boolean'),  # noqa: E501
        rosidl_parser.definition.NamespacedType(['builtin_interfaces', 'msg'], 'Time'),  # noqa: E501
    )

    def __init__(self, **kwargs):
        assert all('_' + key in self.__slots__ for key in kwargs.keys()), \
            'Invalid arguments passed to constructor: %s' % \
            ', '.join(sorted(k for k in kwargs.keys() if '_' + k not in self.__slots__))
        self.accepted = kwargs.get('accepted', bool())
        from builtin_interfaces.msg import Time
        self.stamp = kwargs.get('stamp', Time())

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
        if self.accepted != other.accepted:
            return False
        if self.stamp != other.stamp:
            return False
        return True

    @classmethod
    def get_fields_and_field_types(cls):
        from copy import copy
        return copy(cls._fields_and_field_types)

    @builtins.property
    def accepted(self):
        """Message field 'accepted'."""
        return self._accepted

    @accepted.setter
    def accepted(self, value):
        if __debug__:
            assert \
                isinstance(value, bool), \
                "The 'accepted' field must be of type 'bool'"
        self._accepted = value

    @builtins.property
    def stamp(self):
        """Message field 'stamp'."""
        return self._stamp

    @stamp.setter
    def stamp(self, value):
        if __debug__:
            from builtin_interfaces.msg import Time
            assert \
                isinstance(value, Time), \
                "The 'stamp' field must be a sub message of type 'Time'"
        self._stamp = value


class Metaclass_ExecutionMotion_SendGoal(type):
    """Metaclass of service 'ExecutionMotion_SendGoal'."""

    _TYPE_SUPPORT = None

    @classmethod
    def __import_type_support__(cls):
        try:
            from rosidl_generator_py import import_type_support
            module = import_type_support('g1_interfaces')
        except ImportError:
            import logging
            import traceback
            logger = logging.getLogger(
                'g1_interfaces.action.ExecutionMotion_SendGoal')
            logger.debug(
                'Failed to import needed modules for type support:\n' +
                traceback.format_exc())
        else:
            cls._TYPE_SUPPORT = module.type_support_srv__action__execution_motion__send_goal

            from g1_interfaces.action import _execution_motion
            if _execution_motion.Metaclass_ExecutionMotion_SendGoal_Request._TYPE_SUPPORT is None:
                _execution_motion.Metaclass_ExecutionMotion_SendGoal_Request.__import_type_support__()
            if _execution_motion.Metaclass_ExecutionMotion_SendGoal_Response._TYPE_SUPPORT is None:
                _execution_motion.Metaclass_ExecutionMotion_SendGoal_Response.__import_type_support__()


class ExecutionMotion_SendGoal(metaclass=Metaclass_ExecutionMotion_SendGoal):
    from g1_interfaces.action._execution_motion import ExecutionMotion_SendGoal_Request as Request
    from g1_interfaces.action._execution_motion import ExecutionMotion_SendGoal_Response as Response

    def __init__(self):
        raise NotImplementedError('Service classes can not be instantiated')


# Import statements for member types

# already imported above
# import builtins

# already imported above
# import rosidl_parser.definition


class Metaclass_ExecutionMotion_GetResult_Request(type):
    """Metaclass of message 'ExecutionMotion_GetResult_Request'."""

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
                'g1_interfaces.action.ExecutionMotion_GetResult_Request')
            logger.debug(
                'Failed to import needed modules for type support:\n' +
                traceback.format_exc())
        else:
            cls._CREATE_ROS_MESSAGE = module.create_ros_message_msg__action__execution_motion__get_result__request
            cls._CONVERT_FROM_PY = module.convert_from_py_msg__action__execution_motion__get_result__request
            cls._CONVERT_TO_PY = module.convert_to_py_msg__action__execution_motion__get_result__request
            cls._TYPE_SUPPORT = module.type_support_msg__action__execution_motion__get_result__request
            cls._DESTROY_ROS_MESSAGE = module.destroy_ros_message_msg__action__execution_motion__get_result__request

            from unique_identifier_msgs.msg import UUID
            if UUID.__class__._TYPE_SUPPORT is None:
                UUID.__class__.__import_type_support__()

    @classmethod
    def __prepare__(cls, name, bases, **kwargs):
        # list constant names here so that they appear in the help text of
        # the message class under "Data and other attributes defined here:"
        # as well as populate each message instance
        return {
        }


class ExecutionMotion_GetResult_Request(metaclass=Metaclass_ExecutionMotion_GetResult_Request):
    """Message class 'ExecutionMotion_GetResult_Request'."""

    __slots__ = [
        '_goal_id',
    ]

    _fields_and_field_types = {
        'goal_id': 'unique_identifier_msgs/UUID',
    }

    SLOT_TYPES = (
        rosidl_parser.definition.NamespacedType(['unique_identifier_msgs', 'msg'], 'UUID'),  # noqa: E501
    )

    def __init__(self, **kwargs):
        assert all('_' + key in self.__slots__ for key in kwargs.keys()), \
            'Invalid arguments passed to constructor: %s' % \
            ', '.join(sorted(k for k in kwargs.keys() if '_' + k not in self.__slots__))
        from unique_identifier_msgs.msg import UUID
        self.goal_id = kwargs.get('goal_id', UUID())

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
        if self.goal_id != other.goal_id:
            return False
        return True

    @classmethod
    def get_fields_and_field_types(cls):
        from copy import copy
        return copy(cls._fields_and_field_types)

    @builtins.property
    def goal_id(self):
        """Message field 'goal_id'."""
        return self._goal_id

    @goal_id.setter
    def goal_id(self, value):
        if __debug__:
            from unique_identifier_msgs.msg import UUID
            assert \
                isinstance(value, UUID), \
                "The 'goal_id' field must be a sub message of type 'UUID'"
        self._goal_id = value


# Import statements for member types

# already imported above
# import builtins

# already imported above
# import rosidl_parser.definition


class Metaclass_ExecutionMotion_GetResult_Response(type):
    """Metaclass of message 'ExecutionMotion_GetResult_Response'."""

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
                'g1_interfaces.action.ExecutionMotion_GetResult_Response')
            logger.debug(
                'Failed to import needed modules for type support:\n' +
                traceback.format_exc())
        else:
            cls._CREATE_ROS_MESSAGE = module.create_ros_message_msg__action__execution_motion__get_result__response
            cls._CONVERT_FROM_PY = module.convert_from_py_msg__action__execution_motion__get_result__response
            cls._CONVERT_TO_PY = module.convert_to_py_msg__action__execution_motion__get_result__response
            cls._TYPE_SUPPORT = module.type_support_msg__action__execution_motion__get_result__response
            cls._DESTROY_ROS_MESSAGE = module.destroy_ros_message_msg__action__execution_motion__get_result__response

            from g1_interfaces.action import ExecutionMotion
            if ExecutionMotion.Result.__class__._TYPE_SUPPORT is None:
                ExecutionMotion.Result.__class__.__import_type_support__()

    @classmethod
    def __prepare__(cls, name, bases, **kwargs):
        # list constant names here so that they appear in the help text of
        # the message class under "Data and other attributes defined here:"
        # as well as populate each message instance
        return {
        }


class ExecutionMotion_GetResult_Response(metaclass=Metaclass_ExecutionMotion_GetResult_Response):
    """Message class 'ExecutionMotion_GetResult_Response'."""

    __slots__ = [
        '_status',
        '_result',
    ]

    _fields_and_field_types = {
        'status': 'int8',
        'result': 'g1_interfaces/ExecutionMotion_Result',
    }

    SLOT_TYPES = (
        rosidl_parser.definition.BasicType('int8'),  # noqa: E501
        rosidl_parser.definition.NamespacedType(['g1_interfaces', 'action'], 'ExecutionMotion_Result'),  # noqa: E501
    )

    def __init__(self, **kwargs):
        assert all('_' + key in self.__slots__ for key in kwargs.keys()), \
            'Invalid arguments passed to constructor: %s' % \
            ', '.join(sorted(k for k in kwargs.keys() if '_' + k not in self.__slots__))
        self.status = kwargs.get('status', int())
        from g1_interfaces.action._execution_motion import ExecutionMotion_Result
        self.result = kwargs.get('result', ExecutionMotion_Result())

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
        if self.status != other.status:
            return False
        if self.result != other.result:
            return False
        return True

    @classmethod
    def get_fields_and_field_types(cls):
        from copy import copy
        return copy(cls._fields_and_field_types)

    @builtins.property
    def status(self):
        """Message field 'status'."""
        return self._status

    @status.setter
    def status(self, value):
        if __debug__:
            assert \
                isinstance(value, int), \
                "The 'status' field must be of type 'int'"
            assert value >= -128 and value < 128, \
                "The 'status' field must be an integer in [-128, 127]"
        self._status = value

    @builtins.property
    def result(self):
        """Message field 'result'."""
        return self._result

    @result.setter
    def result(self, value):
        if __debug__:
            from g1_interfaces.action._execution_motion import ExecutionMotion_Result
            assert \
                isinstance(value, ExecutionMotion_Result), \
                "The 'result' field must be a sub message of type 'ExecutionMotion_Result'"
        self._result = value


class Metaclass_ExecutionMotion_GetResult(type):
    """Metaclass of service 'ExecutionMotion_GetResult'."""

    _TYPE_SUPPORT = None

    @classmethod
    def __import_type_support__(cls):
        try:
            from rosidl_generator_py import import_type_support
            module = import_type_support('g1_interfaces')
        except ImportError:
            import logging
            import traceback
            logger = logging.getLogger(
                'g1_interfaces.action.ExecutionMotion_GetResult')
            logger.debug(
                'Failed to import needed modules for type support:\n' +
                traceback.format_exc())
        else:
            cls._TYPE_SUPPORT = module.type_support_srv__action__execution_motion__get_result

            from g1_interfaces.action import _execution_motion
            if _execution_motion.Metaclass_ExecutionMotion_GetResult_Request._TYPE_SUPPORT is None:
                _execution_motion.Metaclass_ExecutionMotion_GetResult_Request.__import_type_support__()
            if _execution_motion.Metaclass_ExecutionMotion_GetResult_Response._TYPE_SUPPORT is None:
                _execution_motion.Metaclass_ExecutionMotion_GetResult_Response.__import_type_support__()


class ExecutionMotion_GetResult(metaclass=Metaclass_ExecutionMotion_GetResult):
    from g1_interfaces.action._execution_motion import ExecutionMotion_GetResult_Request as Request
    from g1_interfaces.action._execution_motion import ExecutionMotion_GetResult_Response as Response

    def __init__(self):
        raise NotImplementedError('Service classes can not be instantiated')


# Import statements for member types

# already imported above
# import builtins

# already imported above
# import rosidl_parser.definition


class Metaclass_ExecutionMotion_FeedbackMessage(type):
    """Metaclass of message 'ExecutionMotion_FeedbackMessage'."""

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
                'g1_interfaces.action.ExecutionMotion_FeedbackMessage')
            logger.debug(
                'Failed to import needed modules for type support:\n' +
                traceback.format_exc())
        else:
            cls._CREATE_ROS_MESSAGE = module.create_ros_message_msg__action__execution_motion__feedback_message
            cls._CONVERT_FROM_PY = module.convert_from_py_msg__action__execution_motion__feedback_message
            cls._CONVERT_TO_PY = module.convert_to_py_msg__action__execution_motion__feedback_message
            cls._TYPE_SUPPORT = module.type_support_msg__action__execution_motion__feedback_message
            cls._DESTROY_ROS_MESSAGE = module.destroy_ros_message_msg__action__execution_motion__feedback_message

            from g1_interfaces.action import ExecutionMotion
            if ExecutionMotion.Feedback.__class__._TYPE_SUPPORT is None:
                ExecutionMotion.Feedback.__class__.__import_type_support__()

            from unique_identifier_msgs.msg import UUID
            if UUID.__class__._TYPE_SUPPORT is None:
                UUID.__class__.__import_type_support__()

    @classmethod
    def __prepare__(cls, name, bases, **kwargs):
        # list constant names here so that they appear in the help text of
        # the message class under "Data and other attributes defined here:"
        # as well as populate each message instance
        return {
        }


class ExecutionMotion_FeedbackMessage(metaclass=Metaclass_ExecutionMotion_FeedbackMessage):
    """Message class 'ExecutionMotion_FeedbackMessage'."""

    __slots__ = [
        '_goal_id',
        '_feedback',
    ]

    _fields_and_field_types = {
        'goal_id': 'unique_identifier_msgs/UUID',
        'feedback': 'g1_interfaces/ExecutionMotion_Feedback',
    }

    SLOT_TYPES = (
        rosidl_parser.definition.NamespacedType(['unique_identifier_msgs', 'msg'], 'UUID'),  # noqa: E501
        rosidl_parser.definition.NamespacedType(['g1_interfaces', 'action'], 'ExecutionMotion_Feedback'),  # noqa: E501
    )

    def __init__(self, **kwargs):
        assert all('_' + key in self.__slots__ for key in kwargs.keys()), \
            'Invalid arguments passed to constructor: %s' % \
            ', '.join(sorted(k for k in kwargs.keys() if '_' + k not in self.__slots__))
        from unique_identifier_msgs.msg import UUID
        self.goal_id = kwargs.get('goal_id', UUID())
        from g1_interfaces.action._execution_motion import ExecutionMotion_Feedback
        self.feedback = kwargs.get('feedback', ExecutionMotion_Feedback())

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
        if self.goal_id != other.goal_id:
            return False
        if self.feedback != other.feedback:
            return False
        return True

    @classmethod
    def get_fields_and_field_types(cls):
        from copy import copy
        return copy(cls._fields_and_field_types)

    @builtins.property
    def goal_id(self):
        """Message field 'goal_id'."""
        return self._goal_id

    @goal_id.setter
    def goal_id(self, value):
        if __debug__:
            from unique_identifier_msgs.msg import UUID
            assert \
                isinstance(value, UUID), \
                "The 'goal_id' field must be a sub message of type 'UUID'"
        self._goal_id = value

    @builtins.property
    def feedback(self):
        """Message field 'feedback'."""
        return self._feedback

    @feedback.setter
    def feedback(self, value):
        if __debug__:
            from g1_interfaces.action._execution_motion import ExecutionMotion_Feedback
            assert \
                isinstance(value, ExecutionMotion_Feedback), \
                "The 'feedback' field must be a sub message of type 'ExecutionMotion_Feedback'"
        self._feedback = value


class Metaclass_ExecutionMotion(type):
    """Metaclass of action 'ExecutionMotion'."""

    _TYPE_SUPPORT = None

    @classmethod
    def __import_type_support__(cls):
        try:
            from rosidl_generator_py import import_type_support
            module = import_type_support('g1_interfaces')
        except ImportError:
            import logging
            import traceback
            logger = logging.getLogger(
                'g1_interfaces.action.ExecutionMotion')
            logger.debug(
                'Failed to import needed modules for type support:\n' +
                traceback.format_exc())
        else:
            cls._TYPE_SUPPORT = module.type_support_action__action__execution_motion

            from action_msgs.msg import _goal_status_array
            if _goal_status_array.Metaclass_GoalStatusArray._TYPE_SUPPORT is None:
                _goal_status_array.Metaclass_GoalStatusArray.__import_type_support__()
            from action_msgs.srv import _cancel_goal
            if _cancel_goal.Metaclass_CancelGoal._TYPE_SUPPORT is None:
                _cancel_goal.Metaclass_CancelGoal.__import_type_support__()

            from g1_interfaces.action import _execution_motion
            if _execution_motion.Metaclass_ExecutionMotion_SendGoal._TYPE_SUPPORT is None:
                _execution_motion.Metaclass_ExecutionMotion_SendGoal.__import_type_support__()
            if _execution_motion.Metaclass_ExecutionMotion_GetResult._TYPE_SUPPORT is None:
                _execution_motion.Metaclass_ExecutionMotion_GetResult.__import_type_support__()
            if _execution_motion.Metaclass_ExecutionMotion_FeedbackMessage._TYPE_SUPPORT is None:
                _execution_motion.Metaclass_ExecutionMotion_FeedbackMessage.__import_type_support__()


class ExecutionMotion(metaclass=Metaclass_ExecutionMotion):

    # The goal message defined in the action definition.
    from g1_interfaces.action._execution_motion import ExecutionMotion_Goal as Goal
    # The result message defined in the action definition.
    from g1_interfaces.action._execution_motion import ExecutionMotion_Result as Result
    # The feedback message defined in the action definition.
    from g1_interfaces.action._execution_motion import ExecutionMotion_Feedback as Feedback

    class Impl:

        # The send_goal service using a wrapped version of the goal message as a request.
        from g1_interfaces.action._execution_motion import ExecutionMotion_SendGoal as SendGoalService
        # The get_result service using a wrapped version of the result message as a response.
        from g1_interfaces.action._execution_motion import ExecutionMotion_GetResult as GetResultService
        # The feedback message with generic fields which wraps the feedback message.
        from g1_interfaces.action._execution_motion import ExecutionMotion_FeedbackMessage as FeedbackMessage

        # The generic service to cancel a goal.
        from action_msgs.srv._cancel_goal import CancelGoal as CancelGoalService
        # The generic message for get the status of a goal.
        from action_msgs.msg._goal_status_array import GoalStatusArray as GoalStatusMessage

    def __init__(self):
        raise NotImplementedError('Action classes can not be instantiated')
