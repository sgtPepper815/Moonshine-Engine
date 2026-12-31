#pragma once
#include <moon/Core.h>

#include <string_view>

// Names and groups that show up in RenderDoc and in driver debug messages.
// Everything here does nothing in Dist builds and without a window.
namespace moon::renderer
{

enum class GPU_OBJECT : u8
{
    BUFFER,
    SHADER,
    PROGRAM,
    VERTEX_ARRAY,
    TEXTURE,
    SAMPLER,
    FRAMEBUFFER,
    RENDERBUFFER,
    QUERY,
    PROGRAM_PIPELINE
};

// The object has to exist already, so create it with glCreate* and not with glGen*.
void setObjectLabel(GPU_OBJECT type, u32 id, std::string_view label);

// Every push needs a matching pop, prefer MOON_GPU_SCOPE.
void pushDebugGroup(std::string_view name);
void popDebugGroup();

class DebugGroup
{
public:
    explicit DebugGroup(std::string_view name) { pushDebugGroup(name); }
    ~DebugGroup() { popDebugGroup(); }

    DebugGroup(const DebugGroup&) = delete;
    DebugGroup& operator=(const DebugGroup&) = delete;
    DebugGroup(DebugGroup&&) = delete;
    DebugGroup& operator=(DebugGroup&&) = delete;
};

} // namespace moon::renderer

#define MOON_CONCAT_IMPL(a, b) a##b
#define MOON_CONCAT(a, b) MOON_CONCAT_IMPL(a, b)

// Groups all GPU commands until the end of the current scope.
#if !defined(MOON_DIST)
    #define MOON_GPU_SCOPE(name) const ::moon::renderer::DebugGroup MOON_CONCAT(moonGpuScope, __LINE__)(name)
#else
    #define MOON_GPU_SCOPE(name) ((void)0)
#endif
