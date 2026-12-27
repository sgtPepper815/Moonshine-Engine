add_library(MoonEngine STATIC 
    src/Engine.cpp 
    src/Assert.cpp 
    include/moon/utility/Logger.cpp

    include/moon/Engine.h 
    include/moon/Core.h
    include/moon/Assert.h
    include/moon/Math.h 
    include/moon/math/vector.h 
    include/moon/math/matrix.h
    include/moon/math/common.h
     
    
    include/moon/utility/Logger.h  "include/moon/math/common.h" "include/moon/Application.h")

add_library(moon::engine ALIAS MoonEngine)

target_include_directories(MoonEngine PUBLIC include)
target_include_directories(MoonEngine PRIVATE src)

target_compile_definitions(MoonEngine
    PUBLIC
    $<$<CONFIG:Debug>:MOON_DEBUG>
    $<$<NOT:$<CONFIG:Debug>>:MOON_RELEASE>
    $<$<BOOL:${MOON_DIST}>:MOON_DIST>
    PRIVATE
    MOON_VERSION_MAJOR=${PROJECT_VERSION_MAJOR}
    MOON_VERSION_MINOR=${PROJECT_VERSION_MINOR}
    MOON_VERSION_PATCH=${PROJECT_VERSION_PATCH}
)

target_precompile_headers(MoonEngine PRIVATE src/pch.h)

moon_set_warnings(MoonEngine)