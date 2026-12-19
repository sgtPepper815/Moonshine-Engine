#ifndef MOON_MATH_MATRIX_H
#define MOON_MATH_MATRIX_H

#include <concepts>
#include <moon/Assert.h>
#include <moon/Core.h>
#include <moon/math/vector.h>
#include <type_traits>
#include <utility>

namespace moon::math
{

template <usize N, typename T> struct Mat
{
    static_assert(N >= 2 && N <= 4, "Only 2x2, 3x3 and 4x4 matrices are supported!");

    Vec<N, T> columns[N];

    // Identity matrix.
    constexpr Mat()
    {
        for (usize i = 0; i < N; ++i)
        {
            columns[i][i] = T(1);
        }
    }

    static constexpr Mat fromColumns(const Vec<N, T> (&cols)[N])
    {
        Mat result;
        for (usize i = 0; i < N; ++i)
        {
            result.columns[i] = cols[i];
        }
        return result;
    }

    static constexpr Mat fromRows(const Vec<N, T> (&rows)[N]) { return fromColumns(rows).transposed(); }

    static constexpr Mat identity() { return Mat(); }

    static constexpr Mat zero()
    {
        Mat result;
        for (usize i = 0; i < N; ++i)
        {
            result.columns[i][i] = T(0);
        }
        return result;
    }

    constexpr const Vec<N, T>& operator[](usize column) const
    {
        MOON_ASSERT(column < N, "Matrix column index out of range");
        return columns[column];
    }

    constexpr Vec<N, T>& operator[](usize column) { return const_cast<Vec<N, T>&>(std::as_const(*this)[column]); }

    constexpr const T& operator()(usize row, usize column) const { return (*this)[column][row]; }
    constexpr T& operator()(usize row, usize column) { return (*this)[column][row]; }

    T* data() { return columns[0].data(); }
    const T* data() const { return columns[0].data(); }

    constexpr Mat transposed() const
    {
        Mat result;
        for (usize c = 0; c < N; ++c)
        {
            for (usize r = 0; r < N; ++r)
            {
                result(r, c) = (*this)(c, r);
            }
        }
        return result;
    }
};

// OPERATIONS
template <usize N, typename T> constexpr bool operator==(const Mat<N, T>& a, const Mat<N, T>& b)
{
    for (usize c = 0; c < N; ++c)
    {
        if (a[c] != b[c])
        {
            return false;
        }
    }
    return true;
}

// Matrix * vector
template <usize N, typename T> constexpr Vec<N, T> operator*(const Mat<N, T>& m, const Vec<N, T>& v)
{
    Vec<N, T> result;
    for (usize i = 0; i < N; ++i)
    {
        result += m[i] * v[i];
    }
    return result;
}

// Like in OpenGL, a * b applies b first, then a.
template <usize N, typename T> constexpr Mat<N, T> operator*(const Mat<N, T>& a, const Mat<N, T>& b)
{
    Mat<N, T> result;
    for (usize c = 0; c < N; ++c)
    {
        result[c] = a * b[c];
    }
    return result;
}

template <usize N, typename T> constexpr Mat<N, T>& operator*=(Mat<N, T>& a, const Mat<N, T>& b)
{
    return a = a * b;
}

template <usize N, typename T> constexpr Mat<N, T> transpose(const Mat<N, T>& m)
{
    return m.transposed();
}

template <usize N, std::floating_point T>
bool nearlyEqual(const Mat<N, T>& a, const Mat<N, T>& b, std::type_identity_t<T> epsilon = T(1e-5))
{
    for (usize c = 0; c < N; ++c)
    {
        if (!nearlyEqual(a[c], b[c], epsilon))
        {
            return false;
        }
    }
    return true;
}

using Mat2f = Mat<2, f32>;
using Mat3f = Mat<3, f32>;
using Mat4f = Mat<4, f32>;

static_assert(sizeof(Mat4f) == 16 * sizeof(f32), "Mat4f must be tightly packed");
static_assert(std::is_standard_layout_v<Mat4f>, "Mat4f must have standard layout");
static_assert(std::is_trivially_copyable_v<Mat4f>, "Mat4f must be trivially copyable (memcpy into GPU buffers)");

} // namespace moon::math

#endif
