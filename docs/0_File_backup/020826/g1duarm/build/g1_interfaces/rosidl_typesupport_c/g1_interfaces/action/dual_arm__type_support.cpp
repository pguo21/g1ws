// generated from rosidl_typesupport_c/resource/idl__type_support.cpp.em
// with input from g1_interfaces:action/DualArm.idl
// generated code does not contain a copyright notice

#include "cstddef"
#include "rosidl_runtime_c/message_type_support_struct.h"
#include "g1_interfaces/action/detail/dual_arm__struct.h"
#include "g1_interfaces/action/detail/dual_arm__type_support.h"
#include "rosidl_typesupport_c/identifier.h"
#include "rosidl_typesupport_c/message_type_support_dispatch.h"
#include "rosidl_typesupport_c/type_support_map.h"
#include "rosidl_typesupport_c/visibility_control.h"
#include "rosidl_typesupport_interface/macros.h"

namespace g1_interfaces
{

namespace action
{

namespace rosidl_typesupport_c
{

typedef struct _DualArm_Goal_type_support_ids_t
{
  const char * typesupport_identifier[2];
} _DualArm_Goal_type_support_ids_t;

static const _DualArm_Goal_type_support_ids_t _DualArm_Goal_message_typesupport_ids = {
  {
    "rosidl_typesupport_fastrtps_c",  // ::rosidl_typesupport_fastrtps_c::typesupport_identifier,
    "rosidl_typesupport_introspection_c",  // ::rosidl_typesupport_introspection_c::typesupport_identifier,
  }
};

typedef struct _DualArm_Goal_type_support_symbol_names_t
{
  const char * symbol_name[2];
} _DualArm_Goal_type_support_symbol_names_t;

#define STRINGIFY_(s) #s
#define STRINGIFY(s) STRINGIFY_(s)

static const _DualArm_Goal_type_support_symbol_names_t _DualArm_Goal_message_typesupport_symbol_names = {
  {
    STRINGIFY(ROSIDL_TYPESUPPORT_INTERFACE__MESSAGE_SYMBOL_NAME(rosidl_typesupport_fastrtps_c, g1_interfaces, action, DualArm_Goal)),
    STRINGIFY(ROSIDL_TYPESUPPORT_INTERFACE__MESSAGE_SYMBOL_NAME(rosidl_typesupport_introspection_c, g1_interfaces, action, DualArm_Goal)),
  }
};

typedef struct _DualArm_Goal_type_support_data_t
{
  void * data[2];
} _DualArm_Goal_type_support_data_t;

static _DualArm_Goal_type_support_data_t _DualArm_Goal_message_typesupport_data = {
  {
    0,  // will store the shared library later
    0,  // will store the shared library later
  }
};

static const type_support_map_t _DualArm_Goal_message_typesupport_map = {
  2,
  "g1_interfaces",
  &_DualArm_Goal_message_typesupport_ids.typesupport_identifier[0],
  &_DualArm_Goal_message_typesupport_symbol_names.symbol_name[0],
  &_DualArm_Goal_message_typesupport_data.data[0],
};

static const rosidl_message_type_support_t DualArm_Goal_message_type_support_handle = {
  rosidl_typesupport_c__typesupport_identifier,
  reinterpret_cast<const type_support_map_t *>(&_DualArm_Goal_message_typesupport_map),
  rosidl_typesupport_c__get_message_typesupport_handle_function,
};

}  // namespace rosidl_typesupport_c

}  // namespace action

}  // namespace g1_interfaces

#ifdef __cplusplus
extern "C"
{
#endif

const rosidl_message_type_support_t *
ROSIDL_TYPESUPPORT_INTERFACE__MESSAGE_SYMBOL_NAME(rosidl_typesupport_c, g1_interfaces, action, DualArm_Goal)() {
  return &::g1_interfaces::action::rosidl_typesupport_c::DualArm_Goal_message_type_support_handle;
}

#ifdef __cplusplus
}
#endif

// already included above
// #include "cstddef"
// already included above
// #include "rosidl_runtime_c/message_type_support_struct.h"
// already included above
// #include "g1_interfaces/action/detail/dual_arm__struct.h"
// already included above
// #include "g1_interfaces/action/detail/dual_arm__type_support.h"
// already included above
// #include "rosidl_typesupport_c/identifier.h"
// already included above
// #include "rosidl_typesupport_c/message_type_support_dispatch.h"
// already included above
// #include "rosidl_typesupport_c/type_support_map.h"
// already included above
// #include "rosidl_typesupport_c/visibility_control.h"
// already included above
// #include "rosidl_typesupport_interface/macros.h"

