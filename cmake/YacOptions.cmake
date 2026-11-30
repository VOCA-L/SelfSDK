# Tests default ON only when YAC is the top-level project, so a firmware
# project that add_subdirectory()s YAC never builds the host tests.
option(YAC_BUILD_TESTS "Build YAC host tests" ${PROJECT_IS_TOP_LEVEL})
option(YAC_ENABLE_WARNINGS "Enable compiler warnings for YAC targets" ON)
option(YAC_WARNINGS_AS_ERRORS "Treat warnings as errors" OFF)

set(YAC_MEDIAN_FILTER_SIZE 10 CACHE STRING "Fixed median filter capacity")
if(NOT YAC_MEDIAN_FILTER_SIZE MATCHES "^[1-9][0-9]*$")
    message(FATAL_ERROR "YAC_MEDIAN_FILTER_SIZE must be a positive integer")
endif()

message(STATUS "YAC ${PROJECT_VERSION}: ${CMAKE_C_COMPILER_ID} ${CMAKE_C_COMPILER_VERSION} (${CMAKE_SYSTEM_NAME}/${CMAKE_SYSTEM_PROCESSOR})")
