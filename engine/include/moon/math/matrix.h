#ifndef MOON_MATH_MATRIX_H
#define MOON_MATH_MATRIX_H

#include <moon/math/vector.h>

#include <initializer_list>

namespace moon::math
{
template <size_t M, size_t N, typename T> struct Matrix
{
    union
    {
        T elements[N][M];

        //? per column access
        Vec<M, T> column[N];
    };

    //? identity matrix
    Matrix()
    {
        for (size_t c = 0; c < N; c++)
        {
            for (size_t r = 0; r < M; r++)
            {
                elements[c][r] = (c == r) ? T(1) : T(0);
            }
        }
    }

    // column wise - like opengl
    Matrix(std::initializer_list<T> args)
    {
        MOON_ASSERT(args.size() <= N * M, "Index out of range!");
        size_t cols = 0, rows = 0;
        for (auto begin = args.begin(); begin != args.end(); ++begin)
        {
            elements[cols][rows++] = *begin;
            if (rows >= M)
            {
                cols++;
                ;
                rows = 0;
            }
        }
    }

    Vec<M, T>& operator[](const size_t colIndex)
    {
        MOON_ASSERT(colIndex >= 0 && colIndex < N, "Column index out of range!");
        return column[colIndex];
    }

    const Vec<M, T>& operator[](const size_t colIndex) const
    {
        MOON_ASSERT(colIndex >= 0 && colIndex < N, "Column index out of range!");
        return column[colIndex];
    }
};

} // namespace moon::math

#endif