namespace g1_interfaces
{

namespace action
{

namespace rosidl_typesupport_c
{

typedef struct _DualArm_Result_type_support_ids_t
{
  const char * typesupport_identifier[2];
} _DualArm_Result_type_support_ids_t;

static const _DualArm_Result_type_support_ids_t _DualArm_Result_message_typesupport_ids = {
  {
    "rosidl_typesupport_fastrtps_c",  // ::rosidl_typesupport_fastrtps_c::typesupport_identifier,
    "rosidl_typesupport_introspection_c",  // ::rosidl_typesupport_introspection_c::typesupport_identifier,
  }
};

typedef struct _DualArm_Result_type_support_symbol_names_t
{
  const char * symbol_name[2];
} _DualArm_Result_type_support_symbol_names_t;

#define STRINGIFY_(s) #s
#define STRINGIFY(s) STRINGIFY_(s)

static const _DualArm_Result_type_support_symbol_names_t _DualArm_Result_message_typesupport_symbol_names = {
  {
    STRINGIFY(ROSIDL_TYPESUPPORT_INTERFACE__MESSAGE_SYMBOL_NAME(rosidl_typesupport_fastrtps_c, g1_interfaces, action, DualArm_Result)),
    STRINGIFY(ROSIDL_TYPESUPPORT_INTERFACE__MESSAGE_SYMBOL_NAME(rosidl_typesupport_introspection_c, g1_interfaces, action, DualArm_Result)),
  }
};

typedef struct _DualArm_Result_type_support_data_t
{
  void * data[2];
} _DualArm_Result_type_support_data_t;

static _DualArm_Result_type_support_data_t _DualArm_Result_message_typesupport_data = {
  {
    0,  // will store the shared library later
    0,  // will store the shared library later
  }
};

static const type_support_map_t _DualArm_Result_message_typesupport_map = {
  2,
  "g1_interfaces",
  &_DualArm_Result_message_typesupport_ids.typesupport_identifier[0],
  &_DualArm_Result_message_typesupport_symbol_names.symbol_name[0],
  &_DualArm_Result_message_typesupport_data.data[0],
};

static const rosidl_message_type_support_t DualArm_Result_message_type_support_handle = {
  rosidl_typesupport_c__typesupport_identifier,
  reinterpret_cast<const type_support_map_t *>(&_DualArm_Result_message_typesupport_map),
  rosidl_typesupport_c__get_message_typesupport_handle_function,
};

}  // namespace rosidl_typesupport_c

}  // namespace action

}  // namespace g1_interfaces

#ifdef __cplusplus
extern "C"
{
#endif

const rosidl_message_type_support_t *
ROSIDL_TYPESUPPORT_INTERFACE__MESSAGE_SYMBOL_NAME(rosidl_typesupport_c, g1_interfaces, action, DualArm_Result)() {
  return &::g1_interfaces::action::rosidl_typesupport_c::DualArm_Result_message_type_support_handle;
}

#ifdef __cplusplus
}
#endif

// already included above
// #include "cstddef"
// already included above
// #include "rosidl_runtime_c/message_type_support_struct.h"
// already included above
// #include "g1_interfaces/action/detail/dual_arm__struct.h"
// already included above
// #include "g1_interfaces/action/detail/dual_arm__type_support.h"
// already included above
// #include "rosidl_typesupport_c/identifier.h"
// already included above
// #include "rosidl_typesupport_c/message_type_support_dispatch.h"
// already included above
// #include "rosidl_typesupport_c/type_support_map.h"
// already included above
// #include "rosidl_typesupport_c/visibility_control.h"
// already included above
// #include "rosidl_typesupport_interface/macros.h"

namespace g1_interfaces
{

namespace action
{

namespace rosidl_typesupport_c
{

typedef struct _DualArm_Feedback_type_support_ids_t
{
  const char * typesupport_identifier[2];
} _DualArm_Feedback_type_support_ids_t;

static const _DualArm_Feedback_type_support_ids_t _DualArm_Feedback_message_typesupport_ids = {
  {
    "rosidl_typesupport_fastrtps_c",  // ::rosidl_typesupport_fastrtps_c::typesupport_identifier,
    "rosidl_typesupport_introspection_c",  // ::rosidl_typesupport_introspection_c::typesupport_identifier,
  }
};

typedef struct _DualArm_Feedback_type_support_symbol_names_t
{
  const char * symbol_name[2];
} _DualArm_Feedback_type_support_symbol_names_t;

#define STRINGIFY_(s) #s
#define STRINGIFY(s) STRINGIFY_(s)

static const _DualArm_Feedback_type_support_symbol_names_t _DualArm_Feedback_message_typesupport_symbol_names = {
  {
    STRINGIFY(ROSIDL_TYPESUPPORT_INTERFACE__MESSAGE_SYMBOL_NAME(rosidl_typesupport_fastrtps_c, g1_interfaces, action, DualArm_Feedback)),
    STRINGIFY(ROSIDL_TYPESUPPORT_INTERFACE__MESSAGE_SYMBOL_NAME(rosidl_typesupport_introspection_c, g1_interfaces, action, DualArm_Feedback)),
  }
};

typedef struct _DualArm_Feedback_type_support_data_t
{
  void * data[2];
} _DualArm_Feedback_type_support_data_t;

static _DualArm_Feedback_type_support_data_t _DualArm_Feedback_message_typesupport_data = {
  {
    0,  // will store the shared library later
    0,  // will store the shared library later
  }
};

static const type_support_map_t _DualArm_Feedback_message_typesupport_map = {
  2,
  "g1_interfaces",
  &_DualArm_Feedback_message_typesupport_ids.typesupport_identifier[0],
  &_DualArm_Feedback_message_typesupport_symbol_names.symbol_name[0],
  &_DualArm_Feedback_message_typesupport_data.data[0],
};

static const rosidl_message_type_support_t DualArm_Feedback_message_type_support_handle = {
  rosidl_typesupport_c__typesupport_identifier,
  reinterpret_cast<const type_support_map_t *>(&_DualArm_Feedback_message_typesupport_map),
  rosidl_typesupport_c__get_message_typesupport_handle_function,
};

}  // namespace rosidl_typesupport_c

}  // namespace action

}  // namespace g1_interfaces

