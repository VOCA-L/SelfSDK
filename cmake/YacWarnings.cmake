function(yac_set_warnings target)
    if(NOT YAC_ENABLE_WARNINGS)
        return()
    endif()
    if(MSVC)
        target_compile_options(${target} PRIVATE /W4 $<$<BOOL:${YAC_WARNINGS_AS_ERRORS}>:/WX>)
    else()
        target_compile_options(${target} PRIVATE -Wall -Wextra -Wpedantic -Wshadow
            -Wstrict-prototypes -Wmissing-prototypes
            $<$<BOOL:${YAC_WARNINGS_AS_ERRORS}>:-Werror>)
    endif()
endfunction()
