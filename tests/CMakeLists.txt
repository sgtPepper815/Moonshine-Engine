add_executable(MoonTests 
	TestMain.cpp 
	EngineTests.cpp 
	CoreTests.cpp
	AssertTests.cpp
	LogTests.cpp
	ShaderTests.cpp
	ResourceTests.cpp)

target_link_libraries(MoonTests PRIVATE moon::engine doctest::doctest)
MOON_SET_WARNINGS(MoonTests)
add_test(NAME MoonTests COMMAND MoonTests)
set_target_properties(MoonTests PROPERTIES CXX_CLANG_TIDY "")

target_compile_definitions(MoonTests PRIVATE DOCTEST_CONFIG_USE_STD_HEADERS)