#ifdef __cplusplus
extern "C"
{
#endif

const rosidl_message_type_support_t *
ROSIDL_TYPESUPPORT_INTERFACE__MESSAGE_SYMBOL_NAME(rosidl_typesupport_c, g1_interfaces, action, DualArm_Feedback)() {
  return &::g1_interfaces::action::rosidl_typesupport_c::DualArm_Feedback_message_type_support_handle;
}

#ifdef __cplusplus
}
#endif

// already included above
// #include "cstddef"
// already included above
// #include "rosidl_runtime_c/message_type_support_struct.h"
// already included above
// #include "g1_interfaces/action/detail/dual_arm__struct.h"
// already included above
// #include "g1_interfaces/action/detail/dual_arm__type_support.h"
// already included above
// #include "rosidl_typesupport_c/identifier.h"
// already included above
// #include "rosidl_typesupport_c/message_type_support_dispatch.h"
// already included above
// #include "rosidl_typesupport_c/type_support_map.h"
// already included above
// #include "rosidl_typesupport_c/visibility_control.h"
// already included above
// #include "rosidl_typesupport_interface/macros.h"

namespace g1_interfaces
{

namespace action
{

namespace rosidl_typesupport_c
{

typedef struct _DualArm_SendGoal_Request_type_support_ids_t
{
  const char * typesupport_identifier[2];
} _DualArm_SendGoal_Request_type_support_ids_t;

static const _DualArm_SendGoal_Request_type_support_ids_t _DualArm_SendGoal_Request_message_typesupport_ids = {
  {
    "rosidl_typesupport_fastrtps_c",  // ::rosidl_typesupport_fastrtps_c::typesupport_identifier,
    "rosidl_typesupport_introspection_c",  // ::rosidl_typesupport_introspection_c::typesupport_identifier,
  }
};

typedef struct _DualArm_SendGoal_Request_type_support_symbol_names_t
{
  const char * symbol_name[2];
} _DualArm_SendGoal_Request_type_support_symbol_names_t;

#define STRINGIFY_(s) #s
#define STRINGIFY(s) STRINGIFY_(s)

static const _DualArm_SendGoal_Request_type_support_symbol_names_t _DualArm_SendGoal_Request_message_typesupport_symbol_names = {
  {
    STRINGIFY(ROSIDL_TYPESUPPORT_INTERFACE__MESSAGE_SYMBOL_NAME(rosidl_typesupport_fastrtps_c, g1_interfaces, action, DualArm_SendGoal_Request)),
    STRINGIFY(ROSIDL_TYPESUPPORT_INTERFACE__MESSAGE_SYMBOL_NAME(rosidl_typesupport_introspection_c, g1_interfaces, action, DualArm_SendGoal_Request)),
  }
};

typedef struct _DualArm_SendGoal_Request_type_support_data_t
{
  void * data[2];
} _DualArm_SendGoal_Request_type_support_data_t;

static _DualArm_SendGoal_Request_type_support_data_t _DualArm_SendGoal_Request_message_typesupport_data = {
  {
    0,  // will store the shared library later
    0,  // will store the shared library later
  }
};

static const type_support_map_t _DualArm_SendGoal_Request_message_typesupport_map = {
  2,
  "g1_interfaces",
  &_DualArm_SendGoal_Request_message_typesupport_ids.typesupport_identifier[0],
  &_DualArm_SendGoal_Request_message_typesupport_symbol_names.symbol_name[0],
  &_DualArm_SendGoal_Request_message_typesupport_data.data[0],
};

static const rosidl_message_type_support_t DualArm_SendGoal_Request_message_type_support_handle = {
  rosidl_typesupport_c__typesupport_identifier,
  reinterpret_cast<const type_support_map_t *>(&_DualArm_SendGoal_Request_message_typesupport_map),
  rosidl_typesupport_c__get_message_typesupport_handle_function,
};

}  // namespace rosidl_typesupport_c

}  // namespace action

}  // namespace g1_interfaces

#ifdef __cplusplus
extern "C"
{
#endif

const rosidl_message_type_support_t *
ROSIDL_TYPESUPPORT_INTERFACE__MESSAGE_SYMBOL_NAME(rosidl_typesupport_c, g1_interfaces, action, DualArm_SendGoal_Request)() {
  return &::g1_interfaces::action::rosidl_typesupport_c::DualArm_SendGoal_Request_message_type_support_handle;
}

#ifdef __cplusplus
}
#endif

