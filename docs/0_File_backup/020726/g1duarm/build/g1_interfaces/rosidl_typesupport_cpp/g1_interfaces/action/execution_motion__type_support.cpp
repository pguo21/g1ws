// generated from rosidl_typesupport_cpp/resource/idl__type_support.cpp.em
// with input from g1_interfaces:action/ExecutionMotion.idl
// generated code does not contain a copyright notice

#include "cstddef"
#include "rosidl_runtime_c/message_type_support_struct.h"
#include "g1_interfaces/action/detail/execution_motion__struct.hpp"
#include "rosidl_typesupport_cpp/identifier.hpp"
#include "rosidl_typesupport_cpp/message_type_support.hpp"
#include "rosidl_typesupport_c/type_support_map.h"
#include "rosidl_typesupport_cpp/message_type_support_dispatch.hpp"
#include "rosidl_typesupport_cpp/visibility_control.h"
#include "rosidl_typesupport_interface/macros.h"

namespace g1_interfaces
{

namespace action
{

namespace rosidl_typesupport_cpp
{

typedef struct _ExecutionMotion_Goal_type_support_ids_t
{
  const char * typesupport_identifier[2];
} _ExecutionMotion_Goal_type_support_ids_t;

static const _ExecutionMotion_Goal_type_support_ids_t _ExecutionMotion_Goal_message_typesupport_ids = {
  {
    "rosidl_typesupport_fastrtps_cpp",  // ::rosidl_typesupport_fastrtps_cpp::typesupport_identifier,
    "rosidl_typesupport_introspection_cpp",  // ::rosidl_typesupport_introspection_cpp::typesupport_identifier,
  }
};

typedef struct _ExecutionMotion_Goal_type_support_symbol_names_t
{
  const char * symbol_name[2];
} _ExecutionMotion_Goal_type_support_symbol_names_t;

#define STRINGIFY_(s) #s
#define STRINGIFY(s) STRINGIFY_(s)

static const _ExecutionMotion_Goal_type_support_symbol_names_t _ExecutionMotion_Goal_message_typesupport_symbol_names = {
  {
    STRINGIFY(ROSIDL_TYPESUPPORT_INTERFACE__MESSAGE_SYMBOL_NAME(rosidl_typesupport_fastrtps_cpp, g1_interfaces, action, ExecutionMotion_Goal)),
    STRINGIFY(ROSIDL_TYPESUPPORT_INTERFACE__MESSAGE_SYMBOL_NAME(rosidl_typesupport_introspection_cpp, g1_interfaces, action, ExecutionMotion_Goal)),
  }
};

typedef struct _ExecutionMotion_Goal_type_support_data_t
{
  void * data[2];
} _ExecutionMotion_Goal_type_support_data_t;

static _ExecutionMotion_Goal_type_support_data_t _ExecutionMotion_Goal_message_typesupport_data = {
  {
    0,  // will store the shared library later
    0,  // will store the shared library later
  }
};

static const type_support_map_t _ExecutionMotion_Goal_message_typesupport_map = {
  2,
  "g1_interfaces",
  &_ExecutionMotion_Goal_message_typesupport_ids.typesupport_identifier[0],
  &_ExecutionMotion_Goal_message_typesupport_symbol_names.symbol_name[0],
  &_ExecutionMotion_Goal_message_typesupport_data.data[0],
};

static const rosidl_message_type_support_t ExecutionMotion_Goal_message_type_support_handle = {
  ::rosidl_typesupport_cpp::typesupport_identifier,
  reinterpret_cast<const type_support_map_t *>(&_ExecutionMotion_Goal_message_typesupport_map),
  ::rosidl_typesupport_cpp::get_message_typesupport_handle_function,
};

}  // namespace rosidl_typesupport_cpp

}  // namespace action

}  // namespace g1_interfaces

namespace rosidl_typesupport_cpp
{

template<>
ROSIDL_TYPESUPPORT_CPP_PUBLIC
const rosidl_message_type_support_t *
get_message_type_support_handle<g1_interfaces::action::ExecutionMotion_Goal>()
{
  return &::g1_interfaces::action::rosidl_typesupport_cpp::ExecutionMotion_Goal_message_type_support_handle;
}

#ifdef __cplusplus
extern "C"
{
#endif

ROSIDL_TYPESUPPORT_CPP_PUBLIC
const rosidl_message_type_support_t *
ROSIDL_TYPESUPPORT_INTERFACE__MESSAGE_SYMBOL_NAME(rosidl_typesupport_cpp, g1_interfaces, action, ExecutionMotion_Goal)() {
  return get_message_type_support_handle<g1_interfaces::action::ExecutionMotion_Goal>();
}

#ifdef __cplusplus
}
#endif
}  // namespace rosidl_typesupport_cpp

// already included above
// #include "cstddef"
// already included above
// #include "rosidl_runtime_c/message_type_support_struct.h"
// already included above
// #include "g1_interfaces/action/detail/execution_motion__struct.hpp"
// already included above
// #include "rosidl_typesupport_cpp/identifier.hpp"
// already included above
// #include "rosidl_typesupport_cpp/message_type_support.hpp"
// already included above
// #include "rosidl_typesupport_c/type_support_map.h"
// already included above
// #include "rosidl_typesupport_cpp/message_type_support_dispatch.hpp"
// already included above
// #include "rosidl_typesupport_cpp/visibility_control.h"
// already included above
// #include "rosidl_typesupport_interface/macros.h"

