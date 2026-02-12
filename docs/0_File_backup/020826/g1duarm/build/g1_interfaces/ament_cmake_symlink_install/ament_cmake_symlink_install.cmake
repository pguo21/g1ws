# generated from
# ament_cmake_core/cmake/symlink_install/ament_cmake_symlink_install.cmake.in

# create empty symlink install manifest before starting install step
file(WRITE "${CMAKE_CURRENT_BINARY_DIR}/symlink_install_manifest.txt")

#
# Reimplement CMake install(DIRECTORY) command to use symlinks instead of
# copying resources.
#
# :param cmake_current_source_dir: The CMAKE_CURRENT_SOURCE_DIR when install
#   was invoked
# :type cmake_current_source_dir: string
# :param ARGN: the same arguments as the CMake install command.
# :type ARGN: various
#
function(ament_cmake_symlink_install_directory cmake_current_source_dir)
  cmake_parse_arguments(ARG "OPTIONAL" "DESTINATION" "DIRECTORY;PATTERN;PATTERN_EXCLUDE" ${ARGN})
  if(ARG_UNPARSED_ARGUMENTS)
    message(FATAL_ERROR "ament_cmake_symlink_install_directory() called with "
      "unused/unsupported arguments: ${ARG_UNPARSED_ARGUMENTS}")
  endif()

  # make destination absolute path and ensure that it exists
  if(NOT IS_ABSOLUTE "${ARG_DESTINATION}")
    set(ARG_DESTINATION "/home/ntu/g1ws/unitree_ros2/g1duarm/install/g1_interfaces/${ARG_DESTINATION}")
  endif()
  if(NOT EXISTS "${ARG_DESTINATION}")
    file(MAKE_DIRECTORY "${ARG_DESTINATION}")
  endif()

  # default pattern to include
  if(NOT ARG_PATTERN)
    set(ARG_PATTERN "*")
  endif()

  # iterate over directories
  foreach(dir ${ARG_DIRECTORY})
    # make dir an absolute path
    if(NOT IS_ABSOLUTE "${dir}")
      set(dir "${cmake_current_source_dir}/${dir}")
    endif()

    if(EXISTS "${dir}")
      # if directory has no trailing slash
      # append folder name to destination
      set(destination "${ARG_DESTINATION}")
      string(LENGTH "${dir}" length)
      math(EXPR offset "${length} - 1")
      string(SUBSTRING "${dir}" ${offset} 1 dir_last_char)
      if(NOT dir_last_char STREQUAL "/")
        get_filename_component(destination_name "${dir}" NAME)
        set(destination "${destination}/${destination_name}")
      else()
        # remove trailing slash
        string(SUBSTRING "${dir}" 0 ${offset} dir)
      endif()

      # glob recursive files
      set(relative_files "")
      foreach(pattern ${ARG_PATTERN})
        file(
          GLOB_RECURSE
          include_files
          RELATIVE "${dir}"
          "${dir}/${pattern}"
        )
        if(NOT include_files STREQUAL "")
          list(APPEND relative_files ${include_files})
        endif()
      endforeach()
      foreach(pattern ${ARG_PATTERN_EXCLUDE})
        file(
          GLOB_RECURSE
          exclude_files
          RELATIVE "${dir}"
          "${dir}/${pattern}"
        )
        if(NOT exclude_files STREQUAL "")
          list(REMOVE_ITEM relative_files ${exclude_files})
        endif()
      endforeach()
      list(SORT relative_files)

      foreach(relative_file ${relative_files})
        set(absolute_file "${dir}/${relative_file}")
        # determine link name for file including destination path
        set(symlink "${destination}/${relative_file}")

        # ensure that destination exists
        get_filename_component(symlink_dir "${symlink}" PATH)
        if(NOT EXISTS "${symlink_dir}")
          file(MAKE_DIRECTORY "${symlink_dir}")
        endif()

        _ament_cmake_symlink_install_create_symlink("${absolute_file}" "${symlink}")
      endforeach()
    else()
      if(NOT ARG_OPTIONAL)
        message(FATAL_ERROR
          "ament_cmake_symlink_install_directory() can't find '${dir}'")
      endif()
    endif()
  endforeach()
endfunction()

#
# Reimplement CMake install(FILES) command to use symlinks instead of copying
# resources.
#
# :param cmake_current_source_dir: The CMAKE_CURRENT_SOURCE_DIR when install
#   was invoked
# :type cmake_current_source_dir: string
# :param ARGN: the same arguments as the CMake install command.
# :type ARGN: various
#
function(ament_cmake_symlink_install_files cmake_current_source_dir)
  cmake_parse_arguments(ARG "OPTIONAL" "DESTINATION;RENAME" "FILES" ${ARGN})
  if(ARG_UNPARSED_ARGUMENTS)
    message(FATAL_ERROR "ament_cmake_symlink_install_files() called with "
      "unused/unsupported arguments: ${ARG_UNPARSED_ARGUMENTS}")
  endif()

  # make destination an absolute path and ensure that it exists
  if(NOT IS_ABSOLUTE "${ARG_DESTINATION}")
    set(ARG_DESTINATION "/home/ntu/g1ws/unitree_ros2/g1duarm/install/g1_interfaces/${ARG_DESTINATION}")
  endif()
  if(NOT EXISTS "${ARG_DESTINATION}")
    file(MAKE_DIRECTORY "${ARG_DESTINATION}")
  endif()

  if(ARG_RENAME)
    list(LENGTH ARG_FILES file_count)
    if(NOT file_count EQUAL 1)
    message(FATAL_ERROR "ament_cmake_symlink_install_files() called with "
      "RENAME argument but not with a single file")
    endif()
  endif()

  # iterate over files
  foreach(file ${ARG_FILES})
    # make file an absolute path
    if(NOT IS_ABSOLUTE "${file}")
      set(file "${cmake_current_source_dir}/${file}")
    endif()

    if(EXISTS "${file}")
      # determine link name for file including destination path
      get_filename_component(filename "${file}" NAME)
      if(NOT ARG_RENAME)
        set(symlink "${ARG_DESTINATION}/${filename}")
      else()
        set(symlink "${ARG_DESTINATION}/${ARG_RENAME}")
      endif()
      _ament_cmake_symlink_install_create_symlink("${file}" "${symlink}")
    else()
      if(NOT ARG_OPTIONAL)
        message(FATAL_ERROR
          "ament_cmake_symlink_install_files() can't find '${file}'")
      endif()
    endif()
  endforeach()
endfunction()

#
# Reimplement CMake install(PROGRAMS) command to use symlinks instead of copying
# resources.
#
# :param cmake_current_source_dir: The CMAKE_CURRENT_SOURCE_DIR when install
#   was invoked
# :type cmake_current_source_dir: string
# :param ARGN: the same arguments as the CMake install command.
# :type ARGN: various
#
function(ament_cmake_symlink_install_programs cmake_current_source_dir)
  cmake_parse_arguments(ARG "OPTIONAL" "DESTINATION" "PROGRAMS" ${ARGN})
  if(ARG_UNPARSED_ARGUMENTS)
    message(FATAL_ERROR "ament_cmake_symlink_install_programs() called with "
      "unused/unsupported arguments: ${ARG_UNPARSED_ARGUMENTS}")
  endif()

  # make destination an absolute path and ensure that it exists
  if(NOT IS_ABSOLUTE "${ARG_DESTINATION}")
    set(ARG_DESTINATION "/home/ntu/g1ws/unitree_ros2/g1duarm/install/g1_interfaces/${ARG_DESTINATION}")
  endif()
  if(NOT EXISTS "${ARG_DESTINATION}")
    file(MAKE_DIRECTORY "${ARG_DESTINATION}")
  endif()

  # iterate over programs
  foreach(file ${ARG_PROGRAMS})
    # make file an absolute path
    if(NOT IS_ABSOLUTE "${file}")
      set(file "${cmake_current_source_dir}/${file}")
    endif()

    if(EXISTS "${file}")
      # determine link name for file including destination path
      get_filename_component(filename "${file}" NAME)
      set(symlink "${ARG_DESTINATION}/${filename}")
      _ament_cmake_symlink_install_create_symlink("${file}" "${symlink}")
    else()
      if(NOT ARG_OPTIONAL)
        message(FATAL_ERROR
          "ament_cmake_symlink_install_programs() can't find '${file}'")
      endif()
    endif()
  endforeach()
endfunction()

#
# Reimplement CMake install(TARGETS) command to use symlinks instead of copying
# resources.
#
# :param TARGET_FILES: the absolute files, replacing the name of targets passed
#   in as TARGETS
# :type TARGET_FILES: list of files
# :param ARGN: the same arguments as the CMake install command except that
#   keywords identifying the kind of type and the DESTINATION keyword must be
#   joined with an underscore, e.g. ARCHIVE_DESTINATION.
# :type ARGN: various
#
function(ament_cmake_symlink_install_targets)
  cmake_parse_arguments(ARG "OPTIONAL" "ARCHIVE_DESTINATION;DESTINATION;LIBRARY_DESTINATION;RUNTIME_DESTINATION"
    "TARGETS;TARGET_FILES" ${ARGN})
  if(ARG_UNPARSED_ARGUMENTS)
    message(FATAL_ERROR "ament_cmake_symlink_install_targets() called with "
      "unused/unsupported arguments: ${ARG_UNPARSED_ARGUMENTS}")
  endif()

  # iterate over target files
  foreach(file ${ARG_TARGET_FILES})
    if(NOT IS_ABSOLUTE "${file}")
      message(FATAL_ERROR "ament_cmake_symlink_install_targets() target file "
        "'${file}' must be an absolute path")
    endif()

    # determine destination of file based on extension
    set(destination "")
    get_filename_component(fileext "${file}" EXT)
    if(fileext STREQUAL ".a" OR fileext STREQUAL ".lib")
      set(destination "${ARG_ARCHIVE_DESTINATION}")
    elseif(fileext STREQUAL ".dylib" OR fileext MATCHES "\\.so(\\.[0-9]+)?(\\.[0-9]+)?(\\.[0-9]+)?$")
      set(destination "${ARG_LIBRARY_DESTINATION}")
    elseif(fileext STREQUAL "" OR fileext STREQUAL ".dll" OR fileext STREQUAL ".exe")
      set(destination "${ARG_RUNTIME_DESTINATION}")
    endif()
    if(destination STREQUAL "")
      set(destination "${ARG_DESTINATION}")
    endif()

    # make destination an absolute path and ensure that it exists
    if(NOT IS_ABSOLUTE "${destination}")
      set(destination "/home/ntu/g1ws/unitree_ros2/g1duarm/install/g1_interfaces/${destination}")
    endif()
    if(NOT EXISTS "${destination}")
      file(MAKE_DIRECTORY "${destination}")
    endif()

    if(EXISTS "${file}")
      # determine link name for file including destination path
      get_filename_component(filename "${file}" NAME)
      set(symlink "${destination}/${filename}")
      _ament_cmake_symlink_install_create_symlink("${file}" "${symlink}")
    else()
      if(NOT ARG_OPTIONAL)
        message(FATAL_ERROR
          "ament_cmake_symlink_install_targets() can't find '${file}'")
      endif()
    endif()
  endforeach()
endfunction()

