#ifndef MOON_LOGGER_H
#define MOON_LOGGER_H

#include <moon/Core.h>
#include <string>
#include <string_view>
#include <vector>
#include <cstdlib>
#include <format>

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
    static bool isEnabled(LOG_LEVEL level) { return level == LOG_LEVEL_FATAL || level >= s_minLevel; }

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

// Logs a message with std::format syntax, e.g. MOON_LOG_INFO(RENDER, "Loaded {} meshes", count).
// The text is only formatted if the level is enabled.
#define MOON_LOG(category, level, ...)                                                                                 \
    do                                                                                                                 \
    {                                                                                                                  \
        if (::moon::Log::isEnabled(level))                                                                             \
        {                                                                                                              \
            ::moon::Log::write(::moon::LOG_CATEGORY_##category, level, std::format(__VA_ARGS__));                      \
        }                                                                                                              \
    } while (0)

#define MOON_LOG_TRACE(category, ...) MOON_LOG(category, ::moon::LOG_LEVEL_TRACE, __VA_ARGS__)
#define MOON_LOG_DEBUG(category, ...) MOON_LOG(category, ::moon::LOG_LEVEL_DEBUG, __VA_ARGS__)
#define MOON_LOG_INFO(category, ...) MOON_LOG(category, ::moon::LOG_LEVEL_INFO, __VA_ARGS__)
#define MOON_LOG_WARNING(category, ...) MOON_LOG(category, ::moon::LOG_LEVEL_WARNING, __VA_ARGS__)
#define MOON_LOG_ERROR(category, ...) MOON_LOG(category, ::moon::LOG_LEVEL_ERROR, __VA_ARGS__)

// Logs the message, stops in the debugger and ends the program. Always active.
#define MOON_LOG_FATAL(category, ...)                                                                                  \
    do                                                                                                                 \
    {                                                                                                                  \
        ::moon::Log::write(::moon::LOG_CATEGORY_##category, ::moon::LOG_LEVEL_FATAL, std::format(__VA_ARGS__));        \
        MOON_DEBUG_BREAK();                                                                                            \
        std::abort();                                                                                                  \
    } while (0)

#endif