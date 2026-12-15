add_executable(Sandbox src/main.cpp)
target_link_libraries(Sandbox PRIVATE moon::engine)

moon_set_warnings(Sandbox)