# yac_add_component(<name> [SOURCES ...] [DEPENDS ...])
#   Creates target yac_<name> with alias yac::<name>.
#   With SOURCES: STATIC library. Without: header-only INTERFACE library.
#   Warnings are PRIVATE so they never leak into consumers.
#   Every component except core depends on yac::core (shared headers).
function(yac_add_component name)
    cmake_parse_arguments(ARG "" "" "SOURCES;DEPENDS" ${ARGN})
    set(tgt yac_${name})
    if(ARG_SOURCES)
        add_library(${tgt} STATIC ${ARG_SOURCES})
        set(scope PUBLIC)
        yac_set_warnings(${tgt})
    else()
        add_library(${tgt} INTERFACE)   # header-only component
        set(scope INTERFACE)
    endif()
    add_library(yac::${name} ALIAS ${tgt})
    target_include_directories(${tgt} ${scope} ${PROJECT_SOURCE_DIR}/components)
    target_compile_features(${tgt} ${scope} c_std_11)
    if(NOT name STREQUAL "core")
        list(PREPEND ARG_DEPENDS yac::core)
    endif()
    target_link_libraries(${tgt} ${scope} yac_config ${ARG_DEPENDS})
    set_property(GLOBAL APPEND PROPERTY YAC_COMPONENTS ${tgt})
endfunction()
