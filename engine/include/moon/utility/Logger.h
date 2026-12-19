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
    LOG_LEVEL_FATAL,
    LOG_LEVEL_COUNT // number of levels, not a real level
};

enum LOG_CATEGORY : u8
{
    LOG_CATEGORY_CORE,
    LOG_CATEGORY_PLATFORM,
    LOG_CATEGORY_RENDER,
    LOG_CATEGORY_AUDIO,
    LOG_CATEGORY_PHYSICS,
    LOG_CATEGORY_GAME,
    LOG_CATEGORY_COUNT
};

// human-readable name of a level, e.g. "WARNING".
const char* toString(LOG_LEVEL level);
const char* toString(LOG_CATEGORY category);

class Log
{
public:
    static void write(LOG_CATEGORY category, LOG_LEVEL level, std::string_view text);
    static void display(LOG_LEVEL minLevel = LOG_LEVEL_TRACE);
    static void clear();

    static void setMinLevel(LOG_LEVEL level);
    static bool isEnabled(LOG_LEVEL level) { return level >= s_minLevel; }

private:
    struct Entry
    {
        LOG_CATEGORY category;
        LOG_LEVEL level;
        std::string text;
        f64 time;
    };

    static std::vector<Entry> s_entries;
    static LOG_LEVEL s_minLevel;
};

} // namespace moon

#endif