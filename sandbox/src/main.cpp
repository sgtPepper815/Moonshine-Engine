#include <iostream>
#include <moon/Assert.h>
#include <moon/Engine.h>
#include <moon/Math.h>
#include <moon/utility/Logger.h>

using namespace moon;
using namespace moon::math;

class SandboxApp : public moon::Application
{
public:
    void onInit() override
    {
        printHello();

        moon::Log::display(moon::LOG_LEVEL_WARNING);

        moon::Log::write(moon::LOG_CATEGORY_CORE, moon::LOG_LEVEL_TRACE, "trace");
        moon::Log::write(moon::LOG_CATEGORY_RENDER, moon::LOG_LEVEL_INFO, "info");
        moon::Log::write(moon::LOG_CATEGORY_GAME, moon::LOG_LEVEL_ERROR, "error");

        MOON_LOG_TRACE(CORE, "Engine starting");
        MOON_LOG_INFO(RENDER, "Loaded {} meshes in {:.2f} ms", 3, 4.2);
        MOON_LOG_WARNING(GAME, "Player health low: {}", 12);
        MOON_LOG_ERROR(PHYSICS, "Body {} fell out of the world", 7);

        Vec3f vector = {1.1f, 2.30f, 3.4f};
        Vec3f vector2 = {1.0f, 2.30f, 3.4f};

        float result = dot(vector, vector2);

        std::cout << result << '\n';
    }

    void onWindowResize(u32 width, u32 height) override { MOON_LOG_INFO(GAME, "Resized to {}x{}", width, height); }

    void onWindowFocus(bool focused) override { MOON_LOG_INFO(GAME, "Focus {}", focused ? "gained" : "lost"); }

    bool onWindowClose() override
    {
        MOON_LOG_INFO(GAME, "Close requested");
        return true;
    }

    void onShutdown() override { MOON_LOG_INFO(GAME, "Sandbox shutting down"); }
};

int main()
{
    SandboxApp app;
    moon::Engine engine;
    const WindowDesc windowDesc{
        .title = "Moonshine Sandbox", .width = 1280, .height = 720, .fullscreen = false, .vsync = true};
    return engine.run(app, windowDesc);
}