// already included above
// #include "cstddef"
// already included above
// #include "rosidl_runtime_c/message_type_support_struct.h"
// already included above
// #include "g1_interfaces/action/detail/dual_arm__struct.h"
// already included above
// #include "g1_interfaces/action/detail/dual_arm__type_support.h"
// already included above
// #include "rosidl_typesupport_c/identifier.h"
// already included above
// #include "rosidl_typesupport_c/message_type_support_dispatch.h"
// already included above
// #include "rosidl_typesupport_c/type_support_map.h"
// already included above
// #include "rosidl_typesupport_c/visibility_control.h"
// already included above
// #include "rosidl_typesupport_interface/macros.h"

namespace g1_interfaces
{

namespace action
{

namespace rosidl_typesupport_c
{

typedef struct _DualArm_SendGoal_Response_type_support_ids_t
{
  const char * typesupport_identifier[2];
} _DualArm_SendGoal_Response_type_support_ids_t;

static const _DualArm_SendGoal_Response_type_support_ids_t _DualArm_SendGoal_Response_message_typesupport_ids = {
  {
    "rosidl_typesupport_fastrtps_c",  // ::rosidl_typesupport_fastrtps_c::typesupport_identifier,
    "rosidl_typesupport_introspection_c",  // ::rosidl_typesupport_introspection_c::typesupport_identifier,
  }
};

typedef struct _DualArm_SendGoal_Response_type_support_symbol_names_t
{
  const char * symbol_name[2];
} _DualArm_SendGoal_Response_type_support_symbol_names_t;

#define STRINGIFY_(s) #s
#define STRINGIFY(s) STRINGIFY_(s)

static const _DualArm_SendGoal_Response_type_support_symbol_names_t _DualArm_SendGoal_Response_message_typesupport_symbol_names = {
  {
    STRINGIFY(ROSIDL_TYPESUPPORT_INTERFACE__MESSAGE_SYMBOL_NAME(rosidl_typesupport_fastrtps_c, g1_interfaces, action, DualArm_SendGoal_Response)),
    STRINGIFY(ROSIDL_TYPESUPPORT_INTERFACE__MESSAGE_SYMBOL_NAME(rosidl_typesupport_introspection_c, g1_interfaces, action, DualArm_SendGoal_Response)),
  }
};

typedef struct _DualArm_SendGoal_Response_type_support_data_t
{
  void * data[2];
} _DualArm_SendGoal_Response_type_support_data_t;

static _DualArm_SendGoal_Response_type_support_data_t _DualArm_SendGoal_Response_message_typesupport_data = {
  {
    0,  // will store the shared library later
    0,  // will store the shared library later
  }
};

static const type_support_map_t _DualArm_SendGoal_Response_message_typesupport_map = {
  2,
  "g1_interfaces",
  &_DualArm_SendGoal_Response_message_typesupport_ids.typesupport_identifier[0],
  &_DualArm_SendGoal_Response_message_typesupport_symbol_names.symbol_name[0],
  &_DualArm_SendGoal_Response_message_typesupport_data.data[0],
};

static const rosidl_message_type_support_t DualArm_SendGoal_Response_message_type_support_handle = {
  rosidl_typesupport_c__typesupport_identifier,
  reinterpret_cast<const type_support_map_t *>(&_DualArm_SendGoal_Response_message_typesupport_map),
  rosidl_typesupport_c__get_message_typesupport_handle_function,
};

}  // namespace rosidl_typesupport_c

}  // namespace action

}  // namespace g1_interfaces

#ifdef __cplusplus
extern "C"
{
#endif

const rosidl_message_type_support_t *
ROSIDL_TYPESUPPORT_INTERFACE__MESSAGE_SYMBOL_NAME(rosidl_typesupport_c, g1_interfaces, action, DualArm_SendGoal_Response)() {
  return &::g1_interfaces::action::rosidl_typesupport_c::DualArm_SendGoal_Response_message_type_support_handle;
}

#ifdef __cplusplus
}
#endif

// already included above
// #include "cstddef"
#include "rosidl_runtime_c/service_type_support_struct.h"
// already included above
// #include "g1_interfaces/action/detail/dual_arm__type_support.h"
// already included above
// #include "rosidl_typesupport_c/identifier.h"
#include "rosidl_typesupport_c/service_type_support_dispatch.h"
// already included above
// #include "rosidl_typesupport_c/type_support_map.h"
// already included above
// #include "rosidl_typesupport_interface/macros.h"

