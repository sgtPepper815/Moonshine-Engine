#pragma once
#include <moon/Application.h>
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

class Engine
{
public:
    int run(Application& app);

private:
    int init();
    void shutdown();
};

} // namespace moon