cmake_minimum_required(VERSION 3.10)
project(g1_motion)

# C++17
if(NOT CMAKE_CXX_STANDARD)
  set(CMAKE_CXX_STANDARD 17)
endif()

if(CMAKE_COMPILER_IS_GNUCXX OR CMAKE_CXX_COMPILER_ID MATCHES "Clang")
  add_compile_options(-Wall -Wextra -Wpedantic)
endif()

# Include directories
include_directories(include)
include_directories(${CMAKE_CURRENT_SOURCE_DIR}/../../../../example/src/include)
include_directories(${CMAKE_CURRENT_SOURCE_DIR}/../../../../example/src/include/common)

set(DEPENDENCY_LIST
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
  g1_interfaces
  ament_index_cpp
)

# find dependencies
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
find_package(g1_interfaces REQUIRED)
find_package(ament_index_cpp REQUIRED)
find_package(yaml-cpp REQUIRED)
find_package(Eigen3 REQUIRED)

# ============================================================
# Executor 模块库 (g1_motion_executor_lib)
# ============================================================
add_library(g1_motion_executor_lib
  # Utils
  src/utils/ik_kinematic_functions.cpp
  src/utils/ik_joints_holder.cpp
  src/utils/trajectory_holders.cpp
  src/utils/semantic_modules.cpp
  # Modules (C.1, C.2)
  src/modules/grasp_module.cpp
  src/modules/place_module.cpp
)
target_include_directories(g1_motion_executor_lib PUBLIC
  $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/include>
  $<INSTALL_INTERFACE:include>
  ${EIGEN3_INCLUDE_DIRS}
)
target_compile_features(g1_motion_executor_lib PUBLIC cxx_std_17)
ament_target_dependencies(g1_motion_executor_lib ${DEPENDENCY_LIST})

# ============================================================
# G1MotionExecutor - 轨迹规划层 (小脑/规划)
# ============================================================
add_executable(g1_motion_executor
  src/g1_motion_executor.cpp
)
target_compile_features(g1_motion_executor PRIVATE cxx_std_17)
ament_target_dependencies(g1_motion_executor ${DEPENDENCY_LIST})
target_link_libraries(g1_motion_executor 
  g1_motion_executor_lib 
  yaml-cpp
  Eigen3::Eigen
)

# ============================================================
# G1MotionControlRos - 轨迹执行层 (脊髓/硬件驱动)
# ============================================================
add_executable(g1_motion_controlros
  src/g1_motion_controlros.cpp
)
target_compile_features(g1_motion_controlros PRIVATE cxx_std_17)
ament_target_dependencies(g1_motion_controlros ${DEPENDENCY_LIST})
target_link_libraries(g1_motion_controlros yaml-cpp)

# ============================================================
# Executor Pipeline Test - 数据流测试 (暂时禁用，使用 g1_test 替代)
# ============================================================
# add_executable(executor_pipeline_test
#   src/test/executor_pipeline_test.cpp
# )
# target_compile_features(executor_pipeline_test PRIVATE cxx_std_17)
# ament_target_dependencies(executor_pipeline_test ${DEPENDENCY_LIST})
# target_link_libraries(executor_pipeline_test 
#   g1_motion_executor_lib 
#   yaml-cpp
#   Eigen3::Eigen
# )

# ============================================================
# IK Functions Test - IK 计算测试 (源文件已移至 testfile_abandoned/)
# ============================================================
# add_executable(test_ik_functions
#   src/test_ik_functions.cpp
# )
# target_compile_features(test_ik_functions PRIVATE cxx_std_17)
# ament_target_dependencies(test_ik_functions ${DEPENDENCY_LIST})
# target_link_libraries(test_ik_functions 
#   g1_motion_executor_lib 
#   yaml-cpp
#   Eigen3::Eigen
# )

# ============================================================
# PlanMotion INIT Test - INIT 阶段测试 (源文件已移至 testfile_abandoned/)
# ============================================================
# add_executable(test_planmotion_init
#   src/test_planmotion_init.cpp
# )
# target_compile_features(test_planmotion_init PRIVATE cxx_std_17)
# ament_target_dependencies(test_planmotion_init ${DEPENDENCY_LIST})
# target_link_libraries(test_planmotion_init 
#   g1_motion_executor_lib 
#   yaml-cpp
#   Eigen3::Eigen
# )

# ============================================================
# 安装目标
# ============================================================
install(
  TARGETS
    g1_motion_controlros
    g1_motion_executor
    g1_motion_executor_lib
    # test_ik_functions         # 暂时禁用 (源文件已移至 testfile_abandoned/)
    # test_planmotion_init      # 暂时禁用 (源文件已移至 testfile_abandoned/)
    # executor_pipeline_test  # 暂时禁用
  ARCHIVE DESTINATION lib
  LIBRARY DESTINATION lib
  RUNTIME DESTINATION lib/${PROJECT_NAME}
)

# Install headers
install(DIRECTORY include/
  DESTINATION include
)

# Install config files
install(DIRECTORY config/
  DESTINATION share/${PROJECT_NAME}/config
)

# Install launch files
install(DIRECTORY launch/
  DESTINATION share/${PROJECT_NAME}/launch
)

ament_package()