namespace g1_interfaces
{

namespace action
{

namespace rosidl_typesupport_c
{

typedef struct _DualArm_SendGoal_type_support_ids_t
{
  const char * typesupport_identifier[2];
} _DualArm_SendGoal_type_support_ids_t;

static const _DualArm_SendGoal_type_support_ids_t _DualArm_SendGoal_service_typesupport_ids = {
  {
    "rosidl_typesupport_fastrtps_c",  // ::rosidl_typesupport_fastrtps_c::typesupport_identifier,
    "rosidl_typesupport_introspection_c",  // ::rosidl_typesupport_introspection_c::typesupport_identifier,
  }
};

typedef struct _DualArm_SendGoal_type_support_symbol_names_t
{
  const char * symbol_name[2];
} _DualArm_SendGoal_type_support_symbol_names_t;

#define STRINGIFY_(s) #s
#define STRINGIFY(s) STRINGIFY_(s)

static const _DualArm_SendGoal_type_support_symbol_names_t _DualArm_SendGoal_service_typesupport_symbol_names = {
  {
    STRINGIFY(ROSIDL_TYPESUPPORT_INTERFACE__SERVICE_SYMBOL_NAME(rosidl_typesupport_fastrtps_c, g1_interfaces, action, DualArm_SendGoal)),
    STRINGIFY(ROSIDL_TYPESUPPORT_INTERFACE__SERVICE_SYMBOL_NAME(rosidl_typesupport_introspection_c, g1_interfaces, action, DualArm_SendGoal)),
  }
};

typedef struct _DualArm_SendGoal_type_support_data_t
{
  void * data[2];
} _DualArm_SendGoal_type_support_data_t;

static _DualArm_SendGoal_type_support_data_t _DualArm_SendGoal_service_typesupport_data = {
  {
    0,  // will store the shared library later
    0,  // will store the shared library later
  }
};

static const type_support_map_t _DualArm_SendGoal_service_typesupport_map = {
  2,
  "g1_interfaces",
  &_DualArm_SendGoal_service_typesupport_ids.typesupport_identifier[0],
  &_DualArm_SendGoal_service_typesupport_symbol_names.symbol_name[0],
  &_DualArm_SendGoal_service_typesupport_data.data[0],
};

static const rosidl_service_type_support_t DualArm_SendGoal_service_type_support_handle = {
  rosidl_typesupport_c__typesupport_identifier,
  reinterpret_cast<const type_support_map_t *>(&_DualArm_SendGoal_service_typesupport_map),
  rosidl_typesupport_c__get_service_typesupport_handle_function,
};

}  // namespace rosidl_typesupport_c

}  // namespace action

}  // namespace g1_interfaces

#ifdef __cplusplus
extern "C"
{
#endif

const rosidl_service_type_support_t *
ROSIDL_TYPESUPPORT_INTERFACE__SERVICE_SYMBOL_NAME(rosidl_typesupport_c, g1_interfaces, action, DualArm_SendGoal)() {
  return &::g1_interfaces::action::rosidl_typesupport_c::DualArm_SendGoal_service_type_support_handle;
}

#ifdef __cplusplus
}
#endif

// already included above
// #include "cstddef"
// already included above
// #include "rosidl_runtime_c/message_type_support_struct.h"
// already included above
// #include "g1_interfaces/action/detail/dual_arm__struct.h"
// already included above
// #include "g1_interfaces/action/detail/dual_arm__type_support.h"
// already included above
// #include "rosidl_typesupport_c/identifier.h"
// already included above
// #include "rosidl_typesupport_c/message_type_support_dispatch.h"
// already included above
// #include "rosidl_typesupport_c/type_support_map.h"
// already included above
// #include "rosidl_typesupport_c/visibility_control.h"
// already included above
// #include "rosidl_typesupport_interface/macros.h"

namespace g1_interfaces
{

namespace action
{

namespace rosidl_typesupport_c
{

typedef struct _DualArm_GetResult_Request_type_support_ids_t
{
  const char * typesupport_identifier[2];
} _DualArm_GetResult_Request_type_support_ids_t;

static const _DualArm_GetResult_Request_type_support_ids_t _DualArm_GetResult_Request_message_typesupport_ids = {
  {
    "rosidl_typesupport_fastrtps_c",  // ::rosidl_typesupport_fastrtps_c::typesupport_identifier,
    "rosidl_typesupport_introspection_c",  // ::rosidl_typesupport_introspection_c::typesupport_identifier,
  }
};

typedef struct _DualArm_GetResult_Request_type_support_symbol_names_t
{
  const char * symbol_name[2];
} _DualArm_GetResult_Request_type_support_symbol_names_t;

#define STRINGIFY_(s) #s
#define STRINGIFY(s) STRINGIFY_(s)

static const _DualArm_GetResult_Request_type_support_symbol_names_t _DualArm_GetResult_Request_message_typesupport_symbol_names = {
  {
    STRINGIFY(ROSIDL_TYPESUPPORT_INTERFACE__MESSAGE_SYMBOL_NAME(rosidl_typesupport_fastrtps_c, g1_interfaces, action, DualArm_GetResult_Request)),
    STRINGIFY(ROSIDL_TYPESUPPORT_INTERFACE__MESSAGE_SYMBOL_NAME(rosidl_typesupport_introspection_c, g1_interfaces, action, DualArm_GetResult_Request)),
  }
};

typedef struct _DualArm_GetResult_Request_type_support_data_t
{
  void * data[2];
} _DualArm_GetResult_Request_type_support_data_t;

static _DualArm_GetResult_Request_type_support_data_t _DualArm_GetResult_Request_message_typesupport_data = {
  {
    0,  // will store the shared library later
    0,  // will store the shared library later
  }
};

static const type_support_map_t _DualArm_GetResult_Request_message_typesupport_map = {
  2,
  "g1_interfaces",
  &_DualArm_GetResult_Request_message_typesupport_ids.typesupport_identifier[0],
  &_DualArm_GetResult_Request_message_typesupport_symbol_names.symbol_name[0],
  &_DualArm_GetResult_Request_message_typesupport_data.data[0],
};

static const rosidl_message_type_support_t DualArm_GetResult_Request_message_type_support_handle = {
  rosidl_typesupport_c__typesupport_identifier,
  reinterpret_cast<const type_support_map_t *>(&_DualArm_GetResult_Request_message_typesupport_map),
  rosidl_typesupport_c__get_message_typesupport_handle_function,
};

}  // namespace rosidl_typesupport_c

}  // namespace action

}  // namespace g1_interfaces

