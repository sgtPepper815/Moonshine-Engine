#pragma once
#include <moon/Core.h>

#include <string_view>

// Groups that show up in RenderDoc and in driver debug messages.
// Everything here does nothing in Dist builds and without a window.
namespace moon::renderer
{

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