namespace g1_interfaces
{

namespace action
{

namespace rosidl_typesupport_cpp
{

typedef struct _ExecutionMotion_Result_type_support_ids_t
{
  const char * typesupport_identifier[2];
} _ExecutionMotion_Result_type_support_ids_t;

static const _ExecutionMotion_Result_type_support_ids_t _ExecutionMotion_Result_message_typesupport_ids = {
  {
    "rosidl_typesupport_fastrtps_cpp",  // ::rosidl_typesupport_fastrtps_cpp::typesupport_identifier,
    "rosidl_typesupport_introspection_cpp",  // ::rosidl_typesupport_introspection_cpp::typesupport_identifier,
  }
};

typedef struct _ExecutionMotion_Result_type_support_symbol_names_t
{
  const char * symbol_name[2];
} _ExecutionMotion_Result_type_support_symbol_names_t;

#define STRINGIFY_(s) #s
#define STRINGIFY(s) STRINGIFY_(s)

static const _ExecutionMotion_Result_type_support_symbol_names_t _ExecutionMotion_Result_message_typesupport_symbol_names = {
  {
    STRINGIFY(ROSIDL_TYPESUPPORT_INTERFACE__MESSAGE_SYMBOL_NAME(rosidl_typesupport_fastrtps_cpp, g1_interfaces, action, ExecutionMotion_Result)),
    STRINGIFY(ROSIDL_TYPESUPPORT_INTERFACE__MESSAGE_SYMBOL_NAME(rosidl_typesupport_introspection_cpp, g1_interfaces, action, ExecutionMotion_Result)),
  }
};

typedef struct _ExecutionMotion_Result_type_support_data_t
{
  void * data[2];
} _ExecutionMotion_Result_type_support_data_t;

static _ExecutionMotion_Result_type_support_data_t _ExecutionMotion_Result_message_typesupport_data = {
  {
    0,  // will store the shared library later
    0,  // will store the shared library later
  }
};

static const type_support_map_t _ExecutionMotion_Result_message_typesupport_map = {
  2,
  "g1_interfaces",
  &_ExecutionMotion_Result_message_typesupport_ids.typesupport_identifier[0],
  &_ExecutionMotion_Result_message_typesupport_symbol_names.symbol_name[0],
  &_ExecutionMotion_Result_message_typesupport_data.data[0],
};

static const rosidl_message_type_support_t ExecutionMotion_Result_message_type_support_handle = {
  ::rosidl_typesupport_cpp::typesupport_identifier,
  reinterpret_cast<const type_support_map_t *>(&_ExecutionMotion_Result_message_typesupport_map),
  ::rosidl_typesupport_cpp::get_message_typesupport_handle_function,
};

}  // namespace rosidl_typesupport_cpp

}  // namespace action

}  // namespace g1_interfaces

namespace rosidl_typesupport_cpp
{

template<>
ROSIDL_TYPESUPPORT_CPP_PUBLIC
const rosidl_message_type_support_t *
get_message_type_support_handle<g1_interfaces::action::ExecutionMotion_Result>()
{
  return &::g1_interfaces::action::rosidl_typesupport_cpp::ExecutionMotion_Result_message_type_support_handle;
}

#ifdef __cplusplus
extern "C"
{
#endif

ROSIDL_TYPESUPPORT_CPP_PUBLIC
const rosidl_message_type_support_t *
ROSIDL_TYPESUPPORT_INTERFACE__MESSAGE_SYMBOL_NAME(rosidl_typesupport_cpp, g1_interfaces, action, ExecutionMotion_Result)() {
  return get_message_type_support_handle<g1_interfaces::action::ExecutionMotion_Result>();
}

#ifdef __cplusplus
}
#endif
}  // namespace rosidl_typesupport_cpp

// already included above
// #include "cstddef"
// already included above
// #include "rosidl_runtime_c/message_type_support_struct.h"
// already included above
// #include "g1_interfaces/action/detail/execution_motion__struct.hpp"
// already included above
// #include "rosidl_typesupport_cpp/identifier.hpp"
// already included above
// #include "rosidl_typesupport_cpp/message_type_support.hpp"
// already included above
// #include "rosidl_typesupport_c/type_support_map.h"
// already included above
// #include "rosidl_typesupport_cpp/message_type_support_dispatch.hpp"
// already included above
// #include "rosidl_typesupport_cpp/visibility_control.h"
// already included above
// #include "rosidl_typesupport_interface/macros.h"

namespace g1_interfaces
{

namespace action
{

namespace rosidl_typesupport_cpp
{

typedef struct _ExecutionMotion_Feedback_type_support_ids_t
{
  const char * typesupport_identifier[2];
} _ExecutionMotion_Feedback_type_support_ids_t;

static const _ExecutionMotion_Feedback_type_support_ids_t _ExecutionMotion_Feedback_message_typesupport_ids = {
  {
    "rosidl_typesupport_fastrtps_cpp",  // ::rosidl_typesupport_fastrtps_cpp::typesupport_identifier,
    "rosidl_typesupport_introspection_cpp",  // ::rosidl_typesupport_introspection_cpp::typesupport_identifier,
  }
};

typedef struct _ExecutionMotion_Feedback_type_support_symbol_names_t
{
  const char * symbol_name[2];
} _ExecutionMotion_Feedback_type_support_symbol_names_t;

#define STRINGIFY_(s) #s
#define STRINGIFY(s) STRINGIFY_(s)

static const _ExecutionMotion_Feedback_type_support_symbol_names_t _ExecutionMotion_Feedback_message_typesupport_symbol_names = {
  {
    STRINGIFY(ROSIDL_TYPESUPPORT_INTERFACE__MESSAGE_SYMBOL_NAME(rosidl_typesupport_fastrtps_cpp, g1_interfaces, action, ExecutionMotion_Feedback)),
    STRINGIFY(ROSIDL_TYPESUPPORT_INTERFACE__MESSAGE_SYMBOL_NAME(rosidl_typesupport_introspection_cpp, g1_interfaces, action, ExecutionMotion_Feedback)),
  }
};

typedef struct _ExecutionMotion_Feedback_type_support_data_t
{
  void * data[2];
} _ExecutionMotion_Feedback_type_support_data_t;

static _ExecutionMotion_Feedback_type_support_data_t _ExecutionMotion_Feedback_message_typesupport_data = {
  {
    0,  // will store the shared library later
    0,  // will store the shared library later
  }
};

static const type_support_map_t _ExecutionMotion_Feedback_message_typesupport_map = {
  2,
  "g1_interfaces",
  &_ExecutionMotion_Feedback_message_typesupport_ids.typesupport_identifier[0],
  &_ExecutionMotion_Feedback_message_typesupport_symbol_names.symbol_name[0],
  &_ExecutionMotion_Feedback_message_typesupport_data.data[0],
};

static const rosidl_message_type_support_t ExecutionMotion_Feedback_message_type_support_handle = {
  ::rosidl_typesupport_cpp::typesupport_identifier,
  reinterpret_cast<const type_support_map_t *>(&_ExecutionMotion_Feedback_message_typesupport_map),
  ::rosidl_typesupport_cpp::get_message_typesupport_handle_function,
};

}  // namespace rosidl_typesupport_cpp

}  // namespace action

}  // namespace g1_interfaces