#ifdef __cplusplus
extern "C"
{
#endif

const rosidl_message_type_support_t *
ROSIDL_TYPESUPPORT_INTERFACE__MESSAGE_SYMBOL_NAME(rosidl_typesupport_c, g1_interfaces, action, DualArm_GetResult_Request)() {
  return &::g1_interfaces::action::rosidl_typesupport_c::DualArm_GetResult_Request_message_type_support_handle;
}

#ifdef __cplusplus
}
#endif

// already included above
// #include "cstddef"
// already included above
// #include "rosidl_runtime_c/message_type_support_struct.h"
// already included above
// #include "g1_interfaces/action/detail/dual_arm__struct.h"
// already included above
// #include "g1_interfaces/action/detail/dual_arm__type_support.h"
// already included above
// #include "rosidl_typesupport_c/identifier.h"
// already included above
// #include "rosidl_typesupport_c/message_type_support_dispatch.h"
// already included above
// #include "rosidl_typesupport_c/type_support_map.h"
// already included above
// #include "rosidl_typesupport_c/visibility_control.h"
// already included above
// #include "rosidl_typesupport_interface/macros.h"

namespace g1_interfaces
{

namespace action
{

namespace rosidl_typesupport_c
{

typedef struct _DualArm_GetResult_Response_type_support_ids_t
{
  const char * typesupport_identifier[2];
} _DualArm_GetResult_Response_type_support_ids_t;

static const _DualArm_GetResult_Response_type_support_ids_t _DualArm_GetResult_Response_message_typesupport_ids = {
  {
    "rosidl_typesupport_fastrtps_c",  // ::rosidl_typesupport_fastrtps_c::typesupport_identifier,
    "rosidl_typesupport_introspection_c",  // ::rosidl_typesupport_introspection_c::typesupport_identifier,
  }
};

typedef struct _DualArm_GetResult_Response_type_support_symbol_names_t
{
  const char * symbol_name[2];
} _DualArm_GetResult_Response_type_support_symbol_names_t;

#define STRINGIFY_(s) #s
#define STRINGIFY(s) STRINGIFY_(s)

static const _DualArm_GetResult_Response_type_support_symbol_names_t _DualArm_GetResult_Response_message_typesupport_symbol_names = {
  {
    STRINGIFY(ROSIDL_TYPESUPPORT_INTERFACE__MESSAGE_SYMBOL_NAME(rosidl_typesupport_fastrtps_c, g1_interfaces, action, DualArm_GetResult_Response)),
    STRINGIFY(ROSIDL_TYPESUPPORT_INTERFACE__MESSAGE_SYMBOL_NAME(rosidl_typesupport_introspection_c, g1_interfaces, action, DualArm_GetResult_Response)),
  }
};

typedef struct _DualArm_GetResult_Response_type_support_data_t
{
  void * data[2];
} _DualArm_GetResult_Response_type_support_data_t;

static _DualArm_GetResult_Response_type_support_data_t _DualArm_GetResult_Response_message_typesupport_data = {
  {
    0,  // will store the shared library later
    0,  // will store the shared library later
  }
};

static const type_support_map_t _DualArm_GetResult_Response_message_typesupport_map = {
  2,
  "g1_interfaces",
  &_DualArm_GetResult_Response_message_typesupport_ids.typesupport_identifier[0],
  &_DualArm_GetResult_Response_message_typesupport_symbol_names.symbol_name[0],
  &_DualArm_GetResult_Response_message_typesupport_data.data[0],
};

static const rosidl_message_type_support_t DualArm_GetResult_Response_message_type_support_handle = {
  rosidl_typesupport_c__typesupport_identifier,
  reinterpret_cast<const type_support_map_t *>(&_DualArm_GetResult_Response_message_typesupport_map),
  rosidl_typesupport_c__get_message_typesupport_handle_function,
};

}  // namespace rosidl_typesupport_c

}  // namespace action

}  // namespace g1_interfaces

