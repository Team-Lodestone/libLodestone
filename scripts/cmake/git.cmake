function(getGitHash out)
    find_package(Git QUIET)

    if (GIT_FOUND)
        execute_process(
                COMMAND ${GIT_EXECUTABLE} rev-parse --short HEAD
                WORKING_DIRECTORY ${CMAKE_CURRENT_SOURCE_DIR}
                OUTPUT_VARIABLE ${out}
                OUTPUT_STRIP_TRAILING_WHITESPACE
                ERROR_QUIET
        )
    endif ()

    if (NOT ${out})
        set(${out} "unknown")
    endif ()

    return(PROPAGATE ${out})
endfunction()