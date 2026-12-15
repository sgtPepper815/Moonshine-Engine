#pragma once

#include <cstddef>
#include <cstdint>

#if defined(_WIN32)
    #define MOON_PLATFORM_WINDOWS 1
#elif defined(__linux__)
    #define MOON_PLATFORM_LINUX 1
#else
    #error "Platform not supported by Moonshine"
#endif

#if defined(__clang__)
    #define MOON_COMPILER_CLANG 1
#elif defined(_MSC_VER)
    #define MOON_COMPILER_MSVC 1
#elif defined(__GNUC__)
    #define MOON_COMPILER_GCC 1
#else
    #error "Compiler not supported"
#endif

//? force inline
#if defined(MOON_COMPILER_MSVC)
    #define MOON_FORCE_INLINE __forceinline
#else
    #define MOON_FORCE_INLINE inline __attribute__((always_inline))
#endif

//? Bit helper
#define MOON_BIT(x) (1ull << (x))

//? export
#define MOON_API

//? assert
#if defined(MOON_PLATFORM_WINDOWS)
    #define MOON_DEBUG_BREAK() __debugbreak()
#elif defined(MOON_PLATFORM_LINUX)
    #include <csignal>
    #define MOON_DEBUG_BREAK() std::raise(SIGTRAP)
#endif

#if !defined(MOON_DIST)
    #define MOON_ENABLE_ASSERTS 1
#endif

namespace moon
{

using u8 = std::uint8_t;
using u16 = std::uint16_t;
using u32 = std::uint32_t;
using u64 = std::uint64_t;

using i8 = std::int8_t;
using i16 = std::int16_t;
using i32 = std::int32_t;
using i64 = std::int64_t;

using f32 = float;
using f64 = double;

using usize = std::size_t;
using isize = std::ptrdiff_t;

static_assert(sizeof(f32) == 4, "f32 must be 4 bytes");
static_assert(sizeof(f64) == 8, "f64 must be 8 bytes");
static_assert(sizeof(usize) == 8, "Moonshine requires a 64-bit system");

} // namespace moon