#include <doctest.h>
#include <moon/Engine.h>

TEST_CASE("Engine version")
{
    const moon::Version version = moon::getVersion();
    CHECK(version.major == 0);
    CHECK(version.minor == 1);
    CHECK(version.patch == 0);

    const char* buildConfig = moon::getBuildConfig();
    CHECK(buildConfig != nullptr);
}