function(_ament_cmake_symlink_install_create_symlink absolute_file symlink)
  # register symlink for being removed during install step
  file(APPEND "${CMAKE_CURRENT_BINARY_DIR}/symlink_install_manifest.txt"
    "${symlink}\n")

  # avoid any work if correct symlink is already in place
  if(EXISTS "${symlink}" AND IS_SYMLINK "${symlink}")
    get_filename_component(destination "${symlink}" REALPATH)
    get_filename_component(real_absolute_file "${absolute_file}" REALPATH)
    if(destination STREQUAL real_absolute_file)
      message(STATUS "Up-to-date symlink: ${symlink}")
      return()
    endif()
  endif()

  message(STATUS "Symlinking: ${symlink}")
  if(EXISTS "${symlink}" OR IS_SYMLINK "${symlink}")
    file(REMOVE "${symlink}")
  endif()

  execute_process(
    COMMAND "/home/ntu/.local/lib/python3.10/site-packages/cmake/data/bin/cmake" "-E" "create_symlink"
      "${absolute_file}"
      "${symlink}"
  )
  # the CMake command does not provide a return code so check manually
  if(NOT EXISTS "${symlink}" OR NOT IS_SYMLINK "${symlink}")
    get_filename_component(destination "${symlink}" REALPATH)
    message(FATAL_ERROR
      "Could not create symlink '${symlink}' pointing to '${absolute_file}'")
  endif()
endfunction()

# end of template

message(STATUS "Execute custom install script")

# begin of custom install code

# install(FILES "/home/ntu/g1ws/unitree_ros2/g1duarm/build/g1_interfaces/ament_cmake_index/share/ament_index/resource_index/rosidl_interfaces/g1_interfaces" "DESTINATION" "share/ament_index/resource_index/rosidl_interfaces")
ament_cmake_symlink_install_files("/home/ntu/g1ws/unitree_ros2/g1duarm/src/g1_interfaces/g1_interfaces" FILES "/home/ntu/g1ws/unitree_ros2/g1duarm/build/g1_interfaces/ament_cmake_index/share/ament_index/resource_index/rosidl_interfaces/g1_interfaces" "DESTINATION" "share/ament_index/resource_index/rosidl_interfaces")

# install(DIRECTORY "/home/ntu/g1ws/unitree_ros2/g1duarm/build/g1_interfaces/rosidl_generator_c/g1_interfaces/" "DESTINATION" "include/g1_interfaces/g1_interfaces" "PATTERN" "*.h")
ament_cmake_symlink_install_directory("/home/ntu/g1ws/unitree_ros2/g1duarm/src/g1_interfaces/g1_interfaces" DIRECTORY "/home/ntu/g1ws/unitree_ros2/g1duarm/build/g1_interfaces/rosidl_generator_c/g1_interfaces/" "DESTINATION" "include/g1_interfaces/g1_interfaces" "PATTERN" "*.h")

# install(FILES "/opt/ros/humble/lib/python3.10/site-packages/ament_package/template/environment_hook/library_path.sh" "DESTINATION" "share/g1_interfaces/environment")
ament_cmake_symlink_install_files("/home/ntu/g1ws/unitree_ros2/g1duarm/src/g1_interfaces/g1_interfaces" FILES "/opt/ros/humble/lib/python3.10/site-packages/ament_package/template/environment_hook/library_path.sh" "DESTINATION" "share/g1_interfaces/environment")

# install(FILES "/home/ntu/g1ws/unitree_ros2/g1duarm/build/g1_interfaces/ament_cmake_environment_hooks/library_path.dsv" "DESTINATION" "share/g1_interfaces/environment")
ament_cmake_symlink_install_files("/home/ntu/g1ws/unitree_ros2/g1duarm/src/g1_interfaces/g1_interfaces" FILES "/home/ntu/g1ws/unitree_ros2/g1duarm/build/g1_interfaces/ament_cmake_environment_hooks/library_path.dsv" "DESTINATION" "share/g1_interfaces/environment")

# install(DIRECTORY "/home/ntu/g1ws/unitree_ros2/g1duarm/build/g1_interfaces/rosidl_typesupport_fastrtps_c/g1_interfaces/" "DESTINATION" "include/g1_interfaces/g1_interfaces" "PATTERN_EXCLUDE" "*.cpp")
ament_cmake_symlink_install_directory("/home/ntu/g1ws/unitree_ros2/g1duarm/src/g1_interfaces/g1_interfaces" DIRECTORY "/home/ntu/g1ws/unitree_ros2/g1duarm/build/g1_interfaces/rosidl_typesupport_fastrtps_c/g1_interfaces/" "DESTINATION" "include/g1_interfaces/g1_interfaces" "PATTERN_EXCLUDE" "*.cpp")

# install(DIRECTORY "/home/ntu/g1ws/unitree_ros2/g1duarm/build/g1_interfaces/rosidl_typesupport_introspection_c/g1_interfaces/" "DESTINATION" "include/g1_interfaces/g1_interfaces" "PATTERN" "*.h")
ament_cmake_symlink_install_directory("/home/ntu/g1ws/unitree_ros2/g1duarm/src/g1_interfaces/g1_interfaces" DIRECTORY "/home/ntu/g1ws/unitree_ros2/g1duarm/build/g1_interfaces/rosidl_typesupport_introspection_c/g1_interfaces/" "DESTINATION" "include/g1_interfaces/g1_interfaces" "PATTERN" "*.h")

# install(DIRECTORY "/home/ntu/g1ws/unitree_ros2/g1duarm/build/g1_interfaces/rosidl_generator_cpp/g1_interfaces/" "DESTINATION" "include/g1_interfaces/g1_interfaces" "PATTERN" "*.hpp")
ament_cmake_symlink_install_directory("/home/ntu/g1ws/unitree_ros2/g1duarm/src/g1_interfaces/g1_interfaces" DIRECTORY "/home/ntu/g1ws/unitree_ros2/g1duarm/build/g1_interfaces/rosidl_generator_cpp/g1_interfaces/" "DESTINATION" "include/g1_interfaces/g1_interfaces" "PATTERN" "*.hpp")

# install(DIRECTORY "/home/ntu/g1ws/unitree_ros2/g1duarm/build/g1_interfaces/rosidl_typesupport_fastrtps_cpp/g1_interfaces/" "DESTINATION" "include/g1_interfaces/g1_interfaces" "PATTERN_EXCLUDE" "*.cpp")
ament_cmake_symlink_install_directory("/home/ntu/g1ws/unitree_ros2/g1duarm/src/g1_interfaces/g1_interfaces" DIRECTORY "/home/ntu/g1ws/unitree_ros2/g1duarm/build/g1_interfaces/rosidl_typesupport_fastrtps_cpp/g1_interfaces/" "DESTINATION" "include/g1_interfaces/g1_interfaces" "PATTERN_EXCLUDE" "*.cpp")

# install(DIRECTORY "/home/ntu/g1ws/unitree_ros2/g1duarm/build/g1_interfaces/rosidl_typesupport_introspection_cpp/g1_interfaces/" "DESTINATION" "include/g1_interfaces/g1_interfaces" "PATTERN" "*.hpp")
ament_cmake_symlink_install_directory("/home/ntu/g1ws/unitree_ros2/g1duarm/src/g1_interfaces/g1_interfaces" DIRECTORY "/home/ntu/g1ws/unitree_ros2/g1duarm/build/g1_interfaces/rosidl_typesupport_introspection_cpp/g1_interfaces/" "DESTINATION" "include/g1_interfaces/g1_interfaces" "PATTERN" "*.hpp")

# install(FILES "/home/ntu/g1ws/unitree_ros2/g1duarm/build/g1_interfaces/ament_cmake_environment_hooks/pythonpath.sh" "DESTINATION" "share/g1_interfaces/environment")
ament_cmake_symlink_install_files("/home/ntu/g1ws/unitree_ros2/g1duarm/src/g1_interfaces/g1_interfaces" FILES "/home/ntu/g1ws/unitree_ros2/g1duarm/build/g1_interfaces/ament_cmake_environment_hooks/pythonpath.sh" "DESTINATION" "share/g1_interfaces/environment")

# install(FILES "/home/ntu/g1ws/unitree_ros2/g1duarm/build/g1_interfaces/ament_cmake_environment_hooks/pythonpath.dsv" "DESTINATION" "share/g1_interfaces/environment")
ament_cmake_symlink_install_files("/home/ntu/g1ws/unitree_ros2/g1duarm/src/g1_interfaces/g1_interfaces" FILES "/home/ntu/g1ws/unitree_ros2/g1duarm/build/g1_interfaces/ament_cmake_environment_hooks/pythonpath.dsv" "DESTINATION" "share/g1_interfaces/environment")

# install(DIRECTORY "/home/ntu/g1ws/unitree_ros2/g1duarm/build/g1_interfaces/ament_cmake_python/g1_interfaces/g1_interfaces.egg-info/" "DESTINATION" "local/lib/python3.10/dist-packages/g1_interfaces-0.0.0-py3.10.egg-info")
ament_cmake_symlink_install_directory("/home/ntu/g1ws/unitree_ros2/g1duarm/src/g1_interfaces/g1_interfaces" DIRECTORY "/home/ntu/g1ws/unitree_ros2/g1duarm/build/g1_interfaces/ament_cmake_python/g1_interfaces/g1_interfaces.egg-info/" "DESTINATION" "local/lib/python3.10/dist-packages/g1_interfaces-0.0.0-py3.10.egg-info")

# install(DIRECTORY "/home/ntu/g1ws/unitree_ros2/g1duarm/build/g1_interfaces/rosidl_generator_py/g1_interfaces/" "DESTINATION" "local/lib/python3.10/dist-packages/g1_interfaces" "PATTERN_EXCLUDE" "*.pyc" "PATTERN_EXCLUDE" "__pycache__")
ament_cmake_symlink_install_directory("/home/ntu/g1ws/unitree_ros2/g1duarm/src/g1_interfaces/g1_interfaces" DIRECTORY "/home/ntu/g1ws/unitree_ros2/g1duarm/build/g1_interfaces/rosidl_generator_py/g1_interfaces/" "DESTINATION" "local/lib/python3.10/dist-packages/g1_interfaces" "PATTERN_EXCLUDE" "*.pyc" "PATTERN_EXCLUDE" "__pycache__")

# install("TARGETS" "g1_interfaces__rosidl_typesupport_fastrtps_c__pyext" "DESTINATION" "local/lib/python3.10/dist-packages/g1_interfaces")
include("/home/ntu/g1ws/unitree_ros2/g1duarm/build/g1_interfaces/ament_cmake_symlink_install_targets_0_${CMAKE_INSTALL_CONFIG_NAME}.cmake")

# install("TARGETS" "g1_interfaces__rosidl_typesupport_introspection_c__pyext" "DESTINATION" "local/lib/python3.10/dist-packages/g1_interfaces")
include("/home/ntu/g1ws/unitree_ros2/g1duarm/build/g1_interfaces/ament_cmake_symlink_install_targets_1_${CMAKE_INSTALL_CONFIG_NAME}.cmake")

