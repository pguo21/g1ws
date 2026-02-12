cmake_minimum_required(VERSION 3.5)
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
  trajectory_msgs
  control_msgs
  sensor_msgs
)

# find dependencies (copied from example + MoveIt2)
find_package(ament_cmake REQUIRED)
find_package(unitree_go REQUIRED)
find_package(unitree_hg REQUIRED)
find_package(unitree_api REQUIRED)
find_package(rclcpp REQUIRED)
find_package(rclcpp_action REQUIRED)
find_package(std_msgs REQUIRED)
find_package(trajectory_msgs REQUIRED)
find_package(control_msgs REQUIRED)
find_package(sensor_msgs REQUIRED)
find_package(yaml-cpp REQUIRED)

# Create executable with motor_crc_hg support and C++20
add_executable(g1_moveit_bridge 
  src/g1_moveit_bridge.cpp 
  ../../../example/src/src/common/motor_crc_hg.cpp
)
target_compile_features(g1_moveit_bridge PRIVATE cxx_std_20)

ament_target_dependencies(g1_moveit_bridge yaml-cpp ${DEPENDENCY_LIST})

install(TARGETS 
        g1_moveit_bridge
        DESTINATION lib/${PROJECT_NAME})

ament_package()