namespace rosidl_typesupport_cpp
{

template<>
ROSIDL_TYPESUPPORT_CPP_PUBLIC
const rosidl_message_type_support_t *
get_message_type_support_handle<g1_interfaces::action::ExecutionMotion_Feedback>()
{
  return &::g1_interfaces::action::rosidl_typesupport_cpp::ExecutionMotion_Feedback_message_type_support_handle;
}

#ifdef __cplusplus
extern "C"
{
#endif

ROSIDL_TYPESUPPORT_CPP_PUBLIC
const rosidl_message_type_support_t *
ROSIDL_TYPESUPPORT_INTERFACE__MESSAGE_SYMBOL_NAME(rosidl_typesupport_cpp, g1_interfaces, action, ExecutionMotion_Feedback)() {
  return get_message_type_support_handle<g1_interfaces::action::ExecutionMotion_Feedback>();
}

#ifdef __cplusplus
}
#endif
}  // namespace rosidl_typesupport_cpp

// already included above
// #include "cstddef"
// already included above
// #include "rosidl_runtime_c/message_type_support_struct.h"
// already included above
// #include "g1_interfaces/action/detail/execution_motion__struct.hpp"
// already included above
// #include "rosidl_typesupport_cpp/identifier.hpp"
// already included above
// #include "rosidl_typesupport_cpp/message_type_support.hpp"
// already included above
// #include "rosidl_typesupport_c/type_support_map.h"
// already included above
// #include "rosidl_typesupport_cpp/message_type_support_dispatch.hpp"
// already included above
// #include "rosidl_typesupport_cpp/visibility_control.h"
// already included above
// #include "rosidl_typesupport_interface/macros.h"

namespace g1_interfaces
{

namespace action
{

namespace rosidl_typesupport_cpp
{

typedef struct _ExecutionMotion_SendGoal_Request_type_support_ids_t
{
  const char * typesupport_identifier[2];
} _ExecutionMotion_SendGoal_Request_type_support_ids_t;

static const _ExecutionMotion_SendGoal_Request_type_support_ids_t _ExecutionMotion_SendGoal_Request_message_typesupport_ids = {
  {
    "rosidl_typesupport_fastrtps_cpp",  // ::rosidl_typesupport_fastrtps_cpp::typesupport_identifier,
    "rosidl_typesupport_introspection_cpp",  // ::rosidl_typesupport_introspection_cpp::typesupport_identifier,
  }
};

typedef struct _ExecutionMotion_SendGoal_Request_type_support_symbol_names_t
{
  const char * symbol_name[2];
} _ExecutionMotion_SendGoal_Request_type_support_symbol_names_t;

#define STRINGIFY_(s) #s
#define STRINGIFY(s) STRINGIFY_(s)

static const _ExecutionMotion_SendGoal_Request_type_support_symbol_names_t _ExecutionMotion_SendGoal_Request_message_typesupport_symbol_names = {
  {
    STRINGIFY(ROSIDL_TYPESUPPORT_INTERFACE__MESSAGE_SYMBOL_NAME(rosidl_typesupport_fastrtps_cpp, g1_interfaces, action, ExecutionMotion_SendGoal_Request)),
    STRINGIFY(ROSIDL_TYPESUPPORT_INTERFACE__MESSAGE_SYMBOL_NAME(rosidl_typesupport_introspection_cpp, g1_interfaces, action, ExecutionMotion_SendGoal_Request)),
  }
};

typedef struct _ExecutionMotion_SendGoal_Request_type_support_data_t
{
  void * data[2];
} _ExecutionMotion_SendGoal_Request_type_support_data_t;

static _ExecutionMotion_SendGoal_Request_type_support_data_t _ExecutionMotion_SendGoal_Request_message_typesupport_data = {
  {
    0,  // will store the shared library later
    0,  // will store the shared library later
  }
};

static const type_support_map_t _ExecutionMotion_SendGoal_Request_message_typesupport_map = {
  2,
  "g1_interfaces",
  &_ExecutionMotion_SendGoal_Request_message_typesupport_ids.typesupport_identifier[0],
  &_ExecutionMotion_SendGoal_Request_message_typesupport_symbol_names.symbol_name[0],
  &_ExecutionMotion_SendGoal_Request_message_typesupport_data.data[0],
};

static const rosidl_message_type_support_t ExecutionMotion_SendGoal_Request_message_type_support_handle = {
  ::rosidl_typesupport_cpp::typesupport_identifier,
  reinterpret_cast<const type_support_map_t *>(&_ExecutionMotion_SendGoal_Request_message_typesupport_map),
  ::rosidl_typesupport_cpp::get_message_typesupport_handle_function,
};

}  // namespace rosidl_typesupport_cpp

}  // namespace action

}  // namespace g1_interfaces

namespace rosidl_typesupport_cpp
{

template<>
ROSIDL_TYPESUPPORT_CPP_PUBLIC
const rosidl_message_type_support_t *
get_message_type_support_handle<g1_interfaces::action::ExecutionMotion_SendGoal_Request>()
{
  return &::g1_interfaces::action::rosidl_typesupport_cpp::ExecutionMotion_SendGoal_Request_message_type_support_handle;
}

#ifdef __cplusplus
extern "C"
{
#endif

ROSIDL_TYPESUPPORT_CPP_PUBLIC
const rosidl_message_type_support_t *
ROSIDL_TYPESUPPORT_INTERFACE__MESSAGE_SYMBOL_NAME(rosidl_typesupport_cpp, g1_interfaces, action, ExecutionMotion_SendGoal_Request)() {
  return get_message_type_support_handle<g1_interfaces::action::ExecutionMotion_SendGoal_Request>();
}

#ifdef __cplusplus
}
#endif
}  // namespace rosidl_typesupport_cpp

