add_library(doctest INTERFACE)
add_library(doctest::doctest ALIAS doctest)
# SYSTEM is important here, else we get W4 warnings from doctest
target_include_directories(doctest SYSTEM INTERFACE ${CMAKE_CURRENT_SOURCE_DIR}/doctest)