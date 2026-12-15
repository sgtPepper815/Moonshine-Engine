#ifndef ASSERT_H
#define ASSERT_H

#include <cstdlib>
#include <moon/Core.h>

namespace moon::internal
{
void reportAssertFailure(const char* kind, const char* expr, const char* msg, const char* file, int line);
}

#if defined(MOON_ENABLE_ASSERTS)

    #define MOON_ASSERT(cond, msg)                                                                                     \
        do                                                                                                             \
        {                                                                                                              \
            if (!(cond))                                                                                               \
            {                                                                                                          \
                ::moon::internal::reportAssertFailure("ASSERT", #cond, msg, __FILE__, __LINE__);                         \
                MOON_DEBUG_BREAK();                                                                                    \
                std::abort();                                                                                          \
            }                                                                                                          \
        } while (0)

    #define MOON_VERIFY(expr, msg)                                                                                     \
        do                                                                                                             \
        {                                                                                                              \
            if (!(expr))                                                                                               \
            {                                                                                                          \
                ::moon::internal::reportAssertFailure("VERIFY", #expr, msg, __FILE__, __LINE__);                         \
                MOON_DEBUG_BREAK();                                                                                    \
                std::abort();                                                                                          \
            }                                                                                                          \
        } while (0)

    #define MOON_ENSURE(cond, msg)                                                                                     \
        ((cond) ? true : (::moon::internal::reportAssertFailure("ENSURE", #cond, msg, __FILE__, __LINE__), false))

#else

    #define MOON_ASSERT(cond, msg)                                                                                     \
        do                                                                                                             \
        {                                                                                                              \
            (void)sizeof(cond);                                                                                        \
        } while (0)

    #define MOON_VERIFY(expr, msg)                                                                                     \
        do                                                                                                             \
        {                                                                                                              \
            (void)(expr);                                                                                              \
        } while (0)

    #define MOON_ENSURE(cond, msg) (static_cast<bool>(cond))

#endif
#endif