// already included above
// #include "cstddef"
// already included above
// #include "rosidl_runtime_c/message_type_support_struct.h"
// already included above
// #include "g1_interfaces/action/detail/execution_motion__struct.hpp"
// already included above
// #include "rosidl_typesupport_cpp/identifier.hpp"
// already included above
// #include "rosidl_typesupport_cpp/message_type_support.hpp"
// already included above
// #include "rosidl_typesupport_c/type_support_map.h"
// already included above
// #include "rosidl_typesupport_cpp/message_type_support_dispatch.hpp"
// already included above
// #include "rosidl_typesupport_cpp/visibility_control.h"
// already included above
// #include "rosidl_typesupport_interface/macros.h"

namespace g1_interfaces
{

namespace action
{

namespace rosidl_typesupport_cpp
{

typedef struct _ExecutionMotion_SendGoal_Response_type_support_ids_t
{
  const char * typesupport_identifier[2];
} _ExecutionMotion_SendGoal_Response_type_support_ids_t;

static const _ExecutionMotion_SendGoal_Response_type_support_ids_t _ExecutionMotion_SendGoal_Response_message_typesupport_ids = {
  {
    "rosidl_typesupport_fastrtps_cpp",  // ::rosidl_typesupport_fastrtps_cpp::typesupport_identifier,
    "rosidl_typesupport_introspection_cpp",  // ::rosidl_typesupport_introspection_cpp::typesupport_identifier,
  }
};

typedef struct _ExecutionMotion_SendGoal_Response_type_support_symbol_names_t
{
  const char * symbol_name[2];
} _ExecutionMotion_SendGoal_Response_type_support_symbol_names_t;

#define STRINGIFY_(s) #s
#define STRINGIFY(s) STRINGIFY_(s)

static const _ExecutionMotion_SendGoal_Response_type_support_symbol_names_t _ExecutionMotion_SendGoal_Response_message_typesupport_symbol_names = {
  {
    STRINGIFY(ROSIDL_TYPESUPPORT_INTERFACE__MESSAGE_SYMBOL_NAME(rosidl_typesupport_fastrtps_cpp, g1_interfaces, action, ExecutionMotion_SendGoal_Response)),
    STRINGIFY(ROSIDL_TYPESUPPORT_INTERFACE__MESSAGE_SYMBOL_NAME(rosidl_typesupport_introspection_cpp, g1_interfaces, action, ExecutionMotion_SendGoal_Response)),
  }
};

typedef struct _ExecutionMotion_SendGoal_Response_type_support_data_t
{
  void * data[2];
} _ExecutionMotion_SendGoal_Response_type_support_data_t;

static _ExecutionMotion_SendGoal_Response_type_support_data_t _ExecutionMotion_SendGoal_Response_message_typesupport_data = {
  {
    0,  // will store the shared library later
    0,  // will store the shared library later
  }
};

static const type_support_map_t _ExecutionMotion_SendGoal_Response_message_typesupport_map = {
  2,
  "g1_interfaces",
  &_ExecutionMotion_SendGoal_Response_message_typesupport_ids.typesupport_identifier[0],
  &_ExecutionMotion_SendGoal_Response_message_typesupport_symbol_names.symbol_name[0],
  &_ExecutionMotion_SendGoal_Response_message_typesupport_data.data[0],
};

static const rosidl_message_type_support_t ExecutionMotion_SendGoal_Response_message_type_support_handle = {
  ::rosidl_typesupport_cpp::typesupport_identifier,
  reinterpret_cast<const type_support_map_t *>(&_ExecutionMotion_SendGoal_Response_message_typesupport_map),
  ::rosidl_typesupport_cpp::get_message_typesupport_handle_function,
};

}  // namespace rosidl_typesupport_cpp

}  // namespace action

}  // namespace g1_interfaces

namespace rosidl_typesupport_cpp
{

template<>
ROSIDL_TYPESUPPORT_CPP_PUBLIC
const rosidl_message_type_support_t *
get_message_type_support_handle<g1_interfaces::action::ExecutionMotion_SendGoal_Response>()
{
  return &::g1_interfaces::action::rosidl_typesupport_cpp::ExecutionMotion_SendGoal_Response_message_type_support_handle;
}

#ifdef __cplusplus
extern "C"
{
#endif

ROSIDL_TYPESUPPORT_CPP_PUBLIC
const rosidl_message_type_support_t *
ROSIDL_TYPESUPPORT_INTERFACE__MESSAGE_SYMBOL_NAME(rosidl_typesupport_cpp, g1_interfaces, action, ExecutionMotion_SendGoal_Response)() {
  return get_message_type_support_handle<g1_interfaces::action::ExecutionMotion_SendGoal_Response>();
}

#ifdef __cplusplus
}
#endif
}  // namespace rosidl_typesupport_cpp

// already included above
// #include "cstddef"
#include "rosidl_runtime_c/service_type_support_struct.h"
// already included above
// #include "g1_interfaces/action/detail/execution_motion__struct.hpp"
// already included above
// #include "rosidl_typesupport_cpp/identifier.hpp"
#include "rosidl_typesupport_cpp/service_type_support.hpp"
// already included above
// #include "rosidl_typesupport_c/type_support_map.h"
#include "rosidl_typesupport_cpp/service_type_support_dispatch.hpp"
// already included above
// #include "rosidl_typesupport_cpp/visibility_control.h"
// already included above
// #include "rosidl_typesupport_interface/macros.h"

