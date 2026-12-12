#include "pch.h"

#include <moon/Engine.h>

namespace moon
{
Version getVersion()
{
    return {.major = MOON_VERSION_MAJOR, .minor = MOON_VERSION_MINOR, .patch = MOON_VERSION_PATCH};
}

const char* getBuildConfig()
{
#if defined(MOON_DIST)
    return "Dist";
#elif defined(MOON_DEBUG)
    return "Debug";
#else
    return "Release";
#endif
}

void printHello()
{
    Version version = getVersion();
    std::puts(
        std::format("Moonshine Engine v{}.{}.{} [{}]", version.major, version.minor, version.patch, getBuildConfig())
            .c_str());
}
} // namespace moon
