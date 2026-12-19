#ifndef MOON_MATH_COMMON_H
#define MOON_MATH_COMMON_H

#include <cmath>
#include <concepts>
#include <moon/Core.h>
#include <numbers>

namespace moon::math
{

// Pi in the precision of T, e.g. pi<f32>().
template <std::floating_point T> constexpr T pi()
{
    return std::numbers::pi_v<T>;
}

template <std::floating_point T> constexpr T toRadians(T degrees)
{
    return degrees * (pi<T>() / T(180));
}

template <std::floating_point T> constexpr T toDegrees(T radians)
{
    return radians * (T(180) / pi<T>());
}

// True if a and b differ by at most epsilon. Use this instead of == for floating point values.
template <std::floating_point T> bool nearlyEqual(T a, T b, T epsilon = T(1e-5))
{
    return std::abs(a - b) <= epsilon;
}

} // namespace moon::math

#endif // MOON_MATH_COMMON_H
