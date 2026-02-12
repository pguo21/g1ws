// generated from rosidl_typesupport_cpp/resource/idl__type_support.cpp.em
// with input from g1_interfaces:action/RightArm.idl
// generated code does not contain a copyright notice

#include "cstddef"
#include "rosidl_runtime_c/message_type_support_struct.h"
#include "g1_interfaces/action/detail/right_arm__struct.hpp"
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

typedef struct _RightArm_Goal_type_support_ids_t
{
  const char * typesupport_identifier[2];
} _RightArm_Goal_type_support_ids_t;

static const _RightArm_Goal_type_support_ids_t _RightArm_Goal_message_typesupport_ids = {
  {
    "rosidl_typesupport_fastrtps_cpp",  // ::rosidl_typesupport_fastrtps_cpp::typesupport_identifier,
    "rosidl_typesupport_introspection_cpp",  // ::rosidl_typesupport_introspection_cpp::typesupport_identifier,
  }
};

typedef struct _RightArm_Goal_type_support_symbol_names_t
{
  const char * symbol_name[2];
} _RightArm_Goal_type_support_symbol_names_t;

#define STRINGIFY_(s) #s
#define STRINGIFY(s) STRINGIFY_(s)

static const _RightArm_Goal_type_support_symbol_names_t _RightArm_Goal_message_typesupport_symbol_names = {
  {
    STRINGIFY(ROSIDL_TYPESUPPORT_INTERFACE__MESSAGE_SYMBOL_NAME(rosidl_typesupport_fastrtps_cpp, g1_interfaces, action, RightArm_Goal)),
    STRINGIFY(ROSIDL_TYPESUPPORT_INTERFACE__MESSAGE_SYMBOL_NAME(rosidl_typesupport_introspection_cpp, g1_interfaces, action, RightArm_Goal)),
  }
};

typedef struct _RightArm_Goal_type_support_data_t
{
  void * data[2];
} _RightArm_Goal_type_support_data_t;

static _RightArm_Goal_type_support_data_t _RightArm_Goal_message_typesupport_data = {
  {
    0,  // will store the shared library later
    0,  // will store the shared library later
  }
};

static const type_support_map_t _RightArm_Goal_message_typesupport_map = {
  2,
  "g1_interfaces",
  &_RightArm_Goal_message_typesupport_ids.typesupport_identifier[0],
  &_RightArm_Goal_message_typesupport_symbol_names.symbol_name[0],
  &_RightArm_Goal_message_typesupport_data.data[0],
};

