#pragma once
#include <moon/Core.h>

namespace moon
{
struct Version
{
    u32 major, minor, patch;
};
Version getVersion();
const char* getBuildConfig();
void printHello();
const char* getPlatformName();
const char* getCompilerName();
} // namespace moon