#include <doctest.h>
#include <string_view>
#include <moon/utility/Logger.h>

TEST_CASE("Log: toString")
{
    CHECK(std::string_view(moon::toString(moon::LOG_LEVEL_WARNING)) == "WARNING");
    CHECK(std::string_view(moon::toString(moon::LOG_CATEGORY_RENDER)) == "RENDER");
}

TEST_CASE("Log: min level filter")
{
    moon::Log::setMinLevel(moon::LOG_LEVEL_WARNING);
    CHECK_FALSE(moon::Log::isEnabled(moon::LOG_LEVEL_INFO));
    CHECK(moon::Log::isEnabled(moon::LOG_LEVEL_ERROR));
    CHECK(moon::Log::isEnabled(moon::LOG_LEVEL_FATAL));
    moon::Log::setMinLevel(moon::LOG_LEVEL_TRACE);
}