# install("TARGETS" "g1_interfaces__rosidl_typesupport_c__pyext" "DESTINATION" "local/lib/python3.10/dist-packages/g1_interfaces")
include("/home/ntu/g1ws/unitree_ros2/g1duarm/build/g1_interfaces/ament_cmake_symlink_install_targets_2_${CMAKE_INSTALL_CONFIG_NAME}.cmake")

# install(FILES "/home/ntu/g1ws/unitree_ros2/g1duarm/build/g1_interfaces/rosidl_adapter/g1_interfaces/msg/ObjectClass.idl" "DESTINATION" "share/g1_interfaces/msg")
ament_cmake_symlink_install_files("/home/ntu/g1ws/unitree_ros2/g1duarm/src/g1_interfaces/g1_interfaces" FILES "/home/ntu/g1ws/unitree_ros2/g1duarm/build/g1_interfaces/rosidl_adapter/g1_interfaces/msg/ObjectClass.idl" "DESTINATION" "share/g1_interfaces/msg")

# install(FILES "/home/ntu/g1ws/unitree_ros2/g1duarm/build/g1_interfaces/rosidl_adapter/g1_interfaces/msg/ObjectInfo.idl" "DESTINATION" "share/g1_interfaces/msg")
ament_cmake_symlink_install_files("/home/ntu/g1ws/unitree_ros2/g1duarm/src/g1_interfaces/g1_interfaces" FILES "/home/ntu/g1ws/unitree_ros2/g1duarm/build/g1_interfaces/rosidl_adapter/g1_interfaces/msg/ObjectInfo.idl" "DESTINATION" "share/g1_interfaces/msg")

# install(FILES "/home/ntu/g1ws/unitree_ros2/g1duarm/build/g1_interfaces/rosidl_adapter/g1_interfaces/msg/ActionInfo.idl" "DESTINATION" "share/g1_interfaces/msg")
ament_cmake_symlink_install_files("/home/ntu/g1ws/unitree_ros2/g1duarm/src/g1_interfaces/g1_interfaces" FILES "/home/ntu/g1ws/unitree_ros2/g1duarm/build/g1_interfaces/rosidl_adapter/g1_interfaces/msg/ActionInfo.idl" "DESTINATION" "share/g1_interfaces/msg")

# install(FILES "/home/ntu/g1ws/unitree_ros2/g1duarm/build/g1_interfaces/rosidl_adapter/g1_interfaces/msg/ActionComp.idl" "DESTINATION" "share/g1_interfaces/msg")
ament_cmake_symlink_install_files("/home/ntu/g1ws/unitree_ros2/g1duarm/src/g1_interfaces/g1_interfaces" FILES "/home/ntu/g1ws/unitree_ros2/g1duarm/build/g1_interfaces/rosidl_adapter/g1_interfaces/msg/ActionComp.idl" "DESTINATION" "share/g1_interfaces/msg")

# install(FILES "/home/ntu/g1ws/unitree_ros2/g1duarm/build/g1_interfaces/rosidl_adapter/g1_interfaces/msg/ErrMsg.idl" "DESTINATION" "share/g1_interfaces/msg")
ament_cmake_symlink_install_files("/home/ntu/g1ws/unitree_ros2/g1duarm/src/g1_interfaces/g1_interfaces" FILES "/home/ntu/g1ws/unitree_ros2/g1duarm/build/g1_interfaces/rosidl_adapter/g1_interfaces/msg/ErrMsg.idl" "DESTINATION" "share/g1_interfaces/msg")

# install(FILES "/home/ntu/g1ws/unitree_ros2/g1duarm/build/g1_interfaces/rosidl_adapter/g1_interfaces/msg/ArmStatus.idl" "DESTINATION" "share/g1_interfaces/msg")
ament_cmake_symlink_install_files("/home/ntu/g1ws/unitree_ros2/g1duarm/src/g1_interfaces/g1_interfaces" FILES "/home/ntu/g1ws/unitree_ros2/g1duarm/build/g1_interfaces/rosidl_adapter/g1_interfaces/msg/ArmStatus.idl" "DESTINATION" "share/g1_interfaces/msg")

# install(FILES "/home/ntu/g1ws/unitree_ros2/g1duarm/build/g1_interfaces/rosidl_adapter/g1_interfaces/msg/ArmStates.idl" "DESTINATION" "share/g1_interfaces/msg")
ament_cmake_symlink_install_files("/home/ntu/g1ws/unitree_ros2/g1duarm/src/g1_interfaces/g1_interfaces" FILES "/home/ntu/g1ws/unitree_ros2/g1duarm/build/g1_interfaces/rosidl_adapter/g1_interfaces/msg/ArmStates.idl" "DESTINATION" "share/g1_interfaces/msg")

# install(FILES "/home/ntu/g1ws/unitree_ros2/g1duarm/build/g1_interfaces/rosidl_adapter/g1_interfaces/msg/GraspCOMP.idl" "DESTINATION" "share/g1_interfaces/msg")
ament_cmake_symlink_install_files("/home/ntu/g1ws/unitree_ros2/g1duarm/src/g1_interfaces/g1_interfaces" FILES "/home/ntu/g1ws/unitree_ros2/g1duarm/build/g1_interfaces/rosidl_adapter/g1_interfaces/msg/GraspCOMP.idl" "DESTINATION" "share/g1_interfaces/msg")

# install(FILES "/home/ntu/g1ws/unitree_ros2/g1duarm/build/g1_interfaces/rosidl_adapter/g1_interfaces/msg/PlaceCOMP.idl" "DESTINATION" "share/g1_interfaces/msg")
ament_cmake_symlink_install_files("/home/ntu/g1ws/unitree_ros2/g1duarm/src/g1_interfaces/g1_interfaces" FILES "/home/ntu/g1ws/unitree_ros2/g1duarm/build/g1_interfaces/rosidl_adapter/g1_interfaces/msg/PlaceCOMP.idl" "DESTINATION" "share/g1_interfaces/msg")

# install(FILES "/home/ntu/g1ws/unitree_ros2/g1duarm/build/g1_interfaces/rosidl_adapter/g1_interfaces/msg/GraspPose.idl" "DESTINATION" "share/g1_interfaces/msg")
ament_cmake_symlink_install_files("/home/ntu/g1ws/unitree_ros2/g1duarm/src/g1_interfaces/g1_interfaces" FILES "/home/ntu/g1ws/unitree_ros2/g1duarm/build/g1_interfaces/rosidl_adapter/g1_interfaces/msg/GraspPose.idl" "DESTINATION" "share/g1_interfaces/msg")

# install(FILES "/home/ntu/g1ws/unitree_ros2/g1duarm/build/g1_interfaces/rosidl_adapter/g1_interfaces/msg/PlacePose.idl" "DESTINATION" "share/g1_interfaces/msg")
ament_cmake_symlink_install_files("/home/ntu/g1ws/unitree_ros2/g1duarm/src/g1_interfaces/g1_interfaces" FILES "/home/ntu/g1ws/unitree_ros2/g1duarm/build/g1_interfaces/rosidl_adapter/g1_interfaces/msg/PlacePose.idl" "DESTINATION" "share/g1_interfaces/msg")

# install(FILES "/home/ntu/g1ws/unitree_ros2/g1duarm/build/g1_interfaces/rosidl_adapter/g1_interfaces/msg/JointQuantity.idl" "DESTINATION" "share/g1_interfaces/msg")
ament_cmake_symlink_install_files("/home/ntu/g1ws/unitree_ros2/g1duarm/src/g1_interfaces/g1_interfaces" FILES "/home/ntu/g1ws/unitree_ros2/g1duarm/build/g1_interfaces/rosidl_adapter/g1_interfaces/msg/JointQuantity.idl" "DESTINATION" "share/g1_interfaces/msg")

# install(FILES "/home/ntu/g1ws/unitree_ros2/g1duarm/build/g1_interfaces/rosidl_adapter/g1_interfaces/msg/TrajPoint.idl" "DESTINATION" "share/g1_interfaces/msg")
ament_cmake_symlink_install_files("/home/ntu/g1ws/unitree_ros2/g1duarm/src/g1_interfaces/g1_interfaces" FILES "/home/ntu/g1ws/unitree_ros2/g1duarm/build/g1_interfaces/rosidl_adapter/g1_interfaces/msg/TrajPoint.idl" "DESTINATION" "share/g1_interfaces/msg")

# install(FILES "/home/ntu/g1ws/unitree_ros2/g1duarm/build/g1_interfaces/rosidl_adapter/g1_interfaces/msg/TrajData.idl" "DESTINATION" "share/g1_interfaces/msg")
ament_cmake_symlink_install_files("/home/ntu/g1ws/unitree_ros2/g1duarm/src/g1_interfaces/g1_interfaces" FILES "/home/ntu/g1ws/unitree_ros2/g1duarm/build/g1_interfaces/rosidl_adapter/g1_interfaces/msg/TrajData.idl" "DESTINATION" "share/g1_interfaces/msg")

# install(FILES "/home/ntu/g1ws/unitree_ros2/g1duarm/build/g1_interfaces/rosidl_adapter/g1_interfaces/msg/TrajSegment.idl" "DESTINATION" "share/g1_interfaces/msg")
ament_cmake_symlink_install_files("/home/ntu/g1ws/unitree_ros2/g1duarm/src/g1_interfaces/g1_interfaces" FILES "/home/ntu/g1ws/unitree_ros2/g1duarm/build/g1_interfaces/rosidl_adapter/g1_interfaces/msg/TrajSegment.idl" "DESTINATION" "share/g1_interfaces/msg")

# install(FILES "/home/ntu/g1ws/unitree_ros2/g1duarm/build/g1_interfaces/rosidl_adapter/g1_interfaces/msg/TrajInfo.idl" "DESTINATION" "share/g1_interfaces/msg")
ament_cmake_symlink_install_files("/home/ntu/g1ws/unitree_ros2/g1duarm/src/g1_interfaces/g1_interfaces" FILES "/home/ntu/g1ws/unitree_ros2/g1duarm/build/g1_interfaces/rosidl_adapter/g1_interfaces/msg/TrajInfo.idl" "DESTINATION" "share/g1_interfaces/msg")

# install(FILES "/home/ntu/g1ws/unitree_ros2/g1duarm/build/g1_interfaces/rosidl_adapter/g1_interfaces/msg/TrajComp.idl" "DESTINATION" "share/g1_interfaces/msg")
ament_cmake_symlink_install_files("/home/ntu/g1ws/unitree_ros2/g1duarm/src/g1_interfaces/g1_interfaces" FILES "/home/ntu/g1ws/unitree_ros2/g1duarm/build/g1_interfaces/rosidl_adapter/g1_interfaces/msg/TrajComp.idl" "DESTINATION" "share/g1_interfaces/msg")

# install(FILES "/home/ntu/g1ws/unitree_ros2/g1duarm/build/g1_interfaces/rosidl_adapter/g1_interfaces/msg/TrajStatus.idl" "DESTINATION" "share/g1_interfaces/msg")
ament_cmake_symlink_install_files("/home/ntu/g1ws/unitree_ros2/g1duarm/src/g1_interfaces/g1_interfaces" FILES "/home/ntu/g1ws/unitree_ros2/g1duarm/build/g1_interfaces/rosidl_adapter/g1_interfaces/msg/TrajStatus.idl" "DESTINATION" "share/g1_interfaces/msg")

