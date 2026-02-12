# generated from ament/cmake/core/templates/nameConfig.cmake.in

# prevent multiple inclusion
if(_g1_rosControl_CONFIG_INCLUDED)
  # ensure to keep the found flag the same
  if(NOT DEFINED g1_rosControl_FOUND)
    # explicitly set it to FALSE, otherwise CMake will set it to TRUE
    set(g1_rosControl_FOUND FALSE)
  elseif(NOT g1_rosControl_FOUND)
    # use separate condition to avoid uninitialized variable warning
    set(g1_rosControl_FOUND FALSE)
  endif()
  return()
endif()
set(_g1_rosControl_CONFIG_INCLUDED TRUE)

# output package information
if(NOT g1_rosControl_FIND_QUIETLY)
  message(STATUS "Found g1_rosControl: 2.0.0 (${g1_rosControl_DIR})")
endif()

# warn when using a deprecated package
if(NOT "" STREQUAL "")
  set(_msg "Package 'g1_rosControl' is deprecated")
  # append custom deprecation text if available
  if(NOT "" STREQUAL "TRUE")
    set(_msg "${_msg} ()")
  endif()
  # optionally quiet the deprecation message
  if(NOT ${g1_rosControl_DEPRECATED_QUIET})
    message(DEPRECATION "${_msg}")
  endif()
endif()

# flag package as ament-based to distinguish it after being find_package()-ed
set(g1_rosControl_FOUND_AMENT_PACKAGE TRUE)

# include all config extra files
set(_extras "")
foreach(_extra ${_extras})
  include("${g1_rosControl_DIR}/${_extra}")
endforeach()