static const rosidl_message_type_support_t RightArm_Goal_message_type_support_handle = {
  ::rosidl_typesupport_cpp::typesupport_identifier,
  reinterpret_cast<const type_support_map_t *>(&_RightArm_Goal_message_typesupport_map),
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
get_message_type_support_handle<g1_interfaces::action::RightArm_Goal>()
{
  return &::g1_interfaces::action::rosidl_typesupport_cpp::RightArm_Goal_message_type_support_handle;
}

#ifdef __cplusplus
extern "C"
{
#endif

ROSIDL_TYPESUPPORT_CPP_PUBLIC
const rosidl_message_type_support_t *
ROSIDL_TYPESUPPORT_INTERFACE__MESSAGE_SYMBOL_NAME(rosidl_typesupport_cpp, g1_interfaces, action, RightArm_Goal)() {
  return get_message_type_support_handle<g1_interfaces::action::RightArm_Goal>();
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
// #include "g1_interfaces/action/detail/right_arm__struct.hpp"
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

typedef struct _RightArm_Result_type_support_ids_t
{
  const char * typesupport_identifier[2];
} _RightArm_Result_type_support_ids_t;

static const _RightArm_Result_type_support_ids_t _RightArm_Result_message_typesupport_ids = {
  {
    "rosidl_typesupport_fastrtps_cpp",  // ::rosidl_typesupport_fastrtps_cpp::typesupport_identifier,
    "rosidl_typesupport_introspection_cpp",  // ::rosidl_typesupport_introspection_cpp::typesupport_identifier,
  }
};

typedef struct _RightArm_Result_type_support_symbol_names_t
{
  const char * symbol_name[2];
} _RightArm_Result_type_support_symbol_names_t;

#define STRINGIFY_(s) #s
#define STRINGIFY(s) STRINGIFY_(s)

static const _RightArm_Result_type_support_symbol_names_t _RightArm_Result_message_typesupport_symbol_names = {
  {
    STRINGIFY(ROSIDL_TYPESUPPORT_INTERFACE__MESSAGE_SYMBOL_NAME(rosidl_typesupport_fastrtps_cpp, g1_interfaces, action, RightArm_Result)),
    STRINGIFY(ROSIDL_TYPESUPPORT_INTERFACE__MESSAGE_SYMBOL_NAME(rosidl_typesupport_introspection_cpp, g1_interfaces, action, RightArm_Result)),
  }
};

typedef struct _RightArm_Result_type_support_data_t
{
  void * data[2];
} _RightArm_Result_type_support_data_t;

static _RightArm_Result_type_support_data_t _RightArm_Result_message_typesupport_data = {
  {
    0,  // will store the shared library later
    0,  // will store the shared library later
  }
};

static const type_support_map_t _RightArm_Result_message_typesupport_map = {
  2,
  "g1_interfaces",
  &_RightArm_Result_message_typesupport_ids.typesupport_identifier[0],
  &_RightArm_Result_message_typesupport_symbol_names.symbol_name[0],
  &_RightArm_Result_message_typesupport_data.data[0],
};

static const rosidl_message_type_support_t RightArm_Result_message_type_support_handle = {
  ::rosidl_typesupport_cpp::typesupport_identifier,
  reinterpret_cast<const type_support_map_t *>(&_RightArm_Result_message_typesupport_map),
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
get_message_type_support_handle<g1_interfaces::action::RightArm_Result>()
{
  return &::g1_interfaces::action::rosidl_typesupport_cpp::RightArm_Result_message_type_support_handle;
}

#ifdef __cplusplus
extern "C"
{
#endif

ROSIDL_TYPESUPPORT_CPP_PUBLIC
const rosidl_message_type_support_t *
ROSIDL_TYPESUPPORT_INTERFACE__MESSAGE_SYMBOL_NAME(rosidl_typesupport_cpp, g1_interfaces, action, RightArm_Result)() {
  return get_message_type_support_handle<g1_interfaces::action::RightArm_Result>();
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
// #include "g1_interfaces/action/detail/right_arm__struct.hpp"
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

typedef struct _RightArm_Feedback_type_support_ids_t
{
  const char * typesupport_identifier[2];
} _RightArm_Feedback_type_support_ids_t;

static const _RightArm_Feedback_type_support_ids_t _RightArm_Feedback_message_typesupport_ids = {
  {
    "rosidl_typesupport_fastrtps_cpp",  // ::rosidl_typesupport_fastrtps_cpp::typesupport_identifier,
    "rosidl_typesupport_introspection_cpp",  // ::rosidl_typesupport_introspection_cpp::typesupport_identifier,
  }
};

typedef struct _RightArm_Feedback_type_support_symbol_names_t
{
  const char * symbol_name[2];
} _RightArm_Feedback_type_support_symbol_names_t;

#define STRINGIFY_(s) #s
#define STRINGIFY(s) STRINGIFY_(s)

static const _RightArm_Feedback_type_support_symbol_names_t _RightArm_Feedback_message_typesupport_symbol_names = {
  {
    STRINGIFY(ROSIDL_TYPESUPPORT_INTERFACE__MESSAGE_SYMBOL_NAME(rosidl_typesupport_fastrtps_cpp, g1_interfaces, action, RightArm_Feedback)),
    STRINGIFY(ROSIDL_TYPESUPPORT_INTERFACE__MESSAGE_SYMBOL_NAME(rosidl_typesupport_introspection_cpp, g1_interfaces, action, RightArm_Feedback)),
  }
};

typedef struct _RightArm_Feedback_type_support_data_t
{
  void * data[2];
} _RightArm_Feedback_type_support_data_t;

static _RightArm_Feedback_type_support_data_t _RightArm_Feedback_message_typesupport_data = {
  {
    0,  // will store the shared library later
    0,  // will store the shared library later
  }
};

static const type_support_map_t _RightArm_Feedback_message_typesupport_map = {
  2,
  "g1_interfaces",
  &_RightArm_Feedback_message_typesupport_ids.typesupport_identifier[0],
  &_RightArm_Feedback_message_typesupport_symbol_names.symbol_name[0],
  &_RightArm_Feedback_message_typesupport_data.data[0],
};

static const rosidl_message_type_support_t RightArm_Feedback_message_type_support_handle = {
  ::rosidl_typesupport_cpp::typesupport_identifier,
  reinterpret_cast<const type_support_map_t *>(&_RightArm_Feedback_message_typesupport_map),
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
get_message_type_support_handle<g1_interfaces::action::RightArm_Feedback>()
{
  return &::g1_interfaces::action::rosidl_typesupport_cpp::RightArm_Feedback_message_type_support_handle;
}

#ifdef __cplusplus
extern "C"
{
#endif

ROSIDL_TYPESUPPORT_CPP_PUBLIC
const rosidl_message_type_support_t *
ROSIDL_TYPESUPPORT_INTERFACE__MESSAGE_SYMBOL_NAME(rosidl_typesupport_cpp, g1_interfaces, action, RightArm_Feedback)() {
  return get_message_type_support_handle<g1_interfaces::action::RightArm_Feedback>();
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
// #include "g1_interfaces/action/detail/right_arm__struct.hpp"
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

typedef struct _RightArm_SendGoal_Request_type_support_ids_t
{
  const char * typesupport_identifier[2];
} _RightArm_SendGoal_Request_type_support_ids_t;

static const _RightArm_SendGoal_Request_type_support_ids_t _RightArm_SendGoal_Request_message_typesupport_ids = {
  {
    "rosidl_typesupport_fastrtps_cpp",  // ::rosidl_typesupport_fastrtps_cpp::typesupport_identifier,
    "rosidl_typesupport_introspection_cpp",  // ::rosidl_typesupport_introspection_cpp::typesupport_identifier,
  }
};

typedef struct _RightArm_SendGoal_Request_type_support_symbol_names_t
{
  const char * symbol_name[2];
} _RightArm_SendGoal_Request_type_support_symbol_names_t;

#define STRINGIFY_(s) #s
#define STRINGIFY(s) STRINGIFY_(s)

static const _RightArm_SendGoal_Request_type_support_symbol_names_t _RightArm_SendGoal_Request_message_typesupport_symbol_names = {
  {
    STRINGIFY(ROSIDL_TYPESUPPORT_INTERFACE__MESSAGE_SYMBOL_NAME(rosidl_typesupport_fastrtps_cpp, g1_interfaces, action, RightArm_SendGoal_Request)),
    STRINGIFY(ROSIDL_TYPESUPPORT_INTERFACE__MESSAGE_SYMBOL_NAME(rosidl_typesupport_introspection_cpp, g1_interfaces, action, RightArm_SendGoal_Request)),
  }
};

typedef struct _RightArm_SendGoal_Request_type_support_data_t
{
  void * data[2];
} _RightArm_SendGoal_Request_type_support_data_t;

static _RightArm_SendGoal_Request_type_support_data_t _RightArm_SendGoal_Request_message_typesupport_data = {
  {
    0,  // will store the shared library later
    0,  // will store the shared library later
  }
};

static const type_support_map_t _RightArm_SendGoal_Request_message_typesupport_map = {
  2,
  "g1_interfaces",
  &_RightArm_SendGoal_Request_message_typesupport_ids.typesupport_identifier[0],
  &_RightArm_SendGoal_Request_message_typesupport_symbol_names.symbol_name[0],
  &_RightArm_SendGoal_Request_message_typesupport_data.data[0],
};

static const rosidl_message_type_support_t RightArm_SendGoal_Request_message_type_support_handle = {
  ::rosidl_typesupport_cpp::typesupport_identifier,
  reinterpret_cast<const type_support_map_t *>(&_RightArm_SendGoal_Request_message_typesupport_map),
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
get_message_type_support_handle<g1_interfaces::action::RightArm_SendGoal_Request>()
{
  return &::g1_interfaces::action::rosidl_typesupport_cpp::RightArm_SendGoal_Request_message_type_support_handle;
}

#ifdef __cplusplus
extern "C"
{
#endif

ROSIDL_TYPESUPPORT_CPP_PUBLIC
const rosidl_message_type_support_t *
ROSIDL_TYPESUPPORT_INTERFACE__MESSAGE_SYMBOL_NAME(rosidl_typesupport_cpp, g1_interfaces, action, RightArm_SendGoal_Request)() {
  return get_message_type_support_handle<g1_interfaces::action::RightArm_SendGoal_Request>();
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
// #include "g1_interfaces/action/detail/right_arm__struct.hpp"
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

typedef struct _RightArm_SendGoal_Response_type_support_ids_t
{
  const char * typesupport_identifier[2];
} _RightArm_SendGoal_Response_type_support_ids_t;

static const _RightArm_SendGoal_Response_type_support_ids_t _RightArm_SendGoal_Response_message_typesupport_ids = {
  {
    "rosidl_typesupport_fastrtps_cpp",  // ::rosidl_typesupport_fastrtps_cpp::typesupport_identifier,
    "rosidl_typesupport_introspection_cpp",  // ::rosidl_typesupport_introspection_cpp::typesupport_identifier,
  }
};

typedef struct _RightArm_SendGoal_Response_type_support_symbol_names_t
{
  const char * symbol_name[2];
} _RightArm_SendGoal_Response_type_support_symbol_names_t;

#define STRINGIFY_(s) #s
#define STRINGIFY(s) STRINGIFY_(s)

static const _RightArm_SendGoal_Response_type_support_symbol_names_t _RightArm_SendGoal_Response_message_typesupport_symbol_names = {
  {
    STRINGIFY(ROSIDL_TYPESUPPORT_INTERFACE__MESSAGE_SYMBOL_NAME(rosidl_typesupport_fastrtps_cpp, g1_interfaces, action, RightArm_SendGoal_Response)),
    STRINGIFY(ROSIDL_TYPESUPPORT_INTERFACE__MESSAGE_SYMBOL_NAME(rosidl_typesupport_introspection_cpp, g1_interfaces, action, RightArm_SendGoal_Response)),
  }
};

typedef struct _RightArm_SendGoal_Response_type_support_data_t
{
  void * data[2];
} _RightArm_SendGoal_Response_type_support_data_t;

static _RightArm_SendGoal_Response_type_support_data_t _RightArm_SendGoal_Response_message_typesupport_data = {
  {
    0,  // will store the shared library later
    0,  // will store the shared library later
  }
};

static const type_support_map_t _RightArm_SendGoal_Response_message_typesupport_map = {
  2,
  "g1_interfaces",
  &_RightArm_SendGoal_Response_message_typesupport_ids.typesupport_identifier[0],
  &_RightArm_SendGoal_Response_message_typesupport_symbol_names.symbol_name[0],
  &_RightArm_SendGoal_Response_message_typesupport_data.data[0],
};

static const rosidl_message_type_support_t RightArm_SendGoal_Response_message_type_support_handle = {
  ::rosidl_typesupport_cpp::typesupport_identifier,
  reinterpret_cast<const type_support_map_t *>(&_RightArm_SendGoal_Response_message_typesupport_map),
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
get_message_type_support_handle<g1_interfaces::action::RightArm_SendGoal_Response>()
{
  return &::g1_interfaces::action::rosidl_typesupport_cpp::RightArm_SendGoal_Response_message_type_support_handle;
}

#ifdef __cplusplus
extern "C"
{
#endif

ROSIDL_TYPESUPPORT_CPP_PUBLIC
const rosidl_message_type_support_t *
ROSIDL_TYPESUPPORT_INTERFACE__MESSAGE_SYMBOL_NAME(rosidl_typesupport_cpp, g1_interfaces, action, RightArm_SendGoal_Response)() {
  return get_message_type_support_handle<g1_interfaces::action::RightArm_SendGoal_Response>();
}

#ifdef __cplusplus
}
#endif
}  // namespace rosidl_typesupport_cpp

// already included above
// #include "cstddef"
#include "rosidl_runtime_c/service_type_support_struct.h"
// already included above
// #include "g1_interfaces/action/detail/right_arm__struct.hpp"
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

typedef struct _RightArm_SendGoal_type_support_ids_t
{
  const char * typesupport_identifier[2];
} _RightArm_SendGoal_type_support_ids_t;

static const _RightArm_SendGoal_type_support_ids_t _RightArm_SendGoal_service_typesupport_ids = {
  {
    "rosidl_typesupport_fastrtps_cpp",  // ::rosidl_typesupport_fastrtps_cpp::typesupport_identifier,
    "rosidl_typesupport_introspection_cpp",  // ::rosidl_typesupport_introspection_cpp::typesupport_identifier,
  }
};

typedef struct _RightArm_SendGoal_type_support_symbol_names_t
{
  const char * symbol_name[2];
} _RightArm_SendGoal_type_support_symbol_names_t;

#define STRINGIFY_(s) #s
#define STRINGIFY(s) STRINGIFY_(s)

static const _RightArm_SendGoal_type_support_symbol_names_t _RightArm_SendGoal_service_typesupport_symbol_names = {
  {
    STRINGIFY(ROSIDL_TYPESUPPORT_INTERFACE__SERVICE_SYMBOL_NAME(rosidl_typesupport_fastrtps_cpp, g1_interfaces, action, RightArm_SendGoal)),
    STRINGIFY(ROSIDL_TYPESUPPORT_INTERFACE__SERVICE_SYMBOL_NAME(rosidl_typesupport_introspection_cpp, g1_interfaces, action, RightArm_SendGoal)),
  }
};

typedef struct _RightArm_SendGoal_type_support_data_t
{
  void * data[2];
} _RightArm_SendGoal_type_support_data_t;

static _RightArm_SendGoal_type_support_data_t _RightArm_SendGoal_service_typesupport_data = {
  {
    0,  // will store the shared library later
    0,  // will store the shared library later
  }
};

static const type_support_map_t _RightArm_SendGoal_service_typesupport_map = {
  2,
  "g1_interfaces",
  &_RightArm_SendGoal_service_typesupport_ids.typesupport_identifier[0],
  &_RightArm_SendGoal_service_typesupport_symbol_names.symbol_name[0],
  &_RightArm_SendGoal_service_typesupport_data.data[0],
};

static const rosidl_service_type_support_t RightArm_SendGoal_service_type_support_handle = {
  ::rosidl_typesupport_cpp::typesupport_identifier,
  reinterpret_cast<const type_support_map_t *>(&_RightArm_SendGoal_service_typesupport_map),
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
get_service_type_support_handle<g1_interfaces::action::RightArm_SendGoal>()
{
  return &::g1_interfaces::action::rosidl_typesupport_cpp::RightArm_SendGoal_service_type_support_handle;
}

}  // namespace rosidl_typesupport_cpp

#ifdef __cplusplus
extern "C"
{
#endif

ROSIDL_TYPESUPPORT_CPP_PUBLIC
const rosidl_service_type_support_t *
ROSIDL_TYPESUPPORT_INTERFACE__SERVICE_SYMBOL_NAME(rosidl_typesupport_cpp, g1_interfaces, action, RightArm_SendGoal)() {
  return ::rosidl_typesupport_cpp::get_service_type_support_handle<g1_interfaces::action::RightArm_SendGoal>();
}

#ifdef __cplusplus
}
#endif

// already included above
// #include "cstddef"
// already included above
// #include "rosidl_runtime_c/message_type_support_struct.h"
// already included above
// #include "g1_interfaces/action/detail/right_arm__struct.hpp"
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

typedef struct _RightArm_GetResult_Request_type_support_ids_t
{
  const char * typesupport_identifier[2];
} _RightArm_GetResult_Request_type_support_ids_t;

static const _RightArm_GetResult_Request_type_support_ids_t _RightArm_GetResult_Request_message_typesupport_ids = {
  {
    "rosidl_typesupport_fastrtps_cpp",  // ::rosidl_typesupport_fastrtps_cpp::typesupport_identifier,
    "rosidl_typesupport_introspection_cpp",  // ::rosidl_typesupport_introspection_cpp::typesupport_identifier,
  }
};

typedef struct _RightArm_GetResult_Request_type_support_symbol_names_t
{
  const char * symbol_name[2];
} _RightArm_GetResult_Request_type_support_symbol_names_t;

#define STRINGIFY_(s) #s
#define STRINGIFY(s) STRINGIFY_(s)

static const _RightArm_GetResult_Request_type_support_symbol_names_t _RightArm_GetResult_Request_message_typesupport_symbol_names = {
  {
    STRINGIFY(ROSIDL_TYPESUPPORT_INTERFACE__MESSAGE_SYMBOL_NAME(rosidl_typesupport_fastrtps_cpp, g1_interfaces, action, RightArm_GetResult_Request)),
    STRINGIFY(ROSIDL_TYPESUPPORT_INTERFACE__MESSAGE_SYMBOL_NAME(rosidl_typesupport_introspection_cpp, g1_interfaces, action, RightArm_GetResult_Request)),
  }
};

typedef struct _RightArm_GetResult_Request_type_support_data_t
{
  void * data[2];
} _RightArm_GetResult_Request_type_support_data_t;

static _RightArm_GetResult_Request_type_support_data_t _RightArm_GetResult_Request_message_typesupport_data = {
  {
    0,  // will store the shared library later
    0,  // will store the shared library later
  }
};

static const type_support_map_t _RightArm_GetResult_Request_message_typesupport_map = {
  2,
  "g1_interfaces",
  &_RightArm_GetResult_Request_message_typesupport_ids.typesupport_identifier[0],
  &_RightArm_GetResult_Request_message_typesupport_symbol_names.symbol_name[0],
  &_RightArm_GetResult_Request_message_typesupport_data.data[0],
};

static const rosidl_message_type_support_t RightArm_GetResult_Request_message_type_support_handle = {
  ::rosidl_typesupport_cpp::typesupport_identifier,
  reinterpret_cast<const type_support_map_t *>(&_RightArm_GetResult_Request_message_typesupport_map),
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
get_message_type_support_handle<g1_interfaces::action::RightArm_GetResult_Request>()
{
  return &::g1_interfaces::action::rosidl_typesupport_cpp::RightArm_GetResult_Request_message_type_support_handle;
}

#ifdef __cplusplus
extern "C"
{
#endif

ROSIDL_TYPESUPPORT_CPP_PUBLIC
const rosidl_message_type_support_t *
ROSIDL_TYPESUPPORT_INTERFACE__MESSAGE_SYMBOL_NAME(rosidl_typesupport_cpp, g1_interfaces, action, RightArm_GetResult_Request)() {
  return get_message_type_support_handle<g1_interfaces::action::RightArm_GetResult_Request>();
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
// #include "g1_interfaces/action/detail/right_arm__struct.hpp"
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

typedef struct _RightArm_GetResult_Response_type_support_ids_t
{
  const char * typesupport_identifier[2];
} _RightArm_GetResult_Response_type_support_ids_t;

static const _RightArm_GetResult_Response_type_support_ids_t _RightArm_GetResult_Response_message_typesupport_ids = {
  {
    "rosidl_typesupport_fastrtps_cpp",  // ::rosidl_typesupport_fastrtps_cpp::typesupport_identifier,
    "rosidl_typesupport_introspection_cpp",  // ::rosidl_typesupport_introspection_cpp::typesupport_identifier,
  }
};

typedef struct _RightArm_GetResult_Response_type_support_symbol_names_t
{
  const char * symbol_name[2];
} _RightArm_GetResult_Response_type_support_symbol_names_t;

#define STRINGIFY_(s) #s
#define STRINGIFY(s) STRINGIFY_(s)

static const _RightArm_GetResult_Response_type_support_symbol_names_t _RightArm_GetResult_Response_message_typesupport_symbol_names = {
  {
    STRINGIFY(ROSIDL_TYPESUPPORT_INTERFACE__MESSAGE_SYMBOL_NAME(rosidl_typesupport_fastrtps_cpp, g1_interfaces, action, RightArm_GetResult_Response)),
    STRINGIFY(ROSIDL_TYPESUPPORT_INTERFACE__MESSAGE_SYMBOL_NAME(rosidl_typesupport_introspection_cpp, g1_interfaces, action, RightArm_GetResult_Response)),
  }
};

typedef struct _RightArm_GetResult_Response_type_support_data_t
{
  void * data[2];
} _RightArm_GetResult_Response_type_support_data_t;

static _RightArm_GetResult_Response_type_support_data_t _RightArm_GetResult_Response_message_typesupport_data = {
  {
    0,  // will store the shared library later
    0,  // will store the shared library later
  }
};

static const type_support_map_t _RightArm_GetResult_Response_message_typesupport_map = {
  2,
  "g1_interfaces",
  &_RightArm_GetResult_Response_message_typesupport_ids.typesupport_identifier[0],
  &_RightArm_GetResult_Response_message_typesupport_symbol_names.symbol_name[0],
  &_RightArm_GetResult_Response_message_typesupport_data.data[0],
};

static const rosidl_message_type_support_t RightArm_GetResult_Response_message_type_support_handle = {
  ::rosidl_typesupport_cpp::typesupport_identifier,
  reinterpret_cast<const type_support_map_t *>(&_RightArm_GetResult_Response_message_typesupport_map),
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
get_message_type_support_handle<g1_interfaces::action::RightArm_GetResult_Response>()
{
  return &::g1_interfaces::action::rosidl_typesupport_cpp::RightArm_GetResult_Response_message_type_support_handle;
}

#ifdef __cplusplus
extern "C"
{
#endif

ROSIDL_TYPESUPPORT_CPP_PUBLIC
const rosidl_message_type_support_t *
ROSIDL_TYPESUPPORT_INTERFACE__MESSAGE_SYMBOL_NAME(rosidl_typesupport_cpp, g1_interfaces, action, RightArm_GetResult_Response)() {
  return get_message_type_support_handle<g1_interfaces::action::RightArm_GetResult_Response>();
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
// #include "g1_interfaces/action/detail/right_arm__struct.hpp"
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

typedef struct _RightArm_GetResult_type_support_ids_t
{
  const char * typesupport_identifier[2];
} _RightArm_GetResult_type_support_ids_t;

static const _RightArm_GetResult_type_support_ids_t _RightArm_GetResult_service_typesupport_ids = {
  {
    "rosidl_typesupport_fastrtps_cpp",  // ::rosidl_typesupport_fastrtps_cpp::typesupport_identifier,
    "rosidl_typesupport_introspection_cpp",  // ::rosidl_typesupport_introspection_cpp::typesupport_identifier,
  }
};

typedef struct _RightArm_GetResult_type_support_symbol_names_t
{
  const char * symbol_name[2];
} _RightArm_GetResult_type_support_symbol_names_t;

#define STRINGIFY_(s) #s
#define STRINGIFY(s) STRINGIFY_(s)

static const _RightArm_GetResult_type_support_symbol_names_t _RightArm_GetResult_service_typesupport_symbol_names = {
  {
    STRINGIFY(ROSIDL_TYPESUPPORT_INTERFACE__SERVICE_SYMBOL_NAME(rosidl_typesupport_fastrtps_cpp, g1_interfaces, action, RightArm_GetResult)),
    STRINGIFY(ROSIDL_TYPESUPPORT_INTERFACE__SERVICE_SYMBOL_NAME(rosidl_typesupport_introspection_cpp, g1_interfaces, action, RightArm_GetResult)),
  }
};

typedef struct _RightArm_GetResult_type_support_data_t
{
  void * data[2];
} _RightArm_GetResult_type_support_data_t;

static _RightArm_GetResult_type_support_data_t _RightArm_GetResult_service_typesupport_data = {
  {
    0,  // will store the shared library later
    0,  // will store the shared library later
  }
};

static const type_support_map_t _RightArm_GetResult_service_typesupport_map = {
  2,
  "g1_interfaces",
  &_RightArm_GetResult_service_typesupport_ids.typesupport_identifier[0],
  &_RightArm_GetResult_service_typesupport_symbol_names.symbol_name[0],
  &_RightArm_GetResult_service_typesupport_data.data[0],
};

static const rosidl_service_type_support_t RightArm_GetResult_service_type_support_handle = {
  ::rosidl_typesupport_cpp::typesupport_identifier,
  reinterpret_cast<const type_support_map_t *>(&_RightArm_GetResult_service_typesupport_map),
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
get_service_type_support_handle<g1_interfaces::action::RightArm_GetResult>()
{
  return &::g1_interfaces::action::rosidl_typesupport_cpp::RightArm_GetResult_service_type_support_handle;
}

}  // namespace rosidl_typesupport_cpp

#ifdef __cplusplus
extern "C"
{
#endif

ROSIDL_TYPESUPPORT_CPP_PUBLIC
const rosidl_service_type_support_t *
ROSIDL_TYPESUPPORT_INTERFACE__SERVICE_SYMBOL_NAME(rosidl_typesupport_cpp, g1_interfaces, action, RightArm_GetResult)() {
  return ::rosidl_typesupport_cpp::get_service_type_support_handle<g1_interfaces::action::RightArm_GetResult>();
}

#ifdef __cplusplus
}
#endif

// already included above
// #include "cstddef"
// already included above
// #include "rosidl_runtime_c/message_type_support_struct.h"
// already included above
// #include "g1_interfaces/action/detail/right_arm__struct.hpp"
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

typedef struct _RightArm_FeedbackMessage_type_support_ids_t
{
  const char * typesupport_identifier[2];
} _RightArm_FeedbackMessage_type_support_ids_t;

static const _RightArm_FeedbackMessage_type_support_ids_t _RightArm_FeedbackMessage_message_typesupport_ids = {
  {
    "rosidl_typesupport_fastrtps_cpp",  // ::rosidl_typesupport_fastrtps_cpp::typesupport_identifier,
    "rosidl_typesupport_introspection_cpp",  // ::rosidl_typesupport_introspection_cpp::typesupport_identifier,
  }
};

typedef struct _RightArm_FeedbackMessage_type_support_symbol_names_t
{
  const char * symbol_name[2];
} _RightArm_FeedbackMessage_type_support_symbol_names_t;

#define STRINGIFY_(s) #s
#define STRINGIFY(s) STRINGIFY_(s)

static const _RightArm_FeedbackMessage_type_support_symbol_names_t _RightArm_FeedbackMessage_message_typesupport_symbol_names = {
  {
    STRINGIFY(ROSIDL_TYPESUPPORT_INTERFACE__MESSAGE_SYMBOL_NAME(rosidl_typesupport_fastrtps_cpp, g1_interfaces, action, RightArm_FeedbackMessage)),
    STRINGIFY(ROSIDL_TYPESUPPORT_INTERFACE__MESSAGE_SYMBOL_NAME(rosidl_typesupport_introspection_cpp, g1_interfaces, action, RightArm_FeedbackMessage)),
  }
};

typedef struct _RightArm_FeedbackMessage_type_support_data_t
{
  void * data[2];
} _RightArm_FeedbackMessage_type_support_data_t;

static _RightArm_FeedbackMessage_type_support_data_t _RightArm_FeedbackMessage_message_typesupport_data = {
  {
    0,  // will store the shared library later
    0,  // will store the shared library later
  }
};

static const type_support_map_t _RightArm_FeedbackMessage_message_typesupport_map = {
  2,
  "g1_interfaces",
  &_RightArm_FeedbackMessage_message_typesupport_ids.typesupport_identifier[0],
  &_RightArm_FeedbackMessage_message_typesupport_symbol_names.symbol_name[0],
  &_RightArm_FeedbackMessage_message_typesupport_data.data[0],
};

static const rosidl_message_type_support_t RightArm_FeedbackMessage_message_type_support_handle = {
  ::rosidl_typesupport_cpp::typesupport_identifier,
  reinterpret_cast<const type_support_map_t *>(&_RightArm_FeedbackMessage_message_typesupport_map),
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
get_message_type_support_handle<g1_interfaces::action::RightArm_FeedbackMessage>()
{
  return &::g1_interfaces::action::rosidl_typesupport_cpp::RightArm_FeedbackMessage_message_type_support_handle;
}

#ifdef __cplusplus
extern "C"
{
#endif

ROSIDL_TYPESUPPORT_CPP_PUBLIC
const rosidl_message_type_support_t *
ROSIDL_TYPESUPPORT_INTERFACE__MESSAGE_SYMBOL_NAME(rosidl_typesupport_cpp, g1_interfaces, action, RightArm_FeedbackMessage)() {
  return get_message_type_support_handle<g1_interfaces::action::RightArm_FeedbackMessage>();
}

#ifdef __cplusplus
}
#endif
}  // namespace rosidl_typesupport_cpp

#include "action_msgs/msg/goal_status_array.hpp"
#include "action_msgs/srv/cancel_goal.hpp"
// already included above
// #include "g1_interfaces/action/detail/right_arm__struct.hpp"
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

static rosidl_action_type_support_t RightArm_action_type_support_handle = {
  NULL, NULL, NULL, NULL, NULL};

}  // namespace rosidl_typesupport_cpp

}  // namespace action

}  // namespace g1_interfaces

namespace rosidl_typesupport_cpp
{

template<>
ROSIDL_TYPESUPPORT_CPP_PUBLIC
const rosidl_action_type_support_t *
get_action_type_support_handle<g1_interfaces::action::RightArm>()
{
  using ::g1_interfaces::action::rosidl_typesupport_cpp::RightArm_action_type_support_handle;
  // Thread-safe by always writing the same values to the static struct
  RightArm_action_type_support_handle.goal_service_type_support = get_service_type_support_handle<::g1_interfaces::action::RightArm::Impl::SendGoalService>();
  RightArm_action_type_support_handle.result_service_type_support = get_service_type_support_handle<::g1_interfaces::action::RightArm::Impl::GetResultService>();
  RightArm_action_type_support_handle.cancel_service_type_support = get_service_type_support_handle<::g1_interfaces::action::RightArm::Impl::CancelGoalService>();
  RightArm_action_type_support_handle.feedback_message_type_support = get_message_type_support_handle<::g1_interfaces::action::RightArm::Impl::FeedbackMessage>();
  RightArm_action_type_support_handle.status_message_type_support = get_message_type_support_handle<::g1_interfaces::action::RightArm::Impl::GoalStatusMessage>();
  return &RightArm_action_type_support_handle;
}

}  // namespace rosidl_typesupport_cpp

#ifdef __cplusplus
extern "C"
{
#endif

ROSIDL_TYPESUPPORT_CPP_PUBLIC
const rosidl_action_type_support_t *
ROSIDL_TYPESUPPORT_INTERFACE__ACTION_SYMBOL_NAME(rosidl_typesupport_cpp, g1_interfaces, action, RightArm)() {
  return ::rosidl_typesupport_cpp::get_action_type_support_handle<g1_interfaces::action::RightArm>();
}

#ifdef __cplusplus
}
#endif
