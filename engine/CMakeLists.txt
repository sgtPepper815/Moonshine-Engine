add_library(MoonEngine STATIC 
    src/Engine.cpp 
    src/Assert.cpp 
    src/render/GlContext.cpp
    src/render/GlDebug.cpp
    src/render/Renderer.cpp
    src/render/Shader.cpp
    src/render/ShaderSource.cpp
    src/render/Resources.cpp
    src/render/VertexLayout.cpp
    include/moon/utility/Logger.cpp

    include/moon/Engine.h 
    include/moon/Core.h
    include/moon/Assert.h
    include/moon/Math.h 
    include/moon/math/vector.h 
    include/moon/math/matrix.h
    include/moon/math/common.h
     
    
    include/moon/utility/Logger.h  "include/moon/math/common.h" "include/moon/Application.h"
    include/moon/platform/Window.h
    include/moon/render/Renderer.h
    include/moon/render/Debug.h
    include/moon/render/Shader.h
    include/moon/render/ShaderSource.h
    include/moon/utility/StringID.h
    include/moon/utility/HandlePool.h
    include/moon/render/Resources.h
    include/moon/render/VertexLayout.h
    src/render/ResourcesInternal.h
    src/render/GlContext.h
    src/render/GlDebug.h)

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

# Platform layer. A separate target, so that GLFW's include directories are not visible
# to the rest of the engine or to anything that links against it.
add_library(MoonPlatform OBJECT src/platform/GlfwWindow.cpp)
target_include_directories(MoonPlatform PRIVATE $<TARGET_PROPERTY:MoonEngine,INTERFACE_INCLUDE_DIRECTORIES> src)
target_compile_definitions(MoonPlatform PRIVATE
    $<TARGET_PROPERTY:MoonEngine,INTERFACE_COMPILE_DEFINITIONS>
    GLFW_INCLUDE_NONE)
target_link_libraries(MoonPlatform PRIVATE glfw)
moon_set_warnings(MoonPlatform)

target_link_libraries(MoonEngine PRIVATE MoonPlatform glad::glad)