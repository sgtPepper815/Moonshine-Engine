#ifndef MOON_MATH_VECTOR_H
#define MOON_MATH_VECTOR_H

#include <cmath>
#include <concepts>
#include <moon/Assert.h>
#include <moon/Core.h>
#include <moon/math/common.h>
#include <type_traits>
#include <utility>

namespace moon::math
{

template <usize N, typename T> struct Vec;

template <typename T> struct Vec<2, T>
{
    T x{};
    T y{};

    constexpr Vec() = default;
    constexpr explicit Vec(T scalar) : x(scalar), y(scalar) {}
    constexpr Vec(T vx, T vy) : x(vx), y(vy) {}

    constexpr const T& operator[](usize i) const
    {
        MOON_ASSERT(i < 2, "Vec2 index out of range");
        return i == 0 ? x : y;
    }

    constexpr T& operator[](usize i) { return const_cast<T&>(std::as_const(*this)[i]); }

    // Pointer to the components, e.g. for glUniform2fv.
    constexpr T* data() { return &x; }
    constexpr const T* data() const { return &x; }
};

template <typename T> struct Vec<3, T>
{
    T x{};
    T y{};
    T z{};

    constexpr Vec() = default;
    constexpr explicit Vec(T scalar) : x(scalar), y(scalar), z(scalar) {}
    constexpr Vec(T vx, T vy, T vz) : x(vx), y(vy), z(vz) {}
    constexpr Vec(const Vec<2, T>& vxy, T vz) : x(vxy.x), y(vxy.y), z(vz) {}

    constexpr const T& operator[](usize i) const
    {
        MOON_ASSERT(i < 3, "Vec3 index out of range");
        return i == 0 ? x : (i == 1 ? y : z);
    }

    constexpr T& operator[](usize i) { return const_cast<T&>(std::as_const(*this)[i]); }

    constexpr T* data() { return &x; }
    constexpr const T* data() const { return &x; }

    // Swizzles
    constexpr Vec<2, T> xy() const { return {x, y}; }

    // Directions. Moonshine uses a right-handed coordinate system like OpenGL:
    // +X is right, +Y is up and the camera looks along -Z (forward).
    static constexpr Vec right() { return {T(1), T(0), T(0)}; }
    static constexpr Vec left() { return {T(-1), T(0), T(0)}; }
    static constexpr Vec up() { return {T(0), T(1), T(0)}; }
    static constexpr Vec down() { return {T(0), T(-1), T(0)}; }
    static constexpr Vec forward() { return {T(0), T(0), T(-1)}; }
    static constexpr Vec back() { return {T(0), T(0), T(1)}; }
};

template <typename T> struct Vec<4, T>
{
    T x{};
    T y{};
    T z{};
    T w{};

    constexpr Vec() = default;
    constexpr explicit Vec(T scalar) : x(scalar), y(scalar), z(scalar), w(scalar) {}
    constexpr Vec(T vx, T vy, T vz, T vw) : x(vx), y(vy), z(vz), w(vw) {}
    constexpr Vec(const Vec<3, T>& vxyz, T vw) : x(vxyz.x), y(vxyz.y), z(vxyz.z), w(vw) {}
    constexpr Vec(const Vec<2, T>& vxy, const Vec<2, T>& vzw) : x(vxy.x), y(vxy.y), z(vzw.x), w(vzw.y) {}

    constexpr const T& operator[](usize i) const
    {
        MOON_ASSERT(i < 4, "Vec4 index out of range");
        return i == 0 ? x : (i == 1 ? y : (i == 2 ? z : w));
    }

    constexpr T& operator[](usize i) { return const_cast<T&>(std::as_const(*this)[i]); }

    constexpr T* data() { return &x; }
    constexpr const T* data() const { return &x; }

    // Swizzles
    constexpr Vec<2, T> xy() const { return {x, y}; }
    constexpr Vec<3, T> xyz() const { return {x, y, z}; }
};

namespace detail
{
// Builds a vector component by component: result[i] = f(i).
template <usize N, typename T, typename F> constexpr Vec<N, T> build(F f)
{
    Vec<N, T> result;
    for (usize i = 0; i < N; ++i)
    {
        result[i] = static_cast<T>(f(i));
    }
    return result;
}
} // namespace detail

// Range-based for: for (f32& value : v) { ... }
template <usize N, typename T> T* begin(Vec<N, T>& v)
{
    return v.data();
}

template <usize N, typename T> T* end(Vec<N, T>& v)
{
    return v.data() + N;
}

template <usize N, typename T> const T* begin(const Vec<N, T>& v)
{
    return v.data();
}

template <usize N, typename T> const T* end(const Vec<N, T>& v)
{
    return v.data() + N;
}

template <usize N, typename T> constexpr bool operator==(const Vec<N, T>& a, const Vec<N, T>& b)
{
    for (usize i = 0; i < N; ++i)
    {
        if (a[i] != b[i])
        {
            return false;
        }
    }
    return true;
}


template <usize N, typename T> constexpr Vec<N, T> operator-(const Vec<N, T>& v)
{
    return detail::build<N, T>([&](usize i) { return -v[i]; });
}

template <usize N, typename T> constexpr Vec<N, T> operator+(const Vec<N, T>& a, const Vec<N, T>& b)
{
    return detail::build<N, T>([&](usize i) { return a[i] + b[i]; });
}

template <usize N, typename T> constexpr Vec<N, T> operator-(const Vec<N, T>& a, const Vec<N, T>& b)
{
    return detail::build<N, T>([&](usize i) { return a[i] - b[i]; });
}

template <usize N, typename T> constexpr Vec<N, T> operator*(const Vec<N, T>& a, const Vec<N, T>& b)
{
    return detail::build<N, T>([&](usize i) { return a[i] * b[i]; });
}

template <usize N, typename T> constexpr Vec<N, T> operator/(const Vec<N, T>& a, const Vec<N, T>& b)
{
    return detail::build<N, T>([&](usize i) { return a[i] / b[i]; });
}

// VECTOR AND SCALAR
template <usize N, typename T> constexpr Vec<N, T> operator*(const Vec<N, T>& v, std::type_identity_t<T> scalar)
{
    return detail::build<N, T>([&](usize i) { return v[i] * scalar; });
}

template <usize N, typename T> constexpr Vec<N, T> operator*(std::type_identity_t<T> scalar, const Vec<N, T>& v)
{
    return v * scalar;
}

template <usize N, typename T> constexpr Vec<N, T> operator/(const Vec<N, T>& v, std::type_identity_t<T> scalar)
{
    return detail::build<N, T>([&](usize i) { return v[i] / scalar; });
}

// --- Compound assignment ---

template <usize N, typename T> constexpr Vec<N, T>& operator+=(Vec<N, T>& a, const Vec<N, T>& b)
{
    return a = a + b;
}

template <usize N, typename T> constexpr Vec<N, T>& operator-=(Vec<N, T>& a, const Vec<N, T>& b)
{
    return a = a - b;
}

template <usize N, typename T> constexpr Vec<N, T>& operator*=(Vec<N, T>& a, const Vec<N, T>& b)
{
    return a = a * b;
}

template <usize N, typename T> constexpr Vec<N, T>& operator/=(Vec<N, T>& a, const Vec<N, T>& b)
{
    return a = a / b;
}

template <usize N, typename T> constexpr Vec<N, T>& operator*=(Vec<N, T>& v, std::type_identity_t<T> scalar)
{
    return v = v * scalar;
}

template <usize N, typename T> constexpr Vec<N, T>& operator/=(Vec<N, T>& v, std::type_identity_t<T> scalar)
{
    return v = v / scalar;
}

template <usize N, typename T> constexpr T dot(const Vec<N, T>& a, const Vec<N, T>& b)
{
    T result{};
    for (usize i = 0; i < N; ++i)
    {
        result += a[i] * b[i];
    }
    return result;
}

template <typename T> constexpr Vec<3, T> cross(const Vec<3, T>& a, const Vec<3, T>& b)
{
    return {a.y * b.z - a.z * b.y, a.z * b.x - a.x * b.z, a.x * b.y - a.y * b.x};
}

template <usize N, typename T> constexpr T lengthSquared(const Vec<N, T>& v)
{
    return dot(v, v);
}

template <usize N, std::floating_point T> T length(const Vec<N, T>& v)
{
    return std::sqrt(dot(v, v));
}

template <usize N, std::floating_point T> T distance(const Vec<N, T>& a, const Vec<N, T>& b)
{
    return length(b - a);
}

template <usize N, std::floating_point T> Vec<N, T> normalize(const Vec<N, T>& v)
{
    const T len = length(v);
    MOON_ASSERT(len > T(0), "Cannot normalize a zero-length vector");
    return v / len;
}

// Linear interpolation: t = 0 gives a, t = 1 gives b.
template <usize N, std::floating_point T>
constexpr Vec<N, T> lerp(const Vec<N, T>& a, const Vec<N, T>& b, std::type_identity_t<T> t)
{
    return a + (b - a) * t;
}

template <usize N, std::floating_point T>
bool nearlyEqual(const Vec<N, T>& a, const Vec<N, T>& b, std::type_identity_t<T> epsilon = T(1e-5))
{
    for (usize i = 0; i < N; ++i)
    {
        if (!nearlyEqual(a[i], b[i], epsilon))
        {
            return false;
        }
    }
    return true;
}

using Vec2f = Vec<2, f32>;
using Vec3f = Vec<3, f32>;
using Vec4f = Vec<4, f32>;
using Vec2i = Vec<2, i32>;
using Vec3i = Vec<3, i32>;
using Vec4i = Vec<4, i32>;

// data(), begin() and end() rely on the components lying directly next to each other in memory.
static_assert(sizeof(Vec2f) == 2 * sizeof(f32), "Vec2f must be tightly packed");
static_assert(sizeof(Vec3f) == 3 * sizeof(f32), "Vec3f must be tightly packed");
static_assert(sizeof(Vec4f) == 4 * sizeof(f32), "Vec4f must be tightly packed");
static_assert(std::is_standard_layout_v<Vec4f>, "Vec4f must have standard layout");
static_assert(std::is_trivially_copyable_v<Vec4f>, "Vec4f must be trivially copyable (memcpy into GPU buffers)");

} // namespace moon::math

#endif
