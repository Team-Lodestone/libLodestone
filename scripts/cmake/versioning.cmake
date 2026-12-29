include_guard(GLOBAL)

function(addVersionDefinitions target nm)
    if(ARGC GREATER 2)
        set(VERSIONS ${ARGN})
    else()
        set(VERSIONS MAJOR MINOR PATCH DEV)
    endif()

    foreach(k IN LISTS VERSIONS)
        if(NOT "${PROJECT_VERSION_${k}}" STREQUAL "")
            target_compile_definitions(${target} PUBLIC
                    ${nm}_${k}_VERSION=${PROJECT_VERSION_${k}}
            )
        else()
            target_compile_definitions(${target} PUBLIC
                    ${nm}_${k}_VERSION=-1
            )
        endif()
    endforeach()
endfunction()

function(addVersionPart out delimiter)
    set(${out}_RAW "")
    set(${out} "")

    list(POP_BACK ARGN value)
    if(NOT "${value}" STREQUAL "")
        list(JOIN ARGN "." key)

        if(NOT "${key}" STREQUAL "")
            set(${out}_RAW "${key}.${value}")
        else()
            set(${out}_RAW "${value}")
        endif()

        set(${out} "${delimiter}${${out}_RAW}")
    endif()

    return(PROPAGATE ${out} ${out}_RAW)
endfunction()