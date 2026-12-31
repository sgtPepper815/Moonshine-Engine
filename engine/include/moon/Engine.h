#pragma once
#include <moon/Application.h>
#include <moon/Core.h>
#include <moon/platform/Window.h>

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
    // Runs without a window, e.g. for tools and tests.
    int run(Application& app);
    int run(Application& app, const WindowDesc& windowDesc);

    // Forwards a window event to the application.
    static void dispatchEvent(Application& app, const WindowEvent& event);

private:
    int runLoop(Application& app, Window* window);
    int init();
    void shutdown();
};

} // namespace moon