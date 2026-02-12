# Steve ************************************************************************************
find_package(ament_cmake REQUIRED)
find_package(rclcpp REQUIRED)
# Steve ************************************************************************************

add_executable(g1_loco_client high_level/g1_loco_client_example.cpp)
target_link_libraries(g1_loco_client unitree_sdk2)

add_executable(g1_arm5_sdk_dds_example high_level/g1_arm5_sdk_dds_example.cpp)
target_link_libraries(g1_arm5_sdk_dds_example unitree_sdk2)

add_executable(g1_arm7_sdk_dds_example high_level/g1_arm7_sdk_dds_example.cpp)
target_link_libraries(g1_arm7_sdk_dds_example unitree_sdk2)

add_executable(g1_ankle_swing_example low_level/g1_ankle_swing_example.cpp)
target_link_libraries(g1_ankle_swing_example unitree_sdk2)

add_executable(g1_audio_client_example audio/g1_audio_client_example.cpp)
target_link_libraries(g1_audio_client_example unitree_sdk2)

add_executable(g1_dex3_example dex3/g1_dex3_example.cpp)
target_link_libraries(g1_dex3_example unitree_sdk2)

# Steve ************************************************************************************
# 我希望 g1_ankle_swing_example 依赖 rclcpp 这个 ROS 包”
ament_target_dependencies(
  g1_ankle_swing_example
  rclcpp
)  

ament_target_dependencies(
  g1_arm7_sdk_dds_example
  rclcpp
) 
# Steve ************************************************************************************

find_package(yaml-cpp QUIET)

if(yaml-cpp_FOUND)
    if (${yaml-cpp_VERSION} VERSION_GREATER_EQUAL "0.6")
        message(STATUS "Found yaml-cpp version ${yaml-cpp_VERSION}")
        add_executable(g1_dual_arm_example low_level/g1_dual_arm_example.cpp)
        target_link_libraries(g1_dual_arm_example unitree_sdk2 yaml-cpp)
        target_compile_definitions(g1_dual_arm_example PUBLIC BLIB_DIR="${CMAKE_CURRENT_SOURCE_DIR}/low_level/behavior_lib/")
        ament_target_dependencies(g1_dual_arm_example rclcpp)
        
        # Steve ****************************************************************************
        add_executable(g1_dual_arm_test low_level/g1_dual_arm_test.cpp)
	      target_link_libraries(g1_dual_arm_test unitree_sdk2 yaml-cpp)
        target_compile_definitions(g1_dual_arm_test PUBLIC BLIB_DIR="${CMAKE_CURRENT_SOURCE_DIR}/low_level/behavior_lib/")
        ament_target_dependencies(g1_dual_arm_test rclcpp)  
        # Steve ****************************************************************************
        
    else()
        message(STATUS "yaml-cpp version ${yaml-cpp_VERSION} is too old, skipping build of g1_dual_arm_example.")
    endif()
endif()

# Steve ************************************************************************************

install(TARGETS
  g1_ankle_swing_example
  g1_arm7_sdk_dds_example
  g1_dual_arm_example
  g1_dual_arm_test
  DESTINATION lib/${PROJECT_NAME}
)

# Steve ************************************************************************************



