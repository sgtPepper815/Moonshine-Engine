#ifndef MOON_MATH_OPERATION_H
#define MOON_MATH_OPERATION_H

#include <moon/math/vector.h>

namespace moon::math
{
//? vector operations
template <size_t N, typename T, typename U> Vec<N, T> operator*(const Vec<N, T>& vector, const U& scalar)
{
    Vec<N, T> result;
    for (size_t i = N; i--; result[i] = vector[i] * scalar)
        ;
    return result;
}

template <size_t N, typename T, typename U> Vec<N, T> operator*(const U& scalar, const Vec<N, T>& vector)
{
    Vec<N, T> result;
    for (size_t i = N; i--; result[i] = vector[i] * scalar)
        ;
    return result;
}

template <size_t N, typename T> Vec<N, T> operator+(const Vec<N, T>& vec1, const Vec<N,T>& vec2)
{
    Vec<N, T> result;
    for (size_t i = N; i--; result[i] = vec1[i] + vec2[i])
        ;
    return result;
}

template <size_t N, typename T> Vec<N, T> operator-(const Vec<N, T>& vec1, const Vec<N, T>& vec2)
{
    Vec<N, T> result;
    for (size_t i = N; i--; result[i] = vec1[i] - vec2[i])
        ;
    return result;
}

template <size_t N, typename T> T dot(const Vec<N, T>& a, const Vec<N, T>& b)
{
    T result = T();
    for (size_t i = N; i--; result += a[i] * b[i])
        ;
    return result;
}

//? matrix operations

//? vector matrix operations

} // namespace moon::math
#endif