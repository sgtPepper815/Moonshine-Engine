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
    const Version version = getVersion();
    std::puts(std::format("Moonshine Engine v{}.{}.{} [{}] ({}, {})", version.major, version.minor, version.patch,
                          getBuildConfig(), getPlatformName(), getCompilerName())
                  .c_str());
}

const char* getPlatformName()
{
#if defined(MOON_PLATFORM_WINDOWS)
    return "Windows";                     
#elif defined(MOON_PLATFORM_LINUX)
    return "Linux";
#endif
}

const char* getCompilerName()
{
#if defined(MOON_COMPILER_CLANG)
    return "Clang";
#elif defined(MOON_COMPILER_MSVC)
    return "MSVC";
#elif defined(MOON_COMPILER_GCC)
    return "GCC";
#endif
}
} // namespace moon
