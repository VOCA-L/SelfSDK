cmake_minimum_required(VERSION 3.21)

# The version lives in components/yac.h only; read it from there.
foreach(_part MAJOR MINOR PATCH)
    file(STRINGS ${CMAKE_CURRENT_SOURCE_DIR}/components/yac.h _line
         REGEX "^#define YAC_VERSION_${_part} +[0-9]+")
    string(REGEX REPLACE ".* ([0-9]+).*" "\\1" YAC_VERSION_${_part} "${_line}")
endforeach()

project(yac
    VERSION ${YAC_VERSION_MAJOR}.${YAC_VERSION_MINOR}.${YAC_VERSION_PATCH}
    LANGUAGES C)

include(cmake/YacOptions.cmake)
include(cmake/YacWarnings.cmake)
include(cmake/YacComponent.cmake)

# Settings shared by every component. Kept on an INTERFACE target instead of
# global variables so a parent firmware project is not affected.
add_library(yac_config INTERFACE)
target_compile_definitions(yac_config INTERFACE
    MEDIAN_FILTER_SIZE=${YAC_MEDIAN_FILTER_SIZE})
if(MSVC)
    # Headers contain UTF-8 comments; consumers need this too.
    target_compile_options(yac_config INTERFACE /utf-8)
endif()

add_subdirectory(components)

# Aggregate target: existing consumers keep linking yac::yac.
add_library(yac INTERFACE)
add_library(yac::yac ALIAS yac)
get_property(_yac_components GLOBAL PROPERTY YAC_COMPONENTS)
target_link_libraries(yac INTERFACE ${_yac_components})

if(YAC_BUILD_TESTS)
    enable_testing()
    add_subdirectory(test)
endif()
