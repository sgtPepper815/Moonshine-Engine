add_executable(Sandbox src/main.cpp)
target_link_libraries(Sandbox PRIVATE moon::engine)
# Absolute path, so the sandbox finds its assets from every working directory.
target_compile_definitions(Sandbox PRIVATE SANDBOX_ASSET_DIR="${CMAKE_CURRENT_SOURCE_DIR}/assets")

moon_set_warnings(Sandbox)