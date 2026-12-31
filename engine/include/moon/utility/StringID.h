#pragma once
#include <moon/Core.h>

#include <functional>
#include <string_view>

namespace moon
{

// Hash of a string (64-bit FNV-1a), cheap to copy and compare. Use "name"_sid for literals,
// it is hashed at compile time.
class StringID
{
public:
    constexpr StringID() = default;
    constexpr explicit StringID(std::string_view text) : m_value(hash(text)) {}

    constexpr u64 value() const { return m_value; }
    constexpr bool operator==(const StringID&) const = default;

private:
    static constexpr u64 hash(std::string_view text)
    {
        u64 result = 0xcbf29ce484222325ull;
        for (const char c : text)
        {
            result ^= static_cast<u8>(c);
            result *= 0x100000001b3ull;
        }
        return result;
    }

    u64 m_value = 0;
};

inline namespace literals
{
consteval StringID operator""_sid(const char* text, usize length)
{
    return StringID(std::string_view(text, length));
}
} // namespace literals

} // namespace moon

template <> struct std::hash<moon::StringID>
{
    std::size_t operator()(const moon::StringID& id) const noexcept { return static_cast<std::size_t>(id.value()); }
};
