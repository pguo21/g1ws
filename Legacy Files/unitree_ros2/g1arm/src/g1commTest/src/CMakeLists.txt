add_subdirectory(helloworld)
add_subdirectory(wireless_controller)
add_subdirectory(jsonize)
add_subdirectory(state_machine)

# Steve ************************************************************************************
find_package(ament_cmake REQUIRED)
find_package(rclcpp REQUIRED)
find_package(sensor_msgs REQUIRED)
find_package(trajectory_msgs REQUIRED)

# unitree_ros2
find_package(unitree_go REQUIRED)
find_package(unitree_hg REQUIRED)
find_package(unitree_api REQUIRED)
find_package(std_msgs REQUIRED)
find_package(rosbag2_cpp REQUIRED)

# Steve ************************************************************************************

add_executable(g1_ankle_swing_example g1_ankle_swing_example.cpp)
target_link_libraries(g1_ankle_swing_example unitree_sdk2)



# Steve ************************************************************************************
# 依赖 rclcpp 这个 ROS 包

set (
  DEPENDENCY_LIST
  unitree_go
  unitree_hg
  unitree_api
  rclcpp
  std_msgs
  rosbag2_cpp
)

ament_target_dependencies(
  g1_ankle_swing_example
  rclcpp
  sensor_msgs
)  

# Steve ************************************************************************************

find_package(yaml-cpp QUIET)

if(yaml-cpp_FOUND)
    if (${yaml-cpp_VERSION} VERSION_GREATER_EQUAL "0.6")
        message(STATUS "Found yaml-cpp version ${yaml-cpp_VERSION}")
        add_executable(g1_dual_arm_example g1_dual_arm_example.cpp)
        target_link_libraries(g1_dual_arm_example unitree_sdk2 yaml-cpp)
        target_compile_definitions(g1_dual_arm_example PUBLIC BLIB_DIR="${CMAKE_CURRENT_SOURCE_DIR}/behavior_lib/")
        ament_target_dependencies(g1_dual_arm_example rclcpp sensor_msgs)
        
        # Steve ****************************************************************************
        
        add_executable(g1_driver_node g1_driver_node.cpp)
	target_link_libraries(g1_driver_node unitree_sdk2 yaml-cpp)
        target_compile_definitions(g1_driver_node PUBLIC BLIB_DIR="${CMAKE_CURRENT_SOURCE_DIR}/behavior_lib/")
        ament_target_dependencies(g1_driver_node rclcpp sensor_msgs trajectory_msgs)  
        
        add_executable(g1_ros_arm g1_ros_arm.cpp common/motor_crc_hg.cpp)
        target_link_libraries(g1_ros_arm unitree_sdk2 yaml-cpp)
        target_compile_definitions(g1_ros_arm PUBLIC BLIB_DIR="${CMAKE_CURRENT_SOURCE_DIR}/behavior_lib/")
        ament_target_dependencies(g1_ros_arm ${DEPENDENCY_LIST})  
        
        # Steve ****************************************************************************
        
    else()
        message(STATUS "yaml-cpp version ${yaml-cpp_VERSION} is too old, skipping build of g1_dual_arm_example.")
    endif()
endif()

# Steve ************************************************************************************

install(TARGETS
  g1_ankle_swing_example
  g1_dual_arm_example
  g1_driver_node
  g1_ros_arm
  DESTINATION lib/${PROJECT_NAME}
)

# Steve ************************************************************************************



