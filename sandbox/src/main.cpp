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

    void onUpdate(f64 deltaTime) override
    {
        ++m_frame;
        MOON_LOG_TRACE(GAME, "Frame {} ({:.3f} ms)", m_frame, deltaTime * 1000.0);

        if (m_frame >= 3)
        {
            quit();
        }
    }

    void onShutdown() override { MOON_LOG_INFO(GAME, "Sandbox shutting down"); }

private:
    u32 m_frame = 0;
};

int main()
{
    SandboxApp app;
    moon::Engine engine;
    return engine.run(app);
}
