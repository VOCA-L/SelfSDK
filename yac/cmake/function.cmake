macro(target_include_dir_each_exe)
    foreach(target_name IN LISTS ARGN)
        target_include_directories(${target_name} 
            PUBLIC 
                ${CMAKE_SOURCE_DIR}
            INTERFACE
                ${CMAKE_SOURCE_DIR})
    endforeach()
endmacro(target_include_dir_each_exe)
