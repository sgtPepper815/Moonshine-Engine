#include "pch.h"

#include <moon/Assert.h>
#include <moon/utility/Logger.h>

namespace moon
{

std::vector<Log::Entry> Log::s_entries;

namespace
{
// warnings and errors go to stderr, everything else to stdout.
void print(LOG_LEVEL level, std::string_view text)
{
    std::FILE* stream = (level >= LOG_LEVEL_WARNING) ? stderr : stdout;
    std::fprintf(stream, "[%s] %.*s\n", toString(level), static_cast<int>(text.size()), text.data());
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
    case LOG_LEVEL_COUNT:
        break;
    }
    return "UNKNOWN";
}

void Log::message(std::string_view text, LOG_LEVEL level)
{
    MOON_ASSERT(level < LOG_LEVEL_COUNT, "Invalid log level");
    s_entries.push_back({.level = level, .text = std::string(text)});
    print(level, text);
}

void Log::display(LOG_LEVEL minLevel)
{
    for (const Entry& entry : s_entries)
    {
        if (entry.level >= minLevel)
        {
            print(entry.level, entry.text);
        }
    }
}

void Log::clear()
{
    s_entries.clear();
}

} // namespace moon