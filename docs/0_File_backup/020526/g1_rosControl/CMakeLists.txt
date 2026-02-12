cmake_minimum_required(VERSION 3.10)
project(g1_rosControl)

# Default to C99
if(NOT CMAKE_C_STANDARD)
  set(CMAKE_C_STANDARD 99)
endif()

# Default to C++14
if(NOT CMAKE_CXX_STANDARD)
  set(CMAKE_CXX_STANDARD 14)
endif()

if(CMAKE_COMPILER_IS_GNUCXX OR CMAKE_CXX_COMPILER_ID MATCHES "Clang")
  add_compile_options(-Wall -Wextra -Wpedantic)
endif()

# Include directories to match example structure
include_directories(include)
include_directories(../../../example/src/include)
include_directories(../../../example/src/include/common)

set (
  DEPENDENCY_LIST
  unitree_go
  unitree_hg
  unitree_api
  rclcpp
  rclcpp_action
  std_msgs
  std_srvs
  trajectory_msgs
  control_msgs
  sensor_msgs
  geometry_msgs
  tf2_ros
  tf2_geometry_msgs
  moveit_ros_planning_interface
)

# find dependencies (copied from example + MoveIt2)
find_package(ament_cmake REQUIRED)
find_package(unitree_go REQUIRED)
find_package(unitree_hg REQUIRED)
find_package(unitree_api REQUIRED)
find_package(rclcpp REQUIRED)
find_package(rclcpp_action REQUIRED)
find_package(std_msgs REQUIRED)
find_package(std_srvs REQUIRED)
find_package(trajectory_msgs REQUIRED)
find_package(control_msgs REQUIRED)
find_package(sensor_msgs REQUIRED)
find_package(geometry_msgs REQUIRED)
find_package(tf2_ros REQUIRED)
find_package(tf2_geometry_msgs REQUIRED)
find_package(moveit_ros_planning_interface REQUIRED)
find_package(yaml-cpp REQUIRED)

# Create executable with motor_crc_hg support and C++20
add_executable(g1_controlros 
  src/g1_controlros.cpp 
  ../../../example/src/src/common/motor_crc_hg.cpp
)
target_compile_features(g1_controlros PRIVATE cxx_std_20)

ament_target_dependencies(g1_controlros ${DEPENDENCY_LIST})
target_link_libraries(g1_controlros yaml-cpp)

# ============================================================
# 新架构: 3模块重构版本
# ============================================================

# G1MotionPlanner库 - 纯算法模块（策略库）
add_library(g1_motion_planner_lib
  src/g1_motion_planner.cpp
)
target_compile_features(g1_motion_planner_lib PRIVATE cxx_std_17)
ament_target_dependencies(g1_motion_planner_lib ${DEPENDENCY_LIST})
target_link_libraries(g1_motion_planner_lib yaml-cpp)

# G1MotionExecutor - 任务编排器（大脑）
add_executable(g1_motion_executor
  src/g1_motion_executor.cpp
)
target_compile_features(g1_motion_executor PRIVATE cxx_std_17)
ament_target_dependencies(g1_motion_executor ${DEPENDENCY_LIST})
target_link_libraries(g1_motion_executor 
  g1_motion_planner_lib
  yaml-cpp
)

# G1MotionControlRos - 硬件驱动（小脑/脊髓）
add_executable(g1_motion_controlros
  src/g1_motion_controlros.cpp
  ../../../example/src/src/common/motor_crc_hg.cpp
)
target_compile_features(g1_motion_controlros PRIVATE cxx_std_17)
ament_target_dependencies(g1_motion_controlros ${DEPENDENCY_LIST})
target_link_libraries(g1_motion_controlros yaml-cpp)

# ============================================================
# 安装目标
# ============================================================

install(TARGETS 
        g1_controlros
        g1_motion_controlros
        g1_motion_executor
        g1_motion_planner_lib
        DESTINATION lib/${PROJECT_NAME})

# Install config files
install(DIRECTORY config/
        DESTINATION share/${PROJECT_NAME}/config)

ament_package()
