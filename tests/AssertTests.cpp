#include <doctest.h>
#include <moon/Assert.h>

TEST_CASE("MOON_ASSERT passes on true")
{
    MOON_ASSERT(1 + 1 == 2, "Math works");
    CHECK(true);
}

TEST_CASE("MOON_VERIFY always evaluates the expression")
{
    int counter = 0;
    MOON_VERIFY(++counter == 1, "Counter should be 1");
    CHECK(counter == 1);
}

TEST_CASE("MOON_ENSURE returns the condition and continues")
{
    CHECK(MOON_ENSURE(true, "Should pass") == true);
    CHECK(MOON_ENSURE(false, "Expected failure in test") == false);
}