# install(FILES "/home/ntu/g1ws/unitree_ros2/g1duarm/build/g1_interfaces/rosidl_adapter/g1_interfaces/msg/IKJointsData.idl" "DESTINATION" "share/g1_interfaces/msg")
ament_cmake_symlink_install_files("/home/ntu/g1ws/unitree_ros2/g1duarm/src/g1_interfaces/g1_interfaces" FILES "/home/ntu/g1ws/unitree_ros2/g1duarm/build/g1_interfaces/rosidl_adapter/g1_interfaces/msg/IKJointsData.idl" "DESTINATION" "share/g1_interfaces/msg")

# install(FILES "/home/ntu/g1ws/unitree_ros2/g1duarm/build/g1_interfaces/rosidl_adapter/g1_interfaces/msg/IKJointsComp.idl" "DESTINATION" "share/g1_interfaces/msg")
ament_cmake_symlink_install_files("/home/ntu/g1ws/unitree_ros2/g1duarm/src/g1_interfaces/g1_interfaces" FILES "/home/ntu/g1ws/unitree_ros2/g1duarm/build/g1_interfaces/rosidl_adapter/g1_interfaces/msg/IKJointsComp.idl" "DESTINATION" "share/g1_interfaces/msg")

# install(FILES "/home/ntu/g1ws/unitree_ros2/g1duarm/build/g1_interfaces/rosidl_adapter/g1_interfaces/msg/GraspTarget.idl" "DESTINATION" "share/g1_interfaces/msg")
ament_cmake_symlink_install_files("/home/ntu/g1ws/unitree_ros2/g1duarm/src/g1_interfaces/g1_interfaces" FILES "/home/ntu/g1ws/unitree_ros2/g1duarm/build/g1_interfaces/rosidl_adapter/g1_interfaces/msg/GraspTarget.idl" "DESTINATION" "share/g1_interfaces/msg")

# install(FILES "/home/ntu/g1ws/unitree_ros2/g1duarm/build/g1_interfaces/rosidl_adapter/g1_interfaces/msg/PlaceTarget.idl" "DESTINATION" "share/g1_interfaces/msg")
ament_cmake_symlink_install_files("/home/ntu/g1ws/unitree_ros2/g1duarm/src/g1_interfaces/g1_interfaces" FILES "/home/ntu/g1ws/unitree_ros2/g1duarm/build/g1_interfaces/rosidl_adapter/g1_interfaces/msg/PlaceTarget.idl" "DESTINATION" "share/g1_interfaces/msg")

# install(FILES "/home/ntu/g1ws/unitree_ros2/g1duarm/build/g1_interfaces/rosidl_adapter/g1_interfaces/msg/PlanTarget.idl" "DESTINATION" "share/g1_interfaces/msg")
ament_cmake_symlink_install_files("/home/ntu/g1ws/unitree_ros2/g1duarm/src/g1_interfaces/g1_interfaces" FILES "/home/ntu/g1ws/unitree_ros2/g1duarm/build/g1_interfaces/rosidl_adapter/g1_interfaces/msg/PlanTarget.idl" "DESTINATION" "share/g1_interfaces/msg")

# install(FILES "/home/ntu/g1ws/unitree_ros2/g1duarm/build/g1_interfaces/rosidl_adapter/g1_interfaces/msg/PlanTargets.idl" "DESTINATION" "share/g1_interfaces/msg")
ament_cmake_symlink_install_files("/home/ntu/g1ws/unitree_ros2/g1duarm/src/g1_interfaces/g1_interfaces" FILES "/home/ntu/g1ws/unitree_ros2/g1duarm/build/g1_interfaces/rosidl_adapter/g1_interfaces/msg/PlanTargets.idl" "DESTINATION" "share/g1_interfaces/msg")

# install(FILES "/home/ntu/g1ws/unitree_ros2/g1duarm/build/g1_interfaces/rosidl_adapter/g1_interfaces/msg/PlanStatus.idl" "DESTINATION" "share/g1_interfaces/msg")
ament_cmake_symlink_install_files("/home/ntu/g1ws/unitree_ros2/g1duarm/src/g1_interfaces/g1_interfaces" FILES "/home/ntu/g1ws/unitree_ros2/g1duarm/build/g1_interfaces/rosidl_adapter/g1_interfaces/msg/PlanStatus.idl" "DESTINATION" "share/g1_interfaces/msg")

# install(FILES "/home/ntu/g1ws/unitree_ros2/g1duarm/build/g1_interfaces/rosidl_adapter/g1_interfaces/msg/ExecuteStatus.idl" "DESTINATION" "share/g1_interfaces/msg")
ament_cmake_symlink_install_files("/home/ntu/g1ws/unitree_ros2/g1duarm/src/g1_interfaces/g1_interfaces" FILES "/home/ntu/g1ws/unitree_ros2/g1duarm/build/g1_interfaces/rosidl_adapter/g1_interfaces/msg/ExecuteStatus.idl" "DESTINATION" "share/g1_interfaces/msg")

# install(FILES "/home/ntu/g1ws/unitree_ros2/g1duarm/build/g1_interfaces/rosidl_adapter/g1_interfaces/msg/ObjectIKInfo.idl" "DESTINATION" "share/g1_interfaces/msg")
ament_cmake_symlink_install_files("/home/ntu/g1ws/unitree_ros2/g1duarm/src/g1_interfaces/g1_interfaces" FILES "/home/ntu/g1ws/unitree_ros2/g1duarm/build/g1_interfaces/rosidl_adapter/g1_interfaces/msg/ObjectIKInfo.idl" "DESTINATION" "share/g1_interfaces/msg")

# install(FILES "/home/ntu/g1ws/unitree_ros2/g1duarm/build/g1_interfaces/rosidl_adapter/g1_interfaces/msg/ObjectIKSorted.idl" "DESTINATION" "share/g1_interfaces/msg")
ament_cmake_symlink_install_files("/home/ntu/g1ws/unitree_ros2/g1duarm/src/g1_interfaces/g1_interfaces" FILES "/home/ntu/g1ws/unitree_ros2/g1duarm/build/g1_interfaces/rosidl_adapter/g1_interfaces/msg/ObjectIKSorted.idl" "DESTINATION" "share/g1_interfaces/msg")

# install(FILES "/home/ntu/g1ws/unitree_ros2/g1duarm/build/g1_interfaces/rosidl_adapter/g1_interfaces/msg/PlanMsg.idl" "DESTINATION" "share/g1_interfaces/msg")
ament_cmake_symlink_install_files("/home/ntu/g1ws/unitree_ros2/g1duarm/src/g1_interfaces/g1_interfaces" FILES "/home/ntu/g1ws/unitree_ros2/g1duarm/build/g1_interfaces/rosidl_adapter/g1_interfaces/msg/PlanMsg.idl" "DESTINATION" "share/g1_interfaces/msg")

# install(FILES "/home/ntu/g1ws/unitree_ros2/g1duarm/build/g1_interfaces/rosidl_adapter/g1_interfaces/msg/PlanMsgArr.idl" "DESTINATION" "share/g1_interfaces/msg")
ament_cmake_symlink_install_files("/home/ntu/g1ws/unitree_ros2/g1duarm/src/g1_interfaces/g1_interfaces" FILES "/home/ntu/g1ws/unitree_ros2/g1duarm/build/g1_interfaces/rosidl_adapter/g1_interfaces/msg/PlanMsgArr.idl" "DESTINATION" "share/g1_interfaces/msg")

# install(FILES "/home/ntu/g1ws/unitree_ros2/g1duarm/build/g1_interfaces/rosidl_adapter/g1_interfaces/msg/PlanOneInfo.idl" "DESTINATION" "share/g1_interfaces/msg")
ament_cmake_symlink_install_files("/home/ntu/g1ws/unitree_ros2/g1duarm/src/g1_interfaces/g1_interfaces" FILES "/home/ntu/g1ws/unitree_ros2/g1duarm/build/g1_interfaces/rosidl_adapter/g1_interfaces/msg/PlanOneInfo.idl" "DESTINATION" "share/g1_interfaces/msg")

# install(FILES "/home/ntu/g1ws/unitree_ros2/g1duarm/build/g1_interfaces/rosidl_adapter/g1_interfaces/msg/ExecuteMsg.idl" "DESTINATION" "share/g1_interfaces/msg")
ament_cmake_symlink_install_files("/home/ntu/g1ws/unitree_ros2/g1duarm/src/g1_interfaces/g1_interfaces" FILES "/home/ntu/g1ws/unitree_ros2/g1duarm/build/g1_interfaces/rosidl_adapter/g1_interfaces/msg/ExecuteMsg.idl" "DESTINATION" "share/g1_interfaces/msg")

# install(FILES "/home/ntu/g1ws/unitree_ros2/g1duarm/build/g1_interfaces/rosidl_adapter/g1_interfaces/msg/InterfaceOutput.idl" "DESTINATION" "share/g1_interfaces/msg")
ament_cmake_symlink_install_files("/home/ntu/g1ws/unitree_ros2/g1duarm/src/g1_interfaces/g1_interfaces" FILES "/home/ntu/g1ws/unitree_ros2/g1duarm/build/g1_interfaces/rosidl_adapter/g1_interfaces/msg/InterfaceOutput.idl" "DESTINATION" "share/g1_interfaces/msg")

# install(FILES "/home/ntu/g1ws/unitree_ros2/g1duarm/build/g1_interfaces/rosidl_adapter/g1_interfaces/msg/TaskStatus.idl" "DESTINATION" "share/g1_interfaces/msg")
ament_cmake_symlink_install_files("/home/ntu/g1ws/unitree_ros2/g1duarm/src/g1_interfaces/g1_interfaces" FILES "/home/ntu/g1ws/unitree_ros2/g1duarm/build/g1_interfaces/rosidl_adapter/g1_interfaces/msg/TaskStatus.idl" "DESTINATION" "share/g1_interfaces/msg")

# install(FILES "/home/ntu/g1ws/unitree_ros2/g1duarm/build/g1_interfaces/rosidl_adapter/g1_interfaces/msg/YoloGraspPose.idl" "DESTINATION" "share/g1_interfaces/msg")
ament_cmake_symlink_install_files("/home/ntu/g1ws/unitree_ros2/g1duarm/src/g1_interfaces/g1_interfaces" FILES "/home/ntu/g1ws/unitree_ros2/g1duarm/build/g1_interfaces/rosidl_adapter/g1_interfaces/msg/YoloGraspPose.idl" "DESTINATION" "share/g1_interfaces/msg")

# install(FILES "/home/ntu/g1ws/unitree_ros2/g1duarm/build/g1_interfaces/rosidl_adapter/g1_interfaces/msg/YoloGraspPoseArray.idl" "DESTINATION" "share/g1_interfaces/msg")
ament_cmake_symlink_install_files("/home/ntu/g1ws/unitree_ros2/g1duarm/src/g1_interfaces/g1_interfaces" FILES "/home/ntu/g1ws/unitree_ros2/g1duarm/build/g1_interfaces/rosidl_adapter/g1_interfaces/msg/YoloGraspPoseArray.idl" "DESTINATION" "share/g1_interfaces/msg")

