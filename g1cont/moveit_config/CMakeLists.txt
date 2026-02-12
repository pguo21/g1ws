cmake_minimum_required(VERSION 3.22)
project(g1_moveit_config)

find_package(ament_cmake REQUIRED)

# Install directories
install(DIRECTORY launch DESTINATION share/${PROJECT_NAME})
install(DIRECTORY config DESTINATION share/${PROJECT_NAME})
install(DIRECTORY urdf DESTINATION share/${PROJECT_NAME})

ament_package()
