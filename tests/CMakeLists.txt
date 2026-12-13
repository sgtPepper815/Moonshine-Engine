add_executable(MoonTests TestMain.cpp EngineTests.cpp)
target_link_libraries(MoonTests PRIVATE moon::engine doctest::doctest)
MOON_SET_WARNINGS(MoonTests)
add_test(NAME MoonTests COMMAND MoonTests)