# install(FILES "/home/ntu/g1ws/unitree_ros2/g1duarm/build/g1_interfaces/rosidl_adapter/g1_interfaces/srv/Back2GPState.idl" "DESTINATION" "share/g1_interfaces/srv")
ament_cmake_symlink_install_files("/home/ntu/g1ws/unitree_ros2/g1duarm/src/g1_interfaces/g1_interfaces" FILES "/home/ntu/g1ws/unitree_ros2/g1duarm/build/g1_interfaces/rosidl_adapter/g1_interfaces/srv/Back2GPState.idl" "DESTINATION" "share/g1_interfaces/srv")

# install(FILES "/home/ntu/g1ws/unitree_ros2/g1duarm/build/g1_interfaces/rosidl_adapter/g1_interfaces/srv/Back2HomeState.idl" "DESTINATION" "share/g1_interfaces/srv")
ament_cmake_symlink_install_files("/home/ntu/g1ws/unitree_ros2/g1duarm/src/g1_interfaces/g1_interfaces" FILES "/home/ntu/g1ws/unitree_ros2/g1duarm/build/g1_interfaces/rosidl_adapter/g1_interfaces/srv/Back2HomeState.idl" "DESTINATION" "share/g1_interfaces/srv")

# install(FILES "/home/ntu/g1ws/unitree_ros2/g1duarm/build/g1_interfaces/rosidl_adapter/g1_interfaces/action/StrategyTask.idl" "DESTINATION" "share/g1_interfaces/action")
ament_cmake_symlink_install_files("/home/ntu/g1ws/unitree_ros2/g1duarm/src/g1_interfaces/g1_interfaces" FILES "/home/ntu/g1ws/unitree_ros2/g1duarm/build/g1_interfaces/rosidl_adapter/g1_interfaces/action/StrategyTask.idl" "DESTINATION" "share/g1_interfaces/action")

# install(FILES "/home/ntu/g1ws/unitree_ros2/g1duarm/build/g1_interfaces/rosidl_adapter/g1_interfaces/action/PlanMotion.idl" "DESTINATION" "share/g1_interfaces/action")
ament_cmake_symlink_install_files("/home/ntu/g1ws/unitree_ros2/g1duarm/src/g1_interfaces/g1_interfaces" FILES "/home/ntu/g1ws/unitree_ros2/g1duarm/build/g1_interfaces/rosidl_adapter/g1_interfaces/action/PlanMotion.idl" "DESTINATION" "share/g1_interfaces/action")

# install(FILES "/home/ntu/g1ws/unitree_ros2/g1duarm/build/g1_interfaces/rosidl_adapter/g1_interfaces/action/ExecutionMotion.idl" "DESTINATION" "share/g1_interfaces/action")
ament_cmake_symlink_install_files("/home/ntu/g1ws/unitree_ros2/g1duarm/src/g1_interfaces/g1_interfaces" FILES "/home/ntu/g1ws/unitree_ros2/g1duarm/build/g1_interfaces/rosidl_adapter/g1_interfaces/action/ExecutionMotion.idl" "DESTINATION" "share/g1_interfaces/action")

# install(FILES "/home/ntu/g1ws/unitree_ros2/g1duarm/build/g1_interfaces/rosidl_adapter/g1_interfaces/action/LeftArm.idl" "DESTINATION" "share/g1_interfaces/action")
ament_cmake_symlink_install_files("/home/ntu/g1ws/unitree_ros2/g1duarm/src/g1_interfaces/g1_interfaces" FILES "/home/ntu/g1ws/unitree_ros2/g1duarm/build/g1_interfaces/rosidl_adapter/g1_interfaces/action/LeftArm.idl" "DESTINATION" "share/g1_interfaces/action")

# install(FILES "/home/ntu/g1ws/unitree_ros2/g1duarm/build/g1_interfaces/rosidl_adapter/g1_interfaces/action/RightArm.idl" "DESTINATION" "share/g1_interfaces/action")
ament_cmake_symlink_install_files("/home/ntu/g1ws/unitree_ros2/g1duarm/src/g1_interfaces/g1_interfaces" FILES "/home/ntu/g1ws/unitree_ros2/g1duarm/build/g1_interfaces/rosidl_adapter/g1_interfaces/action/RightArm.idl" "DESTINATION" "share/g1_interfaces/action")

# install(FILES "/home/ntu/g1ws/unitree_ros2/g1duarm/build/g1_interfaces/rosidl_adapter/g1_interfaces/action/DualArm.idl" "DESTINATION" "share/g1_interfaces/action")
ament_cmake_symlink_install_files("/home/ntu/g1ws/unitree_ros2/g1duarm/src/g1_interfaces/g1_interfaces" FILES "/home/ntu/g1ws/unitree_ros2/g1duarm/build/g1_interfaces/rosidl_adapter/g1_interfaces/action/DualArm.idl" "DESTINATION" "share/g1_interfaces/action")

# install(FILES "/home/ntu/g1ws/unitree_ros2/g1duarm/src/g1_interfaces/g1_interfaces/msg/ObjectClass.msg" "DESTINATION" "share/g1_interfaces/msg")
ament_cmake_symlink_install_files("/home/ntu/g1ws/unitree_ros2/g1duarm/src/g1_interfaces/g1_interfaces" FILES "/home/ntu/g1ws/unitree_ros2/g1duarm/src/g1_interfaces/g1_interfaces/msg/ObjectClass.msg" "DESTINATION" "share/g1_interfaces/msg")

# install(FILES "/home/ntu/g1ws/unitree_ros2/g1duarm/src/g1_interfaces/g1_interfaces/msg/ObjectInfo.msg" "DESTINATION" "share/g1_interfaces/msg")
ament_cmake_symlink_install_files("/home/ntu/g1ws/unitree_ros2/g1duarm/src/g1_interfaces/g1_interfaces" FILES "/home/ntu/g1ws/unitree_ros2/g1duarm/src/g1_interfaces/g1_interfaces/msg/ObjectInfo.msg" "DESTINATION" "share/g1_interfaces/msg")

# install(FILES "/home/ntu/g1ws/unitree_ros2/g1duarm/src/g1_interfaces/g1_interfaces/msg/ActionInfo.msg" "DESTINATION" "share/g1_interfaces/msg")
ament_cmake_symlink_install_files("/home/ntu/g1ws/unitree_ros2/g1duarm/src/g1_interfaces/g1_interfaces" FILES "/home/ntu/g1ws/unitree_ros2/g1duarm/src/g1_interfaces/g1_interfaces/msg/ActionInfo.msg" "DESTINATION" "share/g1_interfaces/msg")

# install(FILES "/home/ntu/g1ws/unitree_ros2/g1duarm/src/g1_interfaces/g1_interfaces/msg/ActionComp.msg" "DESTINATION" "share/g1_interfaces/msg")
ament_cmake_symlink_install_files("/home/ntu/g1ws/unitree_ros2/g1duarm/src/g1_interfaces/g1_interfaces" FILES "/home/ntu/g1ws/unitree_ros2/g1duarm/src/g1_interfaces/g1_interfaces/msg/ActionComp.msg" "DESTINATION" "share/g1_interfaces/msg")

# install(FILES "/home/ntu/g1ws/unitree_ros2/g1duarm/src/g1_interfaces/g1_interfaces/msg/ErrMsg.msg" "DESTINATION" "share/g1_interfaces/msg")
ament_cmake_symlink_install_files("/home/ntu/g1ws/unitree_ros2/g1duarm/src/g1_interfaces/g1_interfaces" FILES "/home/ntu/g1ws/unitree_ros2/g1duarm/src/g1_interfaces/g1_interfaces/msg/ErrMsg.msg" "DESTINATION" "share/g1_interfaces/msg")

# install(FILES "/home/ntu/g1ws/unitree_ros2/g1duarm/src/g1_interfaces/g1_interfaces/msg/ArmStatus.msg" "DESTINATION" "share/g1_interfaces/msg")
ament_cmake_symlink_install_files("/home/ntu/g1ws/unitree_ros2/g1duarm/src/g1_interfaces/g1_interfaces" FILES "/home/ntu/g1ws/unitree_ros2/g1duarm/src/g1_interfaces/g1_interfaces/msg/ArmStatus.msg" "DESTINATION" "share/g1_interfaces/msg")

# install(FILES "/home/ntu/g1ws/unitree_ros2/g1duarm/src/g1_interfaces/g1_interfaces/msg/ArmStates.msg" "DESTINATION" "share/g1_interfaces/msg")
ament_cmake_symlink_install_files("/home/ntu/g1ws/unitree_ros2/g1duarm/src/g1_interfaces/g1_interfaces" FILES "/home/ntu/g1ws/unitree_ros2/g1duarm/src/g1_interfaces/g1_interfaces/msg/ArmStates.msg" "DESTINATION" "share/g1_interfaces/msg")

# install(FILES "/home/ntu/g1ws/unitree_ros2/g1duarm/src/g1_interfaces/g1_interfaces/msg/GraspCOMP.msg" "DESTINATION" "share/g1_interfaces/msg")
ament_cmake_symlink_install_files("/home/ntu/g1ws/unitree_ros2/g1duarm/src/g1_interfaces/g1_interfaces" FILES "/home/ntu/g1ws/unitree_ros2/g1duarm/src/g1_interfaces/g1_interfaces/msg/GraspCOMP.msg" "DESTINATION" "share/g1_interfaces/msg")

# install(FILES "/home/ntu/g1ws/unitree_ros2/g1duarm/src/g1_interfaces/g1_interfaces/msg/PlaceCOMP.msg" "DESTINATION" "share/g1_interfaces/msg")
ament_cmake_symlink_install_files("/home/ntu/g1ws/unitree_ros2/g1duarm/src/g1_interfaces/g1_interfaces" FILES "/home/ntu/g1ws/unitree_ros2/g1duarm/src/g1_interfaces/g1_interfaces/msg/PlaceCOMP.msg" "DESTINATION" "share/g1_interfaces/msg")

# install(FILES "/home/ntu/g1ws/unitree_ros2/g1duarm/src/g1_interfaces/g1_interfaces/msg/GraspPose.msg" "DESTINATION" "share/g1_interfaces/msg")
ament_cmake_symlink_install_files("/home/ntu/g1ws/unitree_ros2/g1duarm/src/g1_interfaces/g1_interfaces" FILES "/home/ntu/g1ws/unitree_ros2/g1duarm/src/g1_interfaces/g1_interfaces/msg/GraspPose.msg" "DESTINATION" "share/g1_interfaces/msg")

# install(FILES "/home/ntu/g1ws/unitree_ros2/g1duarm/src/g1_interfaces/g1_interfaces/msg/PlacePose.msg" "DESTINATION" "share/g1_interfaces/msg")
ament_cmake_symlink_install_files("/home/ntu/g1ws/unitree_ros2/g1duarm/src/g1_interfaces/g1_interfaces" FILES "/home/ntu/g1ws/unitree_ros2/g1duarm/src/g1_interfaces/g1_interfaces/msg/PlacePose.msg" "DESTINATION" "share/g1_interfaces/msg")

