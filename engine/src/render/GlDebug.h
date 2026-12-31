#pragma once
#include <moon/Core.h>

#include <string_view>

// Engine internal
namespace moon::internal
{

enum class GPU_OBJECT : u8
{
    BUFFER,
    PROGRAM,
    VERTEX_ARRAY
};

// Routes OpenGL debug messages to the log. Needs a current context with loaded functions.
void enableGlDebugOutput();

// Name shown in RenderDoc and in driver debug messages, does nothing in Dist builds.
// The object has to exist already (glCreate*, not glGen*).
void setObjectLabel(GPU_OBJECT type, u32 id, std::string_view label);

} // namespace moon::internal
