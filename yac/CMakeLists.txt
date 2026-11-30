cmake_minimum_required(VERSION 3.28.0)

project(yac VERSION 0.1.0 LANGUAGES C)

include(cmake/define.cmake)
include(cmake/build.cmake)
include(cmake/function.cmake)

add_library(yac STATIC
    components/base/geiometry/geometry.c
    components/base/maritime/calc/calc.c
    components/base/utility/filter/ema-filter.c
    components/base/utility/filter/median-filter.c
)
add_library(yac::yac ALIAS yac)
target_compile_features(yac PUBLIC c_std_11)
if(MSVC)
    target_compile_options(yac PUBLIC /utf-8)
endif()
target_include_directories(yac PUBLIC
    ${CMAKE_CURRENT_SOURCE_DIR}/components
)

set(YAC_MEDIAN_FILTER_SIZE 10 CACHE STRING "Fixed median filter capacity")
if(NOT YAC_MEDIAN_FILTER_SIZE MATCHES "^[1-9][0-9]*$")
    message(FATAL_ERROR "YAC_MEDIAN_FILTER_SIZE must be a positive integer")
endif()
target_compile_definitions(yac PUBLIC MEDIAN_FILTER_SIZE=${YAC_MEDIAN_FILTER_SIZE})

# Some C toolchains provide math functions in a separate library.
include(CheckLibraryExists)
check_library_exists(m sin "" YAC_HAS_LIBM)
if(YAC_HAS_LIBM)
    target_link_libraries(yac PUBLIC m)
endif()
    
include(CTest)
if(BUILD_TESTING)
    add_executable(yac_tests test/test.c)
    target_link_libraries(yac_tests PRIVATE yac::yac)
    add_test(NAME yac_base COMMAND yac_tests)
endif()
    
###############################################################
set(CPACK_PROJECT_NAME ${PROJECT_NAME})
set(CPACK_PROJECT_VERSION ${PROJECT_VERSION})
include(CPack)