namespace g1_interfaces
{

namespace action
{

namespace rosidl_typesupport_cpp
{

typedef struct _ExecutionMotion_SendGoal_type_support_ids_t
{
  const char * typesupport_identifier[2];
} _ExecutionMotion_SendGoal_type_support_ids_t;

static const _ExecutionMotion_SendGoal_type_support_ids_t _ExecutionMotion_SendGoal_service_typesupport_ids = {
  {
    "rosidl_typesupport_fastrtps_cpp",  // ::rosidl_typesupport_fastrtps_cpp::typesupport_identifier,
    "rosidl_typesupport_introspection_cpp",  // ::rosidl_typesupport_introspection_cpp::typesupport_identifier,
  }
};

typedef struct _ExecutionMotion_SendGoal_type_support_symbol_names_t
{
  const char * symbol_name[2];
} _ExecutionMotion_SendGoal_type_support_symbol_names_t;

#define STRINGIFY_(s) #s
#define STRINGIFY(s) STRINGIFY_(s)

static const _ExecutionMotion_SendGoal_type_support_symbol_names_t _ExecutionMotion_SendGoal_service_typesupport_symbol_names = {
  {
    STRINGIFY(ROSIDL_TYPESUPPORT_INTERFACE__SERVICE_SYMBOL_NAME(rosidl_typesupport_fastrtps_cpp, g1_interfaces, action, ExecutionMotion_SendGoal)),
    STRINGIFY(ROSIDL_TYPESUPPORT_INTERFACE__SERVICE_SYMBOL_NAME(rosidl_typesupport_introspection_cpp, g1_interfaces, action, ExecutionMotion_SendGoal)),
  }
};

typedef struct _ExecutionMotion_SendGoal_type_support_data_t
{
  void * data[2];
} _ExecutionMotion_SendGoal_type_support_data_t;

static _ExecutionMotion_SendGoal_type_support_data_t _ExecutionMotion_SendGoal_service_typesupport_data = {
  {
    0,  // will store the shared library later
    0,  // will store the shared library later
  }
};

static const type_support_map_t _ExecutionMotion_SendGoal_service_typesupport_map = {
  2,
  "g1_interfaces",
  &_ExecutionMotion_SendGoal_service_typesupport_ids.typesupport_identifier[0],
  &_ExecutionMotion_SendGoal_service_typesupport_symbol_names.symbol_name[0],
  &_ExecutionMotion_SendGoal_service_typesupport_data.data[0],
};

static const rosidl_service_type_support_t ExecutionMotion_SendGoal_service_type_support_handle = {
  ::rosidl_typesupport_cpp::typesupport_identifier,
  reinterpret_cast<const type_support_map_t *>(&_ExecutionMotion_SendGoal_service_typesupport_map),
  ::rosidl_typesupport_cpp::get_service_typesupport_handle_function,
};

}  // namespace rosidl_typesupport_cpp

}  // namespace action

}  // namespace g1_interfaces

namespace rosidl_typesupport_cpp
{

template<>
ROSIDL_TYPESUPPORT_CPP_PUBLIC
const rosidl_service_type_support_t *
get_service_type_support_handle<g1_interfaces::action::ExecutionMotion_SendGoal>()
{
  return &::g1_interfaces::action::rosidl_typesupport_cpp::ExecutionMotion_SendGoal_service_type_support_handle;
}

}  // namespace rosidl_typesupport_cpp

#ifdef __cplusplus
extern "C"
{
#endif

ROSIDL_TYPESUPPORT_CPP_PUBLIC
const rosidl_service_type_support_t *
ROSIDL_TYPESUPPORT_INTERFACE__SERVICE_SYMBOL_NAME(rosidl_typesupport_cpp, g1_interfaces, action, ExecutionMotion_SendGoal)() {
  return ::rosidl_typesupport_cpp::get_service_type_support_handle<g1_interfaces::action::ExecutionMotion_SendGoal>();
}

#ifdef __cplusplus
}
#endif

// already included above
// #include "cstddef"
// already included above
// #include "rosidl_runtime_c/message_type_support_struct.h"
// already included above
// #include "g1_interfaces/action/detail/execution_motion__struct.hpp"
// already included above
// #include "rosidl_typesupport_cpp/identifier.hpp"
// already included above
// #include "rosidl_typesupport_cpp/message_type_support.hpp"
// already included above
// #include "rosidl_typesupport_c/type_support_map.h"
// already included above
// #include "rosidl_typesupport_cpp/message_type_support_dispatch.hpp"
// already included above
// #include "rosidl_typesupport_cpp/visibility_control.h"
// already included above
// #include "rosidl_typesupport_interface/macros.h"

namespace g1_interfaces
{

namespace action
{

namespace rosidl_typesupport_cpp
{

typedef struct _ExecutionMotion_GetResult_Request_type_support_ids_t
{
  const char * typesupport_identifier[2];
} _ExecutionMotion_GetResult_Request_type_support_ids_t;

static const _ExecutionMotion_GetResult_Request_type_support_ids_t _ExecutionMotion_GetResult_Request_message_typesupport_ids = {
  {
    "rosidl_typesupport_fastrtps_cpp",  // ::rosidl_typesupport_fastrtps_cpp::typesupport_identifier,
    "rosidl_typesupport_introspection_cpp",  // ::rosidl_typesupport_introspection_cpp::typesupport_identifier,
  }
};

typedef struct _ExecutionMotion_GetResult_Request_type_support_symbol_names_t
{
  const char * symbol_name[2];
} _ExecutionMotion_GetResult_Request_type_support_symbol_names_t;

#define STRINGIFY_(s) #s
#define STRINGIFY(s) STRINGIFY_(s)

static const _ExecutionMotion_GetResult_Request_type_support_symbol_names_t _ExecutionMotion_GetResult_Request_message_typesupport_symbol_names = {
  {
    STRINGIFY(ROSIDL_TYPESUPPORT_INTERFACE__MESSAGE_SYMBOL_NAME(rosidl_typesupport_fastrtps_cpp, g1_interfaces, action, ExecutionMotion_GetResult_Request)),
    STRINGIFY(ROSIDL_TYPESUPPORT_INTERFACE__MESSAGE_SYMBOL_NAME(rosidl_typesupport_introspection_cpp, g1_interfaces, action, ExecutionMotion_GetResult_Request)),
  }
};

typedef struct _ExecutionMotion_GetResult_Request_type_support_data_t
{
  void * data[2];
} _ExecutionMotion_GetResult_Request_type_support_data_t;

static _ExecutionMotion_GetResult_Request_type_support_data_t _ExecutionMotion_GetResult_Request_message_typesupport_data = {
  {
    0,  // will store the shared library later
    0,  // will store the shared library later
  }
};

static const type_support_map_t _ExecutionMotion_GetResult_Request_message_typesupport_map = {
  2,
  "g1_interfaces",
  &_ExecutionMotion_GetResult_Request_message_typesupport_ids.typesupport_identifier[0],
  &_ExecutionMotion_GetResult_Request_message_typesupport_symbol_names.symbol_name[0],
  &_ExecutionMotion_GetResult_Request_message_typesupport_data.data[0],
};

static const rosidl_message_type_support_t ExecutionMotion_GetResult_Request_message_type_support_handle = {
  ::rosidl_typesupport_cpp::typesupport_identifier,
  reinterpret_cast<const type_support_map_t *>(&_ExecutionMotion_GetResult_Request_message_typesupport_map),
  ::rosidl_typesupport_cpp::get_message_typesupport_handle_function,
};

}  // namespace rosidl_typesupport_cpp

}  // namespace action

}  // namespace g1_interfaces

