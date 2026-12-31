add_library(doctest INTERFACE)
add_library(doctest::doctest ALIAS doctest)
# SYSTEM is important here, else we get W4 warnings from doctest
target_include_directories(doctest SYSTEM INTERFACE ${CMAKE_CURRENT_SOURCE_DIR}/doctest)

# GLFW: only used by the platform layer, see engine/CMakeLists.txt
include(FetchContent)
set(GLFW_BUILD_DOCS OFF CACHE BOOL "" FORCE)
set(GLFW_BUILD_TESTS OFF CACHE BOOL "" FORCE)
set(GLFW_BUILD_EXAMPLES OFF CACHE BOOL "" FORCE)
set(GLFW_INSTALL OFF CACHE BOOL "" FORCE)
FetchContent_Declare(glfw
    GIT_REPOSITORY https://github.com/glfw/glfw.git
    GIT_TAG 3.4
    GIT_SHALLOW TRUE
    SYSTEM)
FetchContent_MakeAvailable(glfw)

# OpenGL loader, generated with glad 2.0.8: glad --api gl:core=4.6 --extensions "" c
add_library(glad STATIC glad/src/gl.c)
add_library(glad::glad ALIAS glad)
target_include_directories(glad SYSTEM PUBLIC ${CMAKE_CURRENT_SOURCE_DIR}/glad/include)
