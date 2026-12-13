cmake_minimum_required(VERSION 3.25)

project(Moonshine VERSION 0.1.0 LANGUAGES  C CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

set(CMAKE_RUNTIME_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR}/bin)
set(CMAKE_ARCHIVE_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR}/lib)

option(MOON_DIST "Distribution-Build" OFF)

list(APPEND CMAKE_MODULE_PATH ${CMAKE_SOURCE_DIR}/cmake)
include(CompilerWarnings)
include(Sanitizers)

option(MOON_BUILD_TESTS "Unit-Tests" ON)
enable_testing()
add_subdirectory(thirdparty)
if(MOON_BUILD_TESTS)
	add_subdirectory(tests)
endif()

add_subdirectory(engine)
add_subdirectory(sandbox)