namespace rosidl_typesupport_cpp
{

template<>
ROSIDL_TYPESUPPORT_CPP_PUBLIC
const rosidl_message_type_support_t *
get_message_type_support_handle<g1_interfaces::action::ExecutionMotion_GetResult_Request>()
{
  return &::g1_interfaces::action::rosidl_typesupport_cpp::ExecutionMotion_GetResult_Request_message_type_support_handle;
}

#ifdef __cplusplus
extern "C"
{
#endif

ROSIDL_TYPESUPPORT_CPP_PUBLIC
const rosidl_message_type_support_t *
ROSIDL_TYPESUPPORT_INTERFACE__MESSAGE_SYMBOL_NAME(rosidl_typesupport_cpp, g1_interfaces, action, ExecutionMotion_GetResult_Request)() {
  return get_message_type_support_handle<g1_interfaces::action::ExecutionMotion_GetResult_Request>();
}

#ifdef __cplusplus
}
#endif
}  // namespace rosidl_typesupport_cpp

// already included above
// #include "cstddef"
// already included above
// #include "rosidl_runtime_c/message_type_support_struct.h"
// already included above
// #include "g1_interfaces/action/detail/execution_motion__struct.hpp"
// already included above
// #include "rosidl_typesupport_cpp/identifier.hpp"
// already included above
// #include "rosidl_typesupport_cpp/message_type_support.hpp"
// already included above
// #include "rosidl_typesupport_c/type_support_map.h"
// already included above
// #include "rosidl_typesupport_cpp/message_type_support_dispatch.hpp"
// already included above
// #include "rosidl_typesupport_cpp/visibility_control.h"
// already included above
// #include "rosidl_typesupport_interface/macros.h"

namespace g1_interfaces
{

namespace action
{

namespace rosidl_typesupport_cpp
{

typedef struct _ExecutionMotion_GetResult_Response_type_support_ids_t
{
  const char * typesupport_identifier[2];
} _ExecutionMotion_GetResult_Response_type_support_ids_t;

static const _ExecutionMotion_GetResult_Response_type_support_ids_t _ExecutionMotion_GetResult_Response_message_typesupport_ids = {
  {
    "rosidl_typesupport_fastrtps_cpp",  // ::rosidl_typesupport_fastrtps_cpp::typesupport_identifier,
    "rosidl_typesupport_introspection_cpp",  // ::rosidl_typesupport_introspection_cpp::typesupport_identifier,
  }
};

typedef struct _ExecutionMotion_GetResult_Response_type_support_symbol_names_t
{
  const char * symbol_name[2];
} _ExecutionMotion_GetResult_Response_type_support_symbol_names_t;

#define STRINGIFY_(s) #s
#define STRINGIFY(s) STRINGIFY_(s)

static const _ExecutionMotion_GetResult_Response_type_support_symbol_names_t _ExecutionMotion_GetResult_Response_message_typesupport_symbol_names = {
  {
    STRINGIFY(ROSIDL_TYPESUPPORT_INTERFACE__MESSAGE_SYMBOL_NAME(rosidl_typesupport_fastrtps_cpp, g1_interfaces, action, ExecutionMotion_GetResult_Response)),
    STRINGIFY(ROSIDL_TYPESUPPORT_INTERFACE__MESSAGE_SYMBOL_NAME(rosidl_typesupport_introspection_cpp, g1_interfaces, action, ExecutionMotion_GetResult_Response)),
  }
};

typedef struct _ExecutionMotion_GetResult_Response_type_support_data_t
{
  void * data[2];
} _ExecutionMotion_GetResult_Response_type_support_data_t;

static _ExecutionMotion_GetResult_Response_type_support_data_t _ExecutionMotion_GetResult_Response_message_typesupport_data = {
  {
    0,  // will store the shared library later
    0,  // will store the shared library later
  }
};

static const type_support_map_t _ExecutionMotion_GetResult_Response_message_typesupport_map = {
  2,
  "g1_interfaces",
  &_ExecutionMotion_GetResult_Response_message_typesupport_ids.typesupport_identifier[0],
  &_ExecutionMotion_GetResult_Response_message_typesupport_symbol_names.symbol_name[0],
  &_ExecutionMotion_GetResult_Response_message_typesupport_data.data[0],
};

static const rosidl_message_type_support_t ExecutionMotion_GetResult_Response_message_type_support_handle = {
  ::rosidl_typesupport_cpp::typesupport_identifier,
  reinterpret_cast<const type_support_map_t *>(&_ExecutionMotion_GetResult_Response_message_typesupport_map),
  ::rosidl_typesupport_cpp::get_message_typesupport_handle_function,
};

}  // namespace rosidl_typesupport_cpp

}  // namespace action

}  // namespace g1_interfaces

namespace rosidl_typesupport_cpp
{

template<>
ROSIDL_TYPESUPPORT_CPP_PUBLIC
const rosidl_message_type_support_t *
get_message_type_support_handle<g1_interfaces::action::ExecutionMotion_GetResult_Response>()
{
  return &::g1_interfaces::action::rosidl_typesupport_cpp::ExecutionMotion_GetResult_Response_message_type_support_handle;
}

#ifdef __cplusplus
extern "C"
{
#endif

ROSIDL_TYPESUPPORT_CPP_PUBLIC
const rosidl_message_type_support_t *
ROSIDL_TYPESUPPORT_INTERFACE__MESSAGE_SYMBOL_NAME(rosidl_typesupport_cpp, g1_interfaces, action, ExecutionMotion_GetResult_Response)() {
  return get_message_type_support_handle<g1_interfaces::action::ExecutionMotion_GetResult_Response>();
}

#ifdef __cplusplus
}
#endif
}  // namespace rosidl_typesupport_cpp

