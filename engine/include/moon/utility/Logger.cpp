#include "pch.h"

#include <chrono>
#include <moon/Assert.h>
#include <moon/utility/Logger.h>

namespace moon
{

std::vector<Log::Entry> Log::s_entries;

#if defined(MOON_DEBUG)
LOG_LEVEL Log::s_minLevel = LOG_LEVEL_TRACE;
#else
LOG_LEVEL Log::s_minLevel = LOG_LEVEL_INFO;
#endif

namespace
{
// get time since app started
f64 timeSinceStart()
{
    static const auto start = std::chrono::steady_clock::now();
    const auto now = std::chrono::steady_clock::now();
    return std::chrono::duration<f64>(now - start).count();
}

// warnings and errors go to stderr, everything else to stdout.
void print(LOG_CATEGORY category, LOG_LEVEL level, std::string_view text, f64 time)
{
    std::FILE* stream = (level >= LOG_LEVEL_WARNING) ? stderr : stdout;
    const std::string line =
        std::format("[{:8.3f}] [{:<8}] [{:<7}] {}\n", time, toString(category), toString(level), text);
    std::fputs(line.c_str(), stream);
}
} // namespace

const char* toString(LOG_LEVEL level)
{
    switch (level)
    {
    case LOG_LEVEL_TRACE:
        return "TRACE";
    case LOG_LEVEL_DEBUG:
        return "DEBUG";
    case LOG_LEVEL_INFO:
        return "INFO";
    case LOG_LEVEL_WARNING:
        return "WARNING";
    case LOG_LEVEL_ERROR:
        return "ERROR";
    case LOG_LEVEL_FATAL:
        return "FATAL";
    case LOG_LEVEL_COUNT:
        break;
    }
    return "UNKNOWN";
}

const char* toString(LOG_CATEGORY category)
{
    switch (category)
    {
    case LOG_CATEGORY_CORE:
        return "CORE";
    case LOG_CATEGORY_PLATFORM:
        return "PLATFORM";
    case LOG_CATEGORY_RENDER:
        return "RENDER";
    case LOG_CATEGORY_AUDIO:
        return "AUDIO";
    case LOG_CATEGORY_PHYSICS:
        return "PHYSICS";
    case LOG_CATEGORY_GAME:
        return "GAME";
    case LOG_CATEGORY_COUNT:
        break;
    }
    return "UNKNOWN";
}

void Log::setMinLevel(LOG_LEVEL level)
{
    s_minLevel = level;
}

void Log::write(LOG_CATEGORY category, LOG_LEVEL level, std::string_view text)
{
    if (!isEnabled(level))
    {
        return;
    }
    const f64 time =timeSinceStart();
    MOON_ASSERT(category < LOG_CATEGORY_COUNT, "Invalid log category");
    MOON_ASSERT(level < LOG_LEVEL_COUNT, "Invalid log level");
    s_entries.push_back({.category = category, .level = level, .text = std::string(text), .time = time});
    print(category, level, text, time);
}

void Log::display(LOG_LEVEL minLevel)
{
    for (const Entry& entry : s_entries)
    {
        if (entry.level >= minLevel)
        {
            print(entry.category, entry.level, entry.text, entry.time);
        }
    }
}

void Log::clear()
{
    s_entries.clear();
}

} // namespace moon