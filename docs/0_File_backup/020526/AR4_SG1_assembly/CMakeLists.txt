cmake_minimum_required(VERSION 3.5)

project(AR4_SG1_assembly)

find_package(ament_cmake REQUIRED)

include(GNUInstallDirs)

install(DIRECTORY config meshes urdf launch
	DESTINATION share/${PROJECT_NAME}
)

ament_package()