#ifdef __cplusplus
extern "C"
{
#endif

const rosidl_message_type_support_t *
ROSIDL_TYPESUPPORT_INTERFACE__MESSAGE_SYMBOL_NAME(rosidl_typesupport_c, g1_interfaces, action, DualArm_GetResult_Response)() {
  return &::g1_interfaces::action::rosidl_typesupport_c::DualArm_GetResult_Response_message_type_support_handle;
}

#ifdef __cplusplus
}
#endif

// already included above
// #include "cstddef"
// already included above
// #include "rosidl_runtime_c/service_type_support_struct.h"
// already included above
// #include "g1_interfaces/action/detail/dual_arm__type_support.h"
// already included above
// #include "rosidl_typesupport_c/identifier.h"
// already included above
// #include "rosidl_typesupport_c/service_type_support_dispatch.h"
// already included above
// #include "rosidl_typesupport_c/type_support_map.h"
// already included above
// #include "rosidl_typesupport_interface/macros.h"

namespace g1_interfaces
{

namespace action
{

namespace rosidl_typesupport_c
{

typedef struct _DualArm_GetResult_type_support_ids_t
{
  const char * typesupport_identifier[2];
} _DualArm_GetResult_type_support_ids_t;

static const _DualArm_GetResult_type_support_ids_t _DualArm_GetResult_service_typesupport_ids = {
  {
    "rosidl_typesupport_fastrtps_c",  // ::rosidl_typesupport_fastrtps_c::typesupport_identifier,
    "rosidl_typesupport_introspection_c",  // ::rosidl_typesupport_introspection_c::typesupport_identifier,
  }
};

typedef struct _DualArm_GetResult_type_support_symbol_names_t
{
  const char * symbol_name[2];
} _DualArm_GetResult_type_support_symbol_names_t;

#define STRINGIFY_(s) #s
#define STRINGIFY(s) STRINGIFY_(s)

static const _DualArm_GetResult_type_support_symbol_names_t _DualArm_GetResult_service_typesupport_symbol_names = {
  {
    STRINGIFY(ROSIDL_TYPESUPPORT_INTERFACE__SERVICE_SYMBOL_NAME(rosidl_typesupport_fastrtps_c, g1_interfaces, action, DualArm_GetResult)),
    STRINGIFY(ROSIDL_TYPESUPPORT_INTERFACE__SERVICE_SYMBOL_NAME(rosidl_typesupport_introspection_c, g1_interfaces, action, DualArm_GetResult)),
  }
};

typedef struct _DualArm_GetResult_type_support_data_t
{
  void * data[2];
} _DualArm_GetResult_type_support_data_t;

static _DualArm_GetResult_type_support_data_t _DualArm_GetResult_service_typesupport_data = {
  {
    0,  // will store the shared library later
    0,  // will store the shared library later
  }
};

static const type_support_map_t _DualArm_GetResult_service_typesupport_map = {
  2,
  "g1_interfaces",
  &_DualArm_GetResult_service_typesupport_ids.typesupport_identifier[0],
  &_DualArm_GetResult_service_typesupport_symbol_names.symbol_name[0],
  &_DualArm_GetResult_service_typesupport_data.data[0],
};

static const rosidl_service_type_support_t DualArm_GetResult_service_type_support_handle = {
  rosidl_typesupport_c__typesupport_identifier,
  reinterpret_cast<const type_support_map_t *>(&_DualArm_GetResult_service_typesupport_map),
  rosidl_typesupport_c__get_service_typesupport_handle_function,
};

}  // namespace rosidl_typesupport_c

}  // namespace action

}  // namespace g1_interfaces

#ifdef __cplusplus
extern "C"
{
#endif

const rosidl_service_type_support_t *
ROSIDL_TYPESUPPORT_INTERFACE__SERVICE_SYMBOL_NAME(rosidl_typesupport_c, g1_interfaces, action, DualArm_GetResult)() {
  return &::g1_interfaces::action::rosidl_typesupport_c::DualArm_GetResult_service_type_support_handle;
}

#ifdef __cplusplus
}
#endif

// already included above
// #include "cstddef"
// already included above
// #include "rosidl_runtime_c/message_type_support_struct.h"
// already included above
// #include "g1_interfaces/action/detail/dual_arm__struct.h"
// already included above
// #include "g1_interfaces/action/detail/dual_arm__type_support.h"
// already included above
// #include "rosidl_typesupport_c/identifier.h"
// already included above
// #include "rosidl_typesupport_c/message_type_support_dispatch.h"
// already included above
// #include "rosidl_typesupport_c/type_support_map.h"
// already included above
// #include "rosidl_typesupport_c/visibility_control.h"
// already included above
// #include "rosidl_typesupport_interface/macros.h"

