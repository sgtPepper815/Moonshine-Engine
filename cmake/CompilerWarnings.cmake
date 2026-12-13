option(MOON_WARNINGS_AS_ERRORS "Warnings as errors" ON)
option(MOON_ENABLE_CLANG_TIDY "Run clang-tidy on every build" OFF)

if(MOON_ENABLE_CLANG_TIDY)
    find_program(CLANG_TIDY_EXE NAMES clang-tidy REQUIRED)
endif()

function(moon_set_warnings target)
    if(MSVC)
        target_compile_options(${target} PRIVATE /W4)
        if(MOON_WARNINGS_AS_ERRORS)
            target_compile_options(${target} PRIVATE /WX)
        endif()
    else()
        target_compile_options(${target} PRIVATE
            -Wall -Wextra -Wpedantic -Wshadow
            -Wconversion -Wsign-conversion
            -Wnon-virtual-dtor -Wold-style-cast -Woverloaded-virtual)
        if(MOON_WARNINGS_AS_ERRORS)
            target_compile_options(${target} PRIVATE -Werror)
        endif()
    endif()

    if(MOON_ENABLE_CLANG_TIDY)
        set_target_properties(${target} PROPERTIES
            CXX_CLANG_TIDY "${CLANG_TIDY_EXE};--warnings-as-errors=*")
    endif()
endfunction()