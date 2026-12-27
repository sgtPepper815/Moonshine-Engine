#include <doctest.h>
#include <moon/Engine.h>

namespace
{
class CountingApp : public moon::Application
{
public:
    moon::u32 initCount = 0;
    moon::u32 updateCount = 0;
    moon::u32 shutdownCount = 0;

    void onInit() override { ++initCount; }

    void onUpdate(moon::f64 /* deltaTime */) override
    {
        ++updateCount;
        if (updateCount >= 3)
        {
            quit();
        }
    }

    void onShutdown() override { ++shutdownCount; }
};
} // namespace

TEST_CASE("Engine: application lifecycle")
{
    CountingApp app;
    moon::Engine engine;

    CHECK(engine.run(app) == 0);

    CHECK(app.initCount == 1);
    CHECK(app.updateCount == 3);
    CHECK(app.shutdownCount == 1);
    CHECK_FALSE(app.isRunning());
}

TEST_CASE("Engine version")
{
    const moon::Version version = moon::getVersion();
    CHECK(version.major == 0);
    CHECK(version.minor == 1);
    CHECK(version.patch == 0);

    const char* buildConfig = moon::getBuildConfig();
    CHECK(buildConfig != nullptr);
}