// already included above
// #include "cstddef"
// already included above
// #include "rosidl_runtime_c/service_type_support_struct.h"
// already included above
// #include "g1_interfaces/action/detail/execution_motion__struct.hpp"
// already included above
// #include "rosidl_typesupport_cpp/identifier.hpp"
// already included above
// #include "rosidl_typesupport_cpp/service_type_support.hpp"
// already included above
// #include "rosidl_typesupport_c/type_support_map.h"
// already included above
// #include "rosidl_typesupport_cpp/service_type_support_dispatch.hpp"
// already included above
// #include "rosidl_typesupport_cpp/visibility_control.h"
// already included above
// #include "rosidl_typesupport_interface/macros.h"

namespace g1_interfaces
{

namespace action
{

namespace rosidl_typesupport_cpp
{

typedef struct _ExecutionMotion_GetResult_type_support_ids_t
{
  const char * typesupport_identifier[2];
} _ExecutionMotion_GetResult_type_support_ids_t;

static const _ExecutionMotion_GetResult_type_support_ids_t _ExecutionMotion_GetResult_service_typesupport_ids = {
  {
    "rosidl_typesupport_fastrtps_cpp",  // ::rosidl_typesupport_fastrtps_cpp::typesupport_identifier,
    "rosidl_typesupport_introspection_cpp",  // ::rosidl_typesupport_introspection_cpp::typesupport_identifier,
  }
};

typedef struct _ExecutionMotion_GetResult_type_support_symbol_names_t
{
  const char * symbol_name[2];
} _ExecutionMotion_GetResult_type_support_symbol_names_t;

#define STRINGIFY_(s) #s
#define STRINGIFY(s) STRINGIFY_(s)

static const _ExecutionMotion_GetResult_type_support_symbol_names_t _ExecutionMotion_GetResult_service_typesupport_symbol_names = {
  {
    STRINGIFY(ROSIDL_TYPESUPPORT_INTERFACE__SERVICE_SYMBOL_NAME(rosidl_typesupport_fastrtps_cpp, g1_interfaces, action, ExecutionMotion_GetResult)),
    STRINGIFY(ROSIDL_TYPESUPPORT_INTERFACE__SERVICE_SYMBOL_NAME(rosidl_typesupport_introspection_cpp, g1_interfaces, action, ExecutionMotion_GetResult)),
  }
};

typedef struct _ExecutionMotion_GetResult_type_support_data_t
{
  void * data[2];
} _ExecutionMotion_GetResult_type_support_data_t;

static _ExecutionMotion_GetResult_type_support_data_t _ExecutionMotion_GetResult_service_typesupport_data = {
  {
    0,  // will store the shared library later
    0,  // will store the shared library later
  }
};

static const type_support_map_t _ExecutionMotion_GetResult_service_typesupport_map = {
  2,
  "g1_interfaces",
  &_ExecutionMotion_GetResult_service_typesupport_ids.typesupport_identifier[0],
  &_ExecutionMotion_GetResult_service_typesupport_symbol_names.symbol_name[0],
  &_ExecutionMotion_GetResult_service_typesupport_data.data[0],
};

static const rosidl_service_type_support_t ExecutionMotion_GetResult_service_type_support_handle = {
  ::rosidl_typesupport_cpp::typesupport_identifier,
  reinterpret_cast<const type_support_map_t *>(&_ExecutionMotion_GetResult_service_typesupport_map),
  ::rosidl_typesupport_cpp::get_service_typesupport_handle_function,
};

}  // namespace rosidl_typesupport_cpp

}  // namespace action

}  // namespace g1_interfaces

namespace rosidl_typesupport_cpp
{

template<>
ROSIDL_TYPESUPPORT_CPP_PUBLIC
const rosidl_service_type_support_t *
get_service_type_support_handle<g1_interfaces::action::ExecutionMotion_GetResult>()
{
  return &::g1_interfaces::action::rosidl_typesupport_cpp::ExecutionMotion_GetResult_service_type_support_handle;
}

}  // namespace rosidl_typesupport_cpp

#ifdef __cplusplus
extern "C"
{
#endif

ROSIDL_TYPESUPPORT_CPP_PUBLIC
const rosidl_service_type_support_t *
ROSIDL_TYPESUPPORT_INTERFACE__SERVICE_SYMBOL_NAME(rosidl_typesupport_cpp, g1_interfaces, action, ExecutionMotion_GetResult)() {
  return ::rosidl_typesupport_cpp::get_service_type_support_handle<g1_interfaces::action::ExecutionMotion_GetResult>();
}

#ifdef __cplusplus
}
#endif

// already included above
// #include "cstddef"
// already included above
// #include "rosidl_runtime_c/message_type_support_struct.h"
// already included above
// #include "g1_interfaces/action/detail/execution_motion__struct.hpp"
// already included above
// #include "rosidl_typesupport_cpp/identifier.hpp"
// already included above
// #include "rosidl_typesupport_cpp/message_type_support.hpp"
// already included above
// #include "rosidl_typesupport_c/type_support_map.h"
// already included above
// #include "rosidl_typesupport_cpp/message_type_support_dispatch.hpp"
// already included above
// #include "rosidl_typesupport_cpp/visibility_control.h"
// already included above
// #include "rosidl_typesupport_interface/macros.h"