namespace g1_interfaces
{

namespace action
{

namespace rosidl_typesupport_c
{

typedef struct _DualArm_FeedbackMessage_type_support_ids_t
{
  const char * typesupport_identifier[2];
} _DualArm_FeedbackMessage_type_support_ids_t;

static const _DualArm_FeedbackMessage_type_support_ids_t _DualArm_FeedbackMessage_message_typesupport_ids = {
  {
    "rosidl_typesupport_fastrtps_c",  // ::rosidl_typesupport_fastrtps_c::typesupport_identifier,
    "rosidl_typesupport_introspection_c",  // ::rosidl_typesupport_introspection_c::typesupport_identifier,
  }
};

typedef struct _DualArm_FeedbackMessage_type_support_symbol_names_t
{
  const char * symbol_name[2];
} _DualArm_FeedbackMessage_type_support_symbol_names_t;

#define STRINGIFY_(s) #s
#define STRINGIFY(s) STRINGIFY_(s)

static const _DualArm_FeedbackMessage_type_support_symbol_names_t _DualArm_FeedbackMessage_message_typesupport_symbol_names = {
  {
    STRINGIFY(ROSIDL_TYPESUPPORT_INTERFACE__MESSAGE_SYMBOL_NAME(rosidl_typesupport_fastrtps_c, g1_interfaces, action, DualArm_FeedbackMessage)),
    STRINGIFY(ROSIDL_TYPESUPPORT_INTERFACE__MESSAGE_SYMBOL_NAME(rosidl_typesupport_introspection_c, g1_interfaces, action, DualArm_FeedbackMessage)),
  }
};

typedef struct _DualArm_FeedbackMessage_type_support_data_t
{
  void * data[2];
} _DualArm_FeedbackMessage_type_support_data_t;

static _DualArm_FeedbackMessage_type_support_data_t _DualArm_FeedbackMessage_message_typesupport_data = {
  {
    0,  // will store the shared library later
    0,  // will store the shared library later
  }
};

static const type_support_map_t _DualArm_FeedbackMessage_message_typesupport_map = {
  2,
  "g1_interfaces",
  &_DualArm_FeedbackMessage_message_typesupport_ids.typesupport_identifier[0],
  &_DualArm_FeedbackMessage_message_typesupport_symbol_names.symbol_name[0],
  &_DualArm_FeedbackMessage_message_typesupport_data.data[0],
};

static const rosidl_message_type_support_t DualArm_FeedbackMessage_message_type_support_handle = {
  rosidl_typesupport_c__typesupport_identifier,
  reinterpret_cast<const type_support_map_t *>(&_DualArm_FeedbackMessage_message_typesupport_map),
  rosidl_typesupport_c__get_message_typesupport_handle_function,
};

}  // namespace rosidl_typesupport_c

}  // namespace action

}  // namespace g1_interfaces

#ifdef __cplusplus
extern "C"
{
#endif

const rosidl_message_type_support_t *
ROSIDL_TYPESUPPORT_INTERFACE__MESSAGE_SYMBOL_NAME(rosidl_typesupport_c, g1_interfaces, action, DualArm_FeedbackMessage)() {
  return &::g1_interfaces::action::rosidl_typesupport_c::DualArm_FeedbackMessage_message_type_support_handle;
}

#ifdef __cplusplus
}
#endif

#include "action_msgs/msg/goal_status_array.h"
#include "action_msgs/srv/cancel_goal.h"
#include "g1_interfaces/action/dual_arm.h"
// already included above
// #include "g1_interfaces/action/detail/dual_arm__type_support.h"

static rosidl_action_type_support_t _g1_interfaces__action__DualArm__typesupport_c;

#ifdef __cplusplus
extern "C"
{
#endif

const rosidl_action_type_support_t *
ROSIDL_TYPESUPPORT_INTERFACE__ACTION_SYMBOL_NAME(
  rosidl_typesupport_c, g1_interfaces, action, DualArm)()
{
  // Thread-safe by always writing the same values to the static struct
  _g1_interfaces__action__DualArm__typesupport_c.goal_service_type_support =
    ROSIDL_TYPESUPPORT_INTERFACE__SERVICE_SYMBOL_NAME(
    rosidl_typesupport_c, g1_interfaces, action, DualArm_SendGoal)();
  _g1_interfaces__action__DualArm__typesupport_c.result_service_type_support =
    ROSIDL_TYPESUPPORT_INTERFACE__SERVICE_SYMBOL_NAME(
    rosidl_typesupport_c, g1_interfaces, action, DualArm_GetResult)();
  _g1_interfaces__action__DualArm__typesupport_c.cancel_service_type_support =
    ROSIDL_TYPESUPPORT_INTERFACE__SERVICE_SYMBOL_NAME(
    rosidl_typesupport_c, action_msgs, srv, CancelGoal)();
  _g1_interfaces__action__DualArm__typesupport_c.feedback_message_type_support =
    ROSIDL_TYPESUPPORT_INTERFACE__MESSAGE_SYMBOL_NAME(
    rosidl_typesupport_c, g1_interfaces, action, DualArm_FeedbackMessage)();
  _g1_interfaces__action__DualArm__typesupport_c.status_message_type_support =
    ROSIDL_TYPESUPPORT_INTERFACE__MESSAGE_SYMBOL_NAME(
    rosidl_typesupport_c, action_msgs, msg, GoalStatusArray)();

  return &_g1_interfaces__action__DualArm__typesupport_c;
}

#ifdef __cplusplus
}
#endif
