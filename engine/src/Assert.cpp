#include "pch.h"
#include <moon/Assert.h>

namespace moon::internal
{
void reportAssertFailure(const char* kind, const char* expr, const char* msg, const char* file, int line)
{
    std::fprintf(stderr, "[%s FAILED] %s\n", kind, expr);
    std::fprintf(stderr, "  Message: %s\n", msg);
    std::fprintf(stderr, "  At: %s:%d\n", file, line);
    std::fflush(stderr);
}
} // namespace moon::internal