namespace g1_interfaces
{

namespace action
{

namespace rosidl_typesupport_cpp
{

typedef struct _ExecutionMotion_FeedbackMessage_type_support_ids_t
{
  const char * typesupport_identifier[2];
} _ExecutionMotion_FeedbackMessage_type_support_ids_t;

static const _ExecutionMotion_FeedbackMessage_type_support_ids_t _ExecutionMotion_FeedbackMessage_message_typesupport_ids = {
  {
    "rosidl_typesupport_fastrtps_cpp",  // ::rosidl_typesupport_fastrtps_cpp::typesupport_identifier,
    "rosidl_typesupport_introspection_cpp",  // ::rosidl_typesupport_introspection_cpp::typesupport_identifier,
  }
};

typedef struct _ExecutionMotion_FeedbackMessage_type_support_symbol_names_t
{
  const char * symbol_name[2];
} _ExecutionMotion_FeedbackMessage_type_support_symbol_names_t;

#define STRINGIFY_(s) #s
#define STRINGIFY(s) STRINGIFY_(s)

static const _ExecutionMotion_FeedbackMessage_type_support_symbol_names_t _ExecutionMotion_FeedbackMessage_message_typesupport_symbol_names = {
  {
    STRINGIFY(ROSIDL_TYPESUPPORT_INTERFACE__MESSAGE_SYMBOL_NAME(rosidl_typesupport_fastrtps_cpp, g1_interfaces, action, ExecutionMotion_FeedbackMessage)),
    STRINGIFY(ROSIDL_TYPESUPPORT_INTERFACE__MESSAGE_SYMBOL_NAME(rosidl_typesupport_introspection_cpp, g1_interfaces, action, ExecutionMotion_FeedbackMessage)),
  }
};

typedef struct _ExecutionMotion_FeedbackMessage_type_support_data_t
{
  void * data[2];
} _ExecutionMotion_FeedbackMessage_type_support_data_t;

static _ExecutionMotion_FeedbackMessage_type_support_data_t _ExecutionMotion_FeedbackMessage_message_typesupport_data = {
  {
    0,  // will store the shared library later
    0,  // will store the shared library later
  }
};

static const type_support_map_t _ExecutionMotion_FeedbackMessage_message_typesupport_map = {
  2,
  "g1_interfaces",
  &_ExecutionMotion_FeedbackMessage_message_typesupport_ids.typesupport_identifier[0],
  &_ExecutionMotion_FeedbackMessage_message_typesupport_symbol_names.symbol_name[0],
  &_ExecutionMotion_FeedbackMessage_message_typesupport_data.data[0],
};

static const rosidl_message_type_support_t ExecutionMotion_FeedbackMessage_message_type_support_handle = {
  ::rosidl_typesupport_cpp::typesupport_identifier,
  reinterpret_cast<const type_support_map_t *>(&_ExecutionMotion_FeedbackMessage_message_typesupport_map),
  ::rosidl_typesupport_cpp::get_message_typesupport_handle_function,
};

}  // namespace rosidl_typesupport_cpp

}  // namespace action

}  // namespace g1_interfaces

namespace rosidl_typesupport_cpp
{

template<>
ROSIDL_TYPESUPPORT_CPP_PUBLIC
const rosidl_message_type_support_t *
get_message_type_support_handle<g1_interfaces::action::ExecutionMotion_FeedbackMessage>()
{
  return &::g1_interfaces::action::rosidl_typesupport_cpp::ExecutionMotion_FeedbackMessage_message_type_support_handle;
}

#ifdef __cplusplus
extern "C"
{
#endif

ROSIDL_TYPESUPPORT_CPP_PUBLIC
const rosidl_message_type_support_t *
ROSIDL_TYPESUPPORT_INTERFACE__MESSAGE_SYMBOL_NAME(rosidl_typesupport_cpp, g1_interfaces, action, ExecutionMotion_FeedbackMessage)() {
  return get_message_type_support_handle<g1_interfaces::action::ExecutionMotion_FeedbackMessage>();
}

#ifdef __cplusplus
}
#endif
}  // namespace rosidl_typesupport_cpp

#include "action_msgs/msg/goal_status_array.hpp"
#include "action_msgs/srv/cancel_goal.hpp"
// already included above
// #include "g1_interfaces/action/detail/execution_motion__struct.hpp"
// already included above
// #include "rosidl_typesupport_cpp/visibility_control.h"
#include "rosidl_runtime_c/action_type_support_struct.h"
#include "rosidl_typesupport_cpp/action_type_support.hpp"
// already included above
// #include "rosidl_typesupport_cpp/message_type_support.hpp"
// already included above
// #include "rosidl_typesupport_cpp/service_type_support.hpp"

namespace g1_interfaces
{

namespace action
{

namespace rosidl_typesupport_cpp
{

static rosidl_action_type_support_t ExecutionMotion_action_type_support_handle = {
  NULL, NULL, NULL, NULL, NULL};

}  // namespace rosidl_typesupport_cpp

}  // namespace action

}  // namespace g1_interfaces

namespace rosidl_typesupport_cpp
{

template<>
ROSIDL_TYPESUPPORT_CPP_PUBLIC
const rosidl_action_type_support_t *
get_action_type_support_handle<g1_interfaces::action::ExecutionMotion>()
{
  using ::g1_interfaces::action::rosidl_typesupport_cpp::ExecutionMotion_action_type_support_handle;
  // Thread-safe by always writing the same values to the static struct
  ExecutionMotion_action_type_support_handle.goal_service_type_support = get_service_type_support_handle<::g1_interfaces::action::ExecutionMotion::Impl::SendGoalService>();
  ExecutionMotion_action_type_support_handle.result_service_type_support = get_service_type_support_handle<::g1_interfaces::action::ExecutionMotion::Impl::GetResultService>();
  ExecutionMotion_action_type_support_handle.cancel_service_type_support = get_service_type_support_handle<::g1_interfaces::action::ExecutionMotion::Impl::CancelGoalService>();
  ExecutionMotion_action_type_support_handle.feedback_message_type_support = get_message_type_support_handle<::g1_interfaces::action::ExecutionMotion::Impl::FeedbackMessage>();
  ExecutionMotion_action_type_support_handle.status_message_type_support = get_message_type_support_handle<::g1_interfaces::action::ExecutionMotion::Impl::GoalStatusMessage>();
  return &ExecutionMotion_action_type_support_handle;
}

}  // namespace rosidl_typesupport_cpp

#ifdef __cplusplus
extern "C"
{
#endif

ROSIDL_TYPESUPPORT_CPP_PUBLIC
const rosidl_action_type_support_t *
ROSIDL_TYPESUPPORT_INTERFACE__ACTION_SYMBOL_NAME(rosidl_typesupport_cpp, g1_interfaces, action, ExecutionMotion)() {
  return ::rosidl_typesupport_cpp::get_action_type_support_handle<g1_interfaces::action::ExecutionMotion>();
}

#ifdef __cplusplus
}
#endif
