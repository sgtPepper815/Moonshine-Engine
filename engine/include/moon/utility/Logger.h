#ifndef MOON_LOGGER_H
#define MOON_LOGGER_H

#include <moon/Core.h>
#include <string>
#include <string_view>
#include <vector>

namespace moon
{

enum LOG_LEVEL : u8
{
    LOG_LEVEL_TRACE,
    LOG_LEVEL_DEBUG,
    LOG_LEVEL_INFO,
    LOG_LEVEL_WARNING,
    LOG_LEVEL_ERROR,
    LOG_LEVEL_COUNT // number of levels, not a real level
};

// human-readable name of a level, e.g. "WARNING".
const char* toString(LOG_LEVEL level);

class Log
{
public:
    static void message(std::string_view text, LOG_LEVEL level = LOG_LEVEL_INFO);
    static void display(LOG_LEVEL minLevel = LOG_LEVEL_TRACE);
    static void clear();

private:
    struct Entry
    {
        LOG_LEVEL level;
        std::string text;
    };

    static std::vector<Entry> s_entries;
};

} // namespace moon

#endif