# install(FILES "/home/ntu/g1ws/unitree_ros2/g1duarm/src/g1_interfaces/g1_interfaces/msg/JointQuantity.msg" "DESTINATION" "share/g1_interfaces/msg")
ament_cmake_symlink_install_files("/home/ntu/g1ws/unitree_ros2/g1duarm/src/g1_interfaces/g1_interfaces" FILES "/home/ntu/g1ws/unitree_ros2/g1duarm/src/g1_interfaces/g1_interfaces/msg/JointQuantity.msg" "DESTINATION" "share/g1_interfaces/msg")

# install(FILES "/home/ntu/g1ws/unitree_ros2/g1duarm/src/g1_interfaces/g1_interfaces/msg/TrajPoint.msg" "DESTINATION" "share/g1_interfaces/msg")
ament_cmake_symlink_install_files("/home/ntu/g1ws/unitree_ros2/g1duarm/src/g1_interfaces/g1_interfaces" FILES "/home/ntu/g1ws/unitree_ros2/g1duarm/src/g1_interfaces/g1_interfaces/msg/TrajPoint.msg" "DESTINATION" "share/g1_interfaces/msg")

# install(FILES "/home/ntu/g1ws/unitree_ros2/g1duarm/src/g1_interfaces/g1_interfaces/msg/TrajData.msg" "DESTINATION" "share/g1_interfaces/msg")
ament_cmake_symlink_install_files("/home/ntu/g1ws/unitree_ros2/g1duarm/src/g1_interfaces/g1_interfaces" FILES "/home/ntu/g1ws/unitree_ros2/g1duarm/src/g1_interfaces/g1_interfaces/msg/TrajData.msg" "DESTINATION" "share/g1_interfaces/msg")

# install(FILES "/home/ntu/g1ws/unitree_ros2/g1duarm/src/g1_interfaces/g1_interfaces/msg/TrajSegment.msg" "DESTINATION" "share/g1_interfaces/msg")
ament_cmake_symlink_install_files("/home/ntu/g1ws/unitree_ros2/g1duarm/src/g1_interfaces/g1_interfaces" FILES "/home/ntu/g1ws/unitree_ros2/g1duarm/src/g1_interfaces/g1_interfaces/msg/TrajSegment.msg" "DESTINATION" "share/g1_interfaces/msg")

# install(FILES "/home/ntu/g1ws/unitree_ros2/g1duarm/src/g1_interfaces/g1_interfaces/msg/TrajInfo.msg" "DESTINATION" "share/g1_interfaces/msg")
ament_cmake_symlink_install_files("/home/ntu/g1ws/unitree_ros2/g1duarm/src/g1_interfaces/g1_interfaces" FILES "/home/ntu/g1ws/unitree_ros2/g1duarm/src/g1_interfaces/g1_interfaces/msg/TrajInfo.msg" "DESTINATION" "share/g1_interfaces/msg")

# install(FILES "/home/ntu/g1ws/unitree_ros2/g1duarm/src/g1_interfaces/g1_interfaces/msg/TrajComp.msg" "DESTINATION" "share/g1_interfaces/msg")
ament_cmake_symlink_install_files("/home/ntu/g1ws/unitree_ros2/g1duarm/src/g1_interfaces/g1_interfaces" FILES "/home/ntu/g1ws/unitree_ros2/g1duarm/src/g1_interfaces/g1_interfaces/msg/TrajComp.msg" "DESTINATION" "share/g1_interfaces/msg")

# install(FILES "/home/ntu/g1ws/unitree_ros2/g1duarm/src/g1_interfaces/g1_interfaces/msg/TrajStatus.msg" "DESTINATION" "share/g1_interfaces/msg")
ament_cmake_symlink_install_files("/home/ntu/g1ws/unitree_ros2/g1duarm/src/g1_interfaces/g1_interfaces" FILES "/home/ntu/g1ws/unitree_ros2/g1duarm/src/g1_interfaces/g1_interfaces/msg/TrajStatus.msg" "DESTINATION" "share/g1_interfaces/msg")

# install(FILES "/home/ntu/g1ws/unitree_ros2/g1duarm/src/g1_interfaces/g1_interfaces/msg/IKJointsData.msg" "DESTINATION" "share/g1_interfaces/msg")
ament_cmake_symlink_install_files("/home/ntu/g1ws/unitree_ros2/g1duarm/src/g1_interfaces/g1_interfaces" FILES "/home/ntu/g1ws/unitree_ros2/g1duarm/src/g1_interfaces/g1_interfaces/msg/IKJointsData.msg" "DESTINATION" "share/g1_interfaces/msg")

# install(FILES "/home/ntu/g1ws/unitree_ros2/g1duarm/src/g1_interfaces/g1_interfaces/msg/IKJointsComp.msg" "DESTINATION" "share/g1_interfaces/msg")
ament_cmake_symlink_install_files("/home/ntu/g1ws/unitree_ros2/g1duarm/src/g1_interfaces/g1_interfaces" FILES "/home/ntu/g1ws/unitree_ros2/g1duarm/src/g1_interfaces/g1_interfaces/msg/IKJointsComp.msg" "DESTINATION" "share/g1_interfaces/msg")

# install(FILES "/home/ntu/g1ws/unitree_ros2/g1duarm/src/g1_interfaces/g1_interfaces/msg/GraspTarget.msg" "DESTINATION" "share/g1_interfaces/msg")
ament_cmake_symlink_install_files("/home/ntu/g1ws/unitree_ros2/g1duarm/src/g1_interfaces/g1_interfaces" FILES "/home/ntu/g1ws/unitree_ros2/g1duarm/src/g1_interfaces/g1_interfaces/msg/GraspTarget.msg" "DESTINATION" "share/g1_interfaces/msg")

# install(FILES "/home/ntu/g1ws/unitree_ros2/g1duarm/src/g1_interfaces/g1_interfaces/msg/PlaceTarget.msg" "DESTINATION" "share/g1_interfaces/msg")
ament_cmake_symlink_install_files("/home/ntu/g1ws/unitree_ros2/g1duarm/src/g1_interfaces/g1_interfaces" FILES "/home/ntu/g1ws/unitree_ros2/g1duarm/src/g1_interfaces/g1_interfaces/msg/PlaceTarget.msg" "DESTINATION" "share/g1_interfaces/msg")

# install(FILES "/home/ntu/g1ws/unitree_ros2/g1duarm/src/g1_interfaces/g1_interfaces/msg/PlanTarget.msg" "DESTINATION" "share/g1_interfaces/msg")
ament_cmake_symlink_install_files("/home/ntu/g1ws/unitree_ros2/g1duarm/src/g1_interfaces/g1_interfaces" FILES "/home/ntu/g1ws/unitree_ros2/g1duarm/src/g1_interfaces/g1_interfaces/msg/PlanTarget.msg" "DESTINATION" "share/g1_interfaces/msg")

# install(FILES "/home/ntu/g1ws/unitree_ros2/g1duarm/src/g1_interfaces/g1_interfaces/msg/PlanTargets.msg" "DESTINATION" "share/g1_interfaces/msg")
ament_cmake_symlink_install_files("/home/ntu/g1ws/unitree_ros2/g1duarm/src/g1_interfaces/g1_interfaces" FILES "/home/ntu/g1ws/unitree_ros2/g1duarm/src/g1_interfaces/g1_interfaces/msg/PlanTargets.msg" "DESTINATION" "share/g1_interfaces/msg")

# install(FILES "/home/ntu/g1ws/unitree_ros2/g1duarm/src/g1_interfaces/g1_interfaces/msg/PlanStatus.msg" "DESTINATION" "share/g1_interfaces/msg")
ament_cmake_symlink_install_files("/home/ntu/g1ws/unitree_ros2/g1duarm/src/g1_interfaces/g1_interfaces" FILES "/home/ntu/g1ws/unitree_ros2/g1duarm/src/g1_interfaces/g1_interfaces/msg/PlanStatus.msg" "DESTINATION" "share/g1_interfaces/msg")

# install(FILES "/home/ntu/g1ws/unitree_ros2/g1duarm/src/g1_interfaces/g1_interfaces/msg/ExecuteStatus.msg" "DESTINATION" "share/g1_interfaces/msg")
ament_cmake_symlink_install_files("/home/ntu/g1ws/unitree_ros2/g1duarm/src/g1_interfaces/g1_interfaces" FILES "/home/ntu/g1ws/unitree_ros2/g1duarm/src/g1_interfaces/g1_interfaces/msg/ExecuteStatus.msg" "DESTINATION" "share/g1_interfaces/msg")

# install(FILES "/home/ntu/g1ws/unitree_ros2/g1duarm/src/g1_interfaces/g1_interfaces/msg/ObjectIKInfo.msg" "DESTINATION" "share/g1_interfaces/msg")
ament_cmake_symlink_install_files("/home/ntu/g1ws/unitree_ros2/g1duarm/src/g1_interfaces/g1_interfaces" FILES "/home/ntu/g1ws/unitree_ros2/g1duarm/src/g1_interfaces/g1_interfaces/msg/ObjectIKInfo.msg" "DESTINATION" "share/g1_interfaces/msg")

# install(FILES "/home/ntu/g1ws/unitree_ros2/g1duarm/src/g1_interfaces/g1_interfaces/msg/ObjectIKSorted.msg" "DESTINATION" "share/g1_interfaces/msg")
ament_cmake_symlink_install_files("/home/ntu/g1ws/unitree_ros2/g1duarm/src/g1_interfaces/g1_interfaces" FILES "/home/ntu/g1ws/unitree_ros2/g1duarm/src/g1_interfaces/g1_interfaces/msg/ObjectIKSorted.msg" "DESTINATION" "share/g1_interfaces/msg")

# install(FILES "/home/ntu/g1ws/unitree_ros2/g1duarm/src/g1_interfaces/g1_interfaces/msg/PlanMsg.msg" "DESTINATION" "share/g1_interfaces/msg")
ament_cmake_symlink_install_files("/home/ntu/g1ws/unitree_ros2/g1duarm/src/g1_interfaces/g1_interfaces" FILES "/home/ntu/g1ws/unitree_ros2/g1duarm/src/g1_interfaces/g1_interfaces/msg/PlanMsg.msg" "DESTINATION" "share/g1_interfaces/msg")

# install(FILES "/home/ntu/g1ws/unitree_ros2/g1duarm/src/g1_interfaces/g1_interfaces/msg/PlanMsgArr.msg" "DESTINATION" "share/g1_interfaces/msg")
ament_cmake_symlink_install_files("/home/ntu/g1ws/unitree_ros2/g1duarm/src/g1_interfaces/g1_interfaces" FILES "/home/ntu/g1ws/unitree_ros2/g1duarm/src/g1_interfaces/g1_interfaces/msg/PlanMsgArr.msg" "DESTINATION" "share/g1_interfaces/msg")

# install(FILES "/home/ntu/g1ws/unitree_ros2/g1duarm/src/g1_interfaces/g1_interfaces/msg/PlanOneInfo.msg" "DESTINATION" "share/g1_interfaces/msg")
ament_cmake_symlink_install_files("/home/ntu/g1ws/unitree_ros2/g1duarm/src/g1_interfaces/g1_interfaces" FILES "/home/ntu/g1ws/unitree_ros2/g1duarm/src/g1_interfaces/g1_interfaces/msg/PlanOneInfo.msg" "DESTINATION" "share/g1_interfaces/msg")

