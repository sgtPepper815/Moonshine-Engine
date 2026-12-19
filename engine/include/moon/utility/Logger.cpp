#include "pch.h"

#include <chrono>
#include <moon/Assert.h>
#include <moon/utility/Logger.h>

#if defined(MOON_PLATFORM_WINDOWS)
    #define WIN32_LEAN_AND_MEAN
    #define NOMINMAX
    #include <windows.h>
#elif defined(MOON_PLATFORM_LINUX)
    #include <unistd.h>
#endif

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

const char* colorOf(LOG_LEVEL level)
{
    switch (level)
    {
    case LOG_LEVEL_TRACE:
        return "\x1b[90m"; // gray
    case LOG_LEVEL_DEBUG:
        return "\x1b[36m"; // cyan
    case LOG_LEVEL_INFO:
        return "\x1b[32m"; // green
    case LOG_LEVEL_WARNING:
        return "\x1b[33m"; // yellow
    case LOG_LEVEL_ERROR:
        return "\x1b[31m"; // red
    case LOG_LEVEL_FATAL:
        return "\x1b[97;41m"; // white on red bg
    case LOG_LEVEL_COUNT:
        break;
    }
    return "";
}

bool isColorSupported(std::FILE* stream)
{
#if defined(MOON_PLATFORM_WINDOWS)
    HANDLE hConsoleHandle = GetStdHandle(stream == stderr ? STD_ERROR_HANDLE : STD_OUTPUT_HANDLE);
    if (hConsoleHandle == nullptr || hConsoleHandle == INVALID_HANDLE_VALUE)
        return false;

    DWORD mode = 0;

    if (!GetConsoleMode(hConsoleHandle, &mode))
    {
        return false;
    }

    return SetConsoleMode(hConsoleHandle, mode | ENABLE_VIRTUAL_TERMINAL_PROCESSING) != 0;

#elif defined(MOON_PLATFORM_LINUX)
    return isatty(fileno(stream)) != 0;
#endif
}

// warnings and errors go to stderr, everything else to stdout.
void print(LOG_CATEGORY category, LOG_LEVEL level, std::string_view text, f64 time)
{
    std::FILE* stream = (level >= LOG_LEVEL_WARNING) ? stderr : stdout;
    static const bool colorStdout = isColorSupported(stdout);
    static const bool colorStderr = isColorSupported(stderr);
    const bool useColor = (stream == stderr) ? colorStderr : colorStdout;

    const char* colorStart = useColor ? colorOf(level) : "";
    const char* colorEnd = useColor ? "\x1b[0m" : "";

    const std::string line = std::format("{}[{:8.3f}] [{:<8}] [{:<7}] {}{}\n", colorStart, time, toString(category),
                                         toString(level), text, colorEnd);
    std::fputs(line.c_str(), stream);
    std::fflush(stream);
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
    const f64 time = timeSinceStart();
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