add_executable(Sandbox src/main.cpp)
target_link_libraries(Sandbox PRIVATE moon::engine)

MOON_SET_WARNINGS(Sandbox)