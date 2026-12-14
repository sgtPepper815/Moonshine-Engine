#include <doctest.h>
#include <moon/Core.h>
#include <moon/Engine.h>

TEST_CASE("MOON_BIT")
{
    CHECK(MOON_BIT(0) == 1);
    CHECK(MOON_BIT(3) == 8);
    CHECK(MOON_BIT(40) == 1099511627776ull);       // 2^40
    CHECK(MOON_BIT(63) == 9223372036854775808ull); // highest Bit
}

TEST_CASE("Platform and compiler names")
{
    CHECK(moon::getPlatformName() != nullptr);
    CHECK(moon::getCompilerName() != nullptr);
}