# install(FILES "/home/ntu/g1ws/unitree_ros2/g1duarm/src/g1_interfaces/g1_interfaces/msg/ExecuteMsg.msg" "DESTINATION" "share/g1_interfaces/msg")
ament_cmake_symlink_install_files("/home/ntu/g1ws/unitree_ros2/g1duarm/src/g1_interfaces/g1_interfaces" FILES "/home/ntu/g1ws/unitree_ros2/g1duarm/src/g1_interfaces/g1_interfaces/msg/ExecuteMsg.msg" "DESTINATION" "share/g1_interfaces/msg")

# install(FILES "/home/ntu/g1ws/unitree_ros2/g1duarm/src/g1_interfaces/g1_interfaces/msg/InterfaceOutput.msg" "DESTINATION" "share/g1_interfaces/msg")
ament_cmake_symlink_install_files("/home/ntu/g1ws/unitree_ros2/g1duarm/src/g1_interfaces/g1_interfaces" FILES "/home/ntu/g1ws/unitree_ros2/g1duarm/src/g1_interfaces/g1_interfaces/msg/InterfaceOutput.msg" "DESTINATION" "share/g1_interfaces/msg")

# install(FILES "/home/ntu/g1ws/unitree_ros2/g1duarm/src/g1_interfaces/g1_interfaces/msg/TaskStatus.msg" "DESTINATION" "share/g1_interfaces/msg")
ament_cmake_symlink_install_files("/home/ntu/g1ws/unitree_ros2/g1duarm/src/g1_interfaces/g1_interfaces" FILES "/home/ntu/g1ws/unitree_ros2/g1duarm/src/g1_interfaces/g1_interfaces/msg/TaskStatus.msg" "DESTINATION" "share/g1_interfaces/msg")

# install(FILES "/home/ntu/g1ws/unitree_ros2/g1duarm/src/g1_interfaces/g1_interfaces/msg/YoloGraspPose.msg" "DESTINATION" "share/g1_interfaces/msg")
ament_cmake_symlink_install_files("/home/ntu/g1ws/unitree_ros2/g1duarm/src/g1_interfaces/g1_interfaces" FILES "/home/ntu/g1ws/unitree_ros2/g1duarm/src/g1_interfaces/g1_interfaces/msg/YoloGraspPose.msg" "DESTINATION" "share/g1_interfaces/msg")

# install(FILES "/home/ntu/g1ws/unitree_ros2/g1duarm/src/g1_interfaces/g1_interfaces/msg/YoloGraspPoseArray.msg" "DESTINATION" "share/g1_interfaces/msg")
ament_cmake_symlink_install_files("/home/ntu/g1ws/unitree_ros2/g1duarm/src/g1_interfaces/g1_interfaces" FILES "/home/ntu/g1ws/unitree_ros2/g1duarm/src/g1_interfaces/g1_interfaces/msg/YoloGraspPoseArray.msg" "DESTINATION" "share/g1_interfaces/msg")

# install(FILES "/home/ntu/g1ws/unitree_ros2/g1duarm/src/g1_interfaces/g1_interfaces/srv/Back2GPState.srv" "DESTINATION" "share/g1_interfaces/srv")
ament_cmake_symlink_install_files("/home/ntu/g1ws/unitree_ros2/g1duarm/src/g1_interfaces/g1_interfaces" FILES "/home/ntu/g1ws/unitree_ros2/g1duarm/src/g1_interfaces/g1_interfaces/srv/Back2GPState.srv" "DESTINATION" "share/g1_interfaces/srv")

# install(FILES "/home/ntu/g1ws/unitree_ros2/g1duarm/build/g1_interfaces/rosidl_cmake/srv/Back2GPState_Request.msg" "DESTINATION" "share/g1_interfaces/srv")
ament_cmake_symlink_install_files("/home/ntu/g1ws/unitree_ros2/g1duarm/src/g1_interfaces/g1_interfaces" FILES "/home/ntu/g1ws/unitree_ros2/g1duarm/build/g1_interfaces/rosidl_cmake/srv/Back2GPState_Request.msg" "DESTINATION" "share/g1_interfaces/srv")

# install(FILES "/home/ntu/g1ws/unitree_ros2/g1duarm/build/g1_interfaces/rosidl_cmake/srv/Back2GPState_Response.msg" "DESTINATION" "share/g1_interfaces/srv")
ament_cmake_symlink_install_files("/home/ntu/g1ws/unitree_ros2/g1duarm/src/g1_interfaces/g1_interfaces" FILES "/home/ntu/g1ws/unitree_ros2/g1duarm/build/g1_interfaces/rosidl_cmake/srv/Back2GPState_Response.msg" "DESTINATION" "share/g1_interfaces/srv")

# install(FILES "/home/ntu/g1ws/unitree_ros2/g1duarm/src/g1_interfaces/g1_interfaces/srv/Back2HomeState.srv" "DESTINATION" "share/g1_interfaces/srv")
ament_cmake_symlink_install_files("/home/ntu/g1ws/unitree_ros2/g1duarm/src/g1_interfaces/g1_interfaces" FILES "/home/ntu/g1ws/unitree_ros2/g1duarm/src/g1_interfaces/g1_interfaces/srv/Back2HomeState.srv" "DESTINATION" "share/g1_interfaces/srv")

# install(FILES "/home/ntu/g1ws/unitree_ros2/g1duarm/build/g1_interfaces/rosidl_cmake/srv/Back2HomeState_Request.msg" "DESTINATION" "share/g1_interfaces/srv")
ament_cmake_symlink_install_files("/home/ntu/g1ws/unitree_ros2/g1duarm/src/g1_interfaces/g1_interfaces" FILES "/home/ntu/g1ws/unitree_ros2/g1duarm/build/g1_interfaces/rosidl_cmake/srv/Back2HomeState_Request.msg" "DESTINATION" "share/g1_interfaces/srv")

# install(FILES "/home/ntu/g1ws/unitree_ros2/g1duarm/build/g1_interfaces/rosidl_cmake/srv/Back2HomeState_Response.msg" "DESTINATION" "share/g1_interfaces/srv")
ament_cmake_symlink_install_files("/home/ntu/g1ws/unitree_ros2/g1duarm/src/g1_interfaces/g1_interfaces" FILES "/home/ntu/g1ws/unitree_ros2/g1duarm/build/g1_interfaces/rosidl_cmake/srv/Back2HomeState_Response.msg" "DESTINATION" "share/g1_interfaces/srv")

# install(FILES "/home/ntu/g1ws/unitree_ros2/g1duarm/src/g1_interfaces/g1_interfaces/action/StrategyTask.action" "DESTINATION" "share/g1_interfaces/action")
ament_cmake_symlink_install_files("/home/ntu/g1ws/unitree_ros2/g1duarm/src/g1_interfaces/g1_interfaces" FILES "/home/ntu/g1ws/unitree_ros2/g1duarm/src/g1_interfaces/g1_interfaces/action/StrategyTask.action" "DESTINATION" "share/g1_interfaces/action")

# install(FILES "/home/ntu/g1ws/unitree_ros2/g1duarm/src/g1_interfaces/g1_interfaces/action/PlanMotion.action" "DESTINATION" "share/g1_interfaces/action")
ament_cmake_symlink_install_files("/home/ntu/g1ws/unitree_ros2/g1duarm/src/g1_interfaces/g1_interfaces" FILES "/home/ntu/g1ws/unitree_ros2/g1duarm/src/g1_interfaces/g1_interfaces/action/PlanMotion.action" "DESTINATION" "share/g1_interfaces/action")

# install(FILES "/home/ntu/g1ws/unitree_ros2/g1duarm/src/g1_interfaces/g1_interfaces/action/ExecutionMotion.action" "DESTINATION" "share/g1_interfaces/action")
ament_cmake_symlink_install_files("/home/ntu/g1ws/unitree_ros2/g1duarm/src/g1_interfaces/g1_interfaces" FILES "/home/ntu/g1ws/unitree_ros2/g1duarm/src/g1_interfaces/g1_interfaces/action/ExecutionMotion.action" "DESTINATION" "share/g1_interfaces/action")

# install(FILES "/home/ntu/g1ws/unitree_ros2/g1duarm/src/g1_interfaces/g1_interfaces/action/LeftArm.action" "DESTINATION" "share/g1_interfaces/action")
ament_cmake_symlink_install_files("/home/ntu/g1ws/unitree_ros2/g1duarm/src/g1_interfaces/g1_interfaces" FILES "/home/ntu/g1ws/unitree_ros2/g1duarm/src/g1_interfaces/g1_interfaces/action/LeftArm.action" "DESTINATION" "share/g1_interfaces/action")

# install(FILES "/home/ntu/g1ws/unitree_ros2/g1duarm/src/g1_interfaces/g1_interfaces/action/RightArm.action" "DESTINATION" "share/g1_interfaces/action")
ament_cmake_symlink_install_files("/home/ntu/g1ws/unitree_ros2/g1duarm/src/g1_interfaces/g1_interfaces" FILES "/home/ntu/g1ws/unitree_ros2/g1duarm/src/g1_interfaces/g1_interfaces/action/RightArm.action" "DESTINATION" "share/g1_interfaces/action")

# install(FILES "/home/ntu/g1ws/unitree_ros2/g1duarm/src/g1_interfaces/g1_interfaces/action/DualArm.action" "DESTINATION" "share/g1_interfaces/action")
ament_cmake_symlink_install_files("/home/ntu/g1ws/unitree_ros2/g1duarm/src/g1_interfaces/g1_interfaces" FILES "/home/ntu/g1ws/unitree_ros2/g1duarm/src/g1_interfaces/g1_interfaces/action/DualArm.action" "DESTINATION" "share/g1_interfaces/action")

# install(FILES "/home/ntu/g1ws/unitree_ros2/g1duarm/build/g1_interfaces/ament_cmake_index/share/ament_index/resource_index/package_run_dependencies/g1_interfaces" "DESTINATION" "share/ament_index/resource_index/package_run_dependencies")
ament_cmake_symlink_install_files("/home/ntu/g1ws/unitree_ros2/g1duarm/src/g1_interfaces/g1_interfaces" FILES "/home/ntu/g1ws/unitree_ros2/g1duarm/build/g1_interfaces/ament_cmake_index/share/ament_index/resource_index/package_run_dependencies/g1_interfaces" "DESTINATION" "share/ament_index/resource_index/package_run_dependencies")

# install(FILES "/home/ntu/g1ws/unitree_ros2/g1duarm/build/g1_interfaces/ament_cmake_index/share/ament_index/resource_index/parent_prefix_path/g1_interfaces" "DESTINATION" "share/ament_index/resource_index/parent_prefix_path")
ament_cmake_symlink_install_files("/home/ntu/g1ws/unitree_ros2/g1duarm/src/g1_interfaces/g1_interfaces" FILES "/home/ntu/g1ws/unitree_ros2/g1duarm/build/g1_interfaces/ament_cmake_index/share/ament_index/resource_index/parent_prefix_path/g1_interfaces" "DESTINATION" "share/ament_index/resource_index/parent_prefix_path")

# install(FILES "/opt/ros/humble/share/ament_cmake_core/cmake/environment_hooks/environment/ament_prefix_path.sh" "DESTINATION" "share/g1_interfaces/environment")
ament_cmake_symlink_install_files("/home/ntu/g1ws/unitree_ros2/g1duarm/src/g1_interfaces/g1_interfaces" FILES "/opt/ros/humble/share/ament_cmake_core/cmake/environment_hooks/environment/ament_prefix_path.sh" "DESTINATION" "share/g1_interfaces/environment")

# install(FILES "/home/ntu/g1ws/unitree_ros2/g1duarm/build/g1_interfaces/ament_cmake_environment_hooks/ament_prefix_path.dsv" "DESTINATION" "share/g1_interfaces/environment")
ament_cmake_symlink_install_files("/home/ntu/g1ws/unitree_ros2/g1duarm/src/g1_interfaces/g1_interfaces" FILES "/home/ntu/g1ws/unitree_ros2/g1duarm/build/g1_interfaces/ament_cmake_environment_hooks/ament_prefix_path.dsv" "DESTINATION" "share/g1_interfaces/environment")

# install(FILES "/opt/ros/humble/share/ament_cmake_core/cmake/environment_hooks/environment/path.sh" "DESTINATION" "share/g1_interfaces/environment")
ament_cmake_symlink_install_files("/home/ntu/g1ws/unitree_ros2/g1duarm/src/g1_interfaces/g1_interfaces" FILES "/opt/ros/humble/share/ament_cmake_core/cmake/environment_hooks/environment/path.sh" "DESTINATION" "share/g1_interfaces/environment")

# install(FILES "/home/ntu/g1ws/unitree_ros2/g1duarm/build/g1_interfaces/ament_cmake_environment_hooks/path.dsv" "DESTINATION" "share/g1_interfaces/environment")
ament_cmake_symlink_install_files("/home/ntu/g1ws/unitree_ros2/g1duarm/src/g1_interfaces/g1_interfaces" FILES "/home/ntu/g1ws/unitree_ros2/g1duarm/build/g1_interfaces/ament_cmake_environment_hooks/path.dsv" "DESTINATION" "share/g1_interfaces/environment")

# install(FILES "/home/ntu/g1ws/unitree_ros2/g1duarm/build/g1_interfaces/ament_cmake_environment_hooks/local_setup.bash" "DESTINATION" "share/g1_interfaces")
ament_cmake_symlink_install_files("/home/ntu/g1ws/unitree_ros2/g1duarm/src/g1_interfaces/g1_interfaces" FILES "/home/ntu/g1ws/unitree_ros2/g1duarm/build/g1_interfaces/ament_cmake_environment_hooks/local_setup.bash" "DESTINATION" "share/g1_interfaces")

# install(FILES "/home/ntu/g1ws/unitree_ros2/g1duarm/build/g1_interfaces/ament_cmake_environment_hooks/local_setup.sh" "DESTINATION" "share/g1_interfaces")
ament_cmake_symlink_install_files("/home/ntu/g1ws/unitree_ros2/g1duarm/src/g1_interfaces/g1_interfaces" FILES "/home/ntu/g1ws/unitree_ros2/g1duarm/build/g1_interfaces/ament_cmake_environment_hooks/local_setup.sh" "DESTINATION" "share/g1_interfaces")

# install(FILES "/home/ntu/g1ws/unitree_ros2/g1duarm/build/g1_interfaces/ament_cmake_environment_hooks/local_setup.zsh" "DESTINATION" "share/g1_interfaces")
ament_cmake_symlink_install_files("/home/ntu/g1ws/unitree_ros2/g1duarm/src/g1_interfaces/g1_interfaces" FILES "/home/ntu/g1ws/unitree_ros2/g1duarm/build/g1_interfaces/ament_cmake_environment_hooks/local_setup.zsh" "DESTINATION" "share/g1_interfaces")

# install(FILES "/home/ntu/g1ws/unitree_ros2/g1duarm/build/g1_interfaces/ament_cmake_environment_hooks/local_setup.dsv" "DESTINATION" "share/g1_interfaces")
ament_cmake_symlink_install_files("/home/ntu/g1ws/unitree_ros2/g1duarm/src/g1_interfaces/g1_interfaces" FILES "/home/ntu/g1ws/unitree_ros2/g1duarm/build/g1_interfaces/ament_cmake_environment_hooks/local_setup.dsv" "DESTINATION" "share/g1_interfaces")

# install(FILES "/home/ntu/g1ws/unitree_ros2/g1duarm/build/g1_interfaces/ament_cmake_environment_hooks/package.dsv" "DESTINATION" "share/g1_interfaces")
ament_cmake_symlink_install_files("/home/ntu/g1ws/unitree_ros2/g1duarm/src/g1_interfaces/g1_interfaces" FILES "/home/ntu/g1ws/unitree_ros2/g1duarm/build/g1_interfaces/ament_cmake_environment_hooks/package.dsv" "DESTINATION" "share/g1_interfaces")

# install(FILES "/home/ntu/g1ws/unitree_ros2/g1duarm/build/g1_interfaces/ament_cmake_index/share/ament_index/resource_index/packages/g1_interfaces" "DESTINATION" "share/ament_index/resource_index/packages")
ament_cmake_symlink_install_files("/home/ntu/g1ws/unitree_ros2/g1duarm/src/g1_interfaces/g1_interfaces" FILES "/home/ntu/g1ws/unitree_ros2/g1duarm/build/g1_interfaces/ament_cmake_index/share/ament_index/resource_index/packages/g1_interfaces" "DESTINATION" "share/ament_index/resource_index/packages")

# install(FILES "/home/ntu/g1ws/unitree_ros2/g1duarm/build/g1_interfaces/rosidl_cmake/rosidl_cmake-extras.cmake" "DESTINATION" "share/g1_interfaces/cmake")
ament_cmake_symlink_install_files("/home/ntu/g1ws/unitree_ros2/g1duarm/src/g1_interfaces/g1_interfaces" FILES "/home/ntu/g1ws/unitree_ros2/g1duarm/build/g1_interfaces/rosidl_cmake/rosidl_cmake-extras.cmake" "DESTINATION" "share/g1_interfaces/cmake")

# install(FILES "/home/ntu/g1ws/unitree_ros2/g1duarm/build/g1_interfaces/ament_cmake_export_dependencies/ament_cmake_export_dependencies-extras.cmake" "DESTINATION" "share/g1_interfaces/cmake")
ament_cmake_symlink_install_files("/home/ntu/g1ws/unitree_ros2/g1duarm/src/g1_interfaces/g1_interfaces" FILES "/home/ntu/g1ws/unitree_ros2/g1duarm/build/g1_interfaces/ament_cmake_export_dependencies/ament_cmake_export_dependencies-extras.cmake" "DESTINATION" "share/g1_interfaces/cmake")

# install(FILES "/home/ntu/g1ws/unitree_ros2/g1duarm/build/g1_interfaces/ament_cmake_export_include_directories/ament_cmake_export_include_directories-extras.cmake" "DESTINATION" "share/g1_interfaces/cmake")
ament_cmake_symlink_install_files("/home/ntu/g1ws/unitree_ros2/g1duarm/src/g1_interfaces/g1_interfaces" FILES "/home/ntu/g1ws/unitree_ros2/g1duarm/build/g1_interfaces/ament_cmake_export_include_directories/ament_cmake_export_include_directories-extras.cmake" "DESTINATION" "share/g1_interfaces/cmake")

# install(FILES "/home/ntu/g1ws/unitree_ros2/g1duarm/build/g1_interfaces/ament_cmake_export_libraries/ament_cmake_export_libraries-extras.cmake" "DESTINATION" "share/g1_interfaces/cmake")
ament_cmake_symlink_install_files("/home/ntu/g1ws/unitree_ros2/g1duarm/src/g1_interfaces/g1_interfaces" FILES "/home/ntu/g1ws/unitree_ros2/g1duarm/build/g1_interfaces/ament_cmake_export_libraries/ament_cmake_export_libraries-extras.cmake" "DESTINATION" "share/g1_interfaces/cmake")

# install(FILES "/home/ntu/g1ws/unitree_ros2/g1duarm/build/g1_interfaces/ament_cmake_export_targets/ament_cmake_export_targets-extras.cmake" "DESTINATION" "share/g1_interfaces/cmake")
ament_cmake_symlink_install_files("/home/ntu/g1ws/unitree_ros2/g1duarm/src/g1_interfaces/g1_interfaces" FILES "/home/ntu/g1ws/unitree_ros2/g1duarm/build/g1_interfaces/ament_cmake_export_targets/ament_cmake_export_targets-extras.cmake" "DESTINATION" "share/g1_interfaces/cmake")

# install(FILES "/home/ntu/g1ws/unitree_ros2/g1duarm/build/g1_interfaces/rosidl_cmake/rosidl_cmake_export_typesupport_targets-extras.cmake" "DESTINATION" "share/g1_interfaces/cmake")
ament_cmake_symlink_install_files("/home/ntu/g1ws/unitree_ros2/g1duarm/src/g1_interfaces/g1_interfaces" FILES "/home/ntu/g1ws/unitree_ros2/g1duarm/build/g1_interfaces/rosidl_cmake/rosidl_cmake_export_typesupport_targets-extras.cmake" "DESTINATION" "share/g1_interfaces/cmake")

# install(FILES "/home/ntu/g1ws/unitree_ros2/g1duarm/build/g1_interfaces/rosidl_cmake/rosidl_cmake_export_typesupport_libraries-extras.cmake" "DESTINATION" "share/g1_interfaces/cmake")
ament_cmake_symlink_install_files("/home/ntu/g1ws/unitree_ros2/g1duarm/src/g1_interfaces/g1_interfaces" FILES "/home/ntu/g1ws/unitree_ros2/g1duarm/build/g1_interfaces/rosidl_cmake/rosidl_cmake_export_typesupport_libraries-extras.cmake" "DESTINATION" "share/g1_interfaces/cmake")

# install(FILES "/home/ntu/g1ws/unitree_ros2/g1duarm/build/g1_interfaces/ament_cmake_core/g1_interfacesConfig.cmake" "/home/ntu/g1ws/unitree_ros2/g1duarm/build/g1_interfaces/ament_cmake_core/g1_interfacesConfig-version.cmake" "DESTINATION" "share/g1_interfaces/cmake")
ament_cmake_symlink_install_files("/home/ntu/g1ws/unitree_ros2/g1duarm/src/g1_interfaces/g1_interfaces" FILES "/home/ntu/g1ws/unitree_ros2/g1duarm/build/g1_interfaces/ament_cmake_core/g1_interfacesConfig.cmake" "/home/ntu/g1ws/unitree_ros2/g1duarm/build/g1_interfaces/ament_cmake_core/g1_interfacesConfig-version.cmake" "DESTINATION" "share/g1_interfaces/cmake")

# install(FILES "/home/ntu/g1ws/unitree_ros2/g1duarm/src/g1_interfaces/g1_interfaces/package.xml" "DESTINATION" "share/g1_interfaces")
ament_cmake_symlink_install_files("/home/ntu/g1ws/unitree_ros2/g1duarm/src/g1_interfaces/g1_interfaces" FILES "/home/ntu/g1ws/unitree_ros2/g1duarm/src/g1_interfaces/g1_interfaces/package.xml" "DESTINATION" "share/g1_interfaces")
