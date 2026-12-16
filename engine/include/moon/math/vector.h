#ifndef MOON_MATH_VECTOR_H
#define MOON_MATH_VECTOR_H
#include <initializer_list>
#include <moon/Assert.h>
#include <moon/Core.h>

#if defined(MOON_COMPILER_CLANG)
    #pragma clang diagnostic push
    #pragma clang diagnostic ignored "-Wgnu-anonymous-struct"
    #pragma clang diagnostic ignored "-Wnested-anon-types"
#elif defined(MOON_COMPILER_MSVC)
    #pragma warning(push)
    #pragma warning(disable : 4201)
#elif defined(MOON_COMPILER_GCC)
    #pragma GCC diagnostic push
    #pragma GCC diagnostic ignored "-Wpedantic"
    #pragma GCC diagnostic ignored "-Wshadow"
#endif

namespace moon::math
{
template <size_t N, typename T> struct Vec
{
public:
    Vec()
    {
        for (size_t i = N; i--; m_elements[i] = T())
            ;
    }

    Vec(T value)
    {
        for (size_t i = N; i--; m_elements[i] = value)
            ;
    }

    constexpr T* begin() { return m_elements; }
    constexpr T* end() { return m_elements + 3; }

    constexpr const T* begin() const { return m_elements; }
    constexpr const T* end() const { return m_elements + 3; }

    Vec(std::initializer_list<T> args)
    {
        MOON_ASSERT(args.size() <= N, "Too many arguments!");
        int index = 0;
        for (auto begin = args.begin(); begin != args.end(); ++begin)
        {
            m_elements[index++] = *begin;
        }
    }

    T& operator[](const size_t index)
    {
        MOON_ASSERT(index >= 0 && index < N, "Index out of range!");
        return m_elements[index];
    }

    const T& operator[](const size_t index) const
    {
        MOON_ASSERT(index >= 0 && index < N, "Index out of range!");
        return m_elements[index];
    }

private:
    T m_elements[N];
};

template <typename T> struct Vec<2, T>
{
    union
    {
        T elements[2];

        //? position
        struct
        {
            T x;
            T y;
        };

        //? texture coordinate
        struct
        {
            T u;
            T v;
        };

        //? texture coordinate
        struct
        {
            T s;
            T t;
        };
    };

    Vec()
    {
        for (size_t i = 2; i--; elements[i] = T())
            ;
    }

    Vec(T value)
    {
        for (size_t i = 0; i < 2; ++i)
        {
            elements[i] = value;
        }
    }

    constexpr T* begin() { return elements; }
    constexpr T* end() { return elements + 3; }

    constexpr const T* begin() const { return elements; }
    constexpr const T* end() const { return elements + 3; }


    Vec(std::initializer_list<T> args)
    {
        MOON_ASSERT(args.size() <= 2, "Too many arguments!");
        int index = 0;
        for (auto begin = args.begin(); begin != args.end(); ++begin)
        {
            elements[index++] = *begin;
        }
    }

    Vec(T x, T y)
    {
        elements[0] = x;
        elements[1] = y;
    }

    T& operator[](const size_t index)
    {
        MOON_ASSERT(index >= 0 && index < 2, "Index out of range!");
        return elements[index];
    }

    const T& operator[](const size_t index) const
    {
        MOON_ASSERT(index >= 0 && index < 2, "Index out of range!");
        return elements[index];
    }
};

template <typename T> struct Vec<3, T>
{
    union
    {
        T elements[3];

        //? position
        struct
        {
            T x;
            T y;
            T z;
        };

        //? color coordinate
        struct
        {
            T r;
            T g;
            T b;
        };

        //? texture coordinate
        struct
        {
            T s;
            T t;
            T p;
        };
        struct
        {
            Vec<2, T> xy;
        };
        struct
        {
            Vec<2, T> yz;
        };
    };

    //? common used
    static constexpr Vec<3, T> up()         { return Vec(T(0), T(1), T(0)); }
    static constexpr Vec<3, T> down()       { return Vec(T(0), T(-1), T(0)); }
    static constexpr Vec<3, T> left()       { return Vec(T(-1), T(0), T(0)); }
    static constexpr Vec<3, T> right()      { return Vec(T(1), T(0), T(0)); }
    static constexpr Vec<3, T> forward()    { return Vec(T(0), T(0), T(-1)); }
    static constexpr Vec<3, T> back()       { return Vec(T(0), T(0), T(1)); }

    Vec()
    {
        for (size_t i = 3; i--; elements[i] = T())
            ;
    }

    Vec(T value)
    {
        for (size_t i = 0; i < 3; ++i)
        {
            elements[i] = value;
        }
    }

    constexpr T* begin() { return elements; }
    constexpr T* end() { return elements + 3; }

    constexpr const T* begin() const { return elements; }
    constexpr const T* end() const { return elements + 3; }

    Vec(std::initializer_list<T> args)
    {
        MOON_ASSERT(args.size() <= 3, "Too many arguments!");
        int index = 0;
        for (auto begin = args.begin(); begin != args.end(); ++begin)
        {
            elements[index++] = *begin;
        }
    }

    Vec(T x, T y, T z)
    {
        elements[0] = x;
        elements[1] = y;
        elements[2] = z;
    }

    Vec(const Vec<2, T>& vector, T z)
    {
        elements[0] = vector.x;
        elements[1] = vector.y;
        elements[2] = z;
    }

    Vec(T x, const Vec<2, T>& vector)
    {
        elements[0] = x;
        elements[1] = vector.x;
        elements[2] = vector.y;
    }

    T& operator[](const size_t index)
    {
        MOON_ASSERT(index >= 0 && index < 3, "Index out of range!");
        return elements[index];
    }

    const T& operator[](const size_t index) const
    {
        MOON_ASSERT(index >= 0 && index < 3, "Index out of range!");
        return elements[index];
    }
};

template <typename T> struct Vec<4, T>
{
    union
    {
        T elements[4];

        // position
        struct
        {
            T x;
            T y;
            T z;
            T w;
        };

        // color coordinate
        struct
        {
            T r;
            T g;
            T b;
            T a;
        };

        // texture coordinate
        struct
        {
            T s;
            T t;
            T p;
        };
        struct
        {
            Vec<2, T> xy;
        };
        struct
        {
            Vec<2, T> yz;
        };
        struct
        {
            Vec<3, T> xyz;
        };
        struct
        {
            Vec<3, T> rgb;
        };
        struct
        {
            Vec<3, T> stp;
        };
    };

    Vec()
    {
        for (size_t i = 4; i--; elements[i] = T())
            ;
    }

    Vec(T value)
    {
        for (size_t i = 0; i < 4; ++i)
        {
            elements[i] = value;
        }
    }

    constexpr T* begin() { return elements; }
    constexpr T* end() { return elements + 3; }

    constexpr const T* begin() const { return elements; }
    constexpr const T* end() const { return elements + 3; }

    Vec(std::initializer_list<T> args)
    {
        MOON_ASSERT(args.size() <= 4, "Too many arguments!");
        int index = 0;
        for (auto begin = args.begin(); begin != args.end(); ++begin)
        {
            elements[index++] = *begin;
        }
    }

    Vec(T x, T y, T z, T w)
    {
        elements[0] = x;
        elements[1] = y;
        elements[2] = z;
        elements[3] = w;
    }

    Vec(const Vec<2, T>& xy, const Vec<2, T>& zw)
    {
        elements[0] = xy.x;
        elements[1] = xy.y;
        elements[2] = zw.x;
        elements[3] = zw.y;
    }

    Vec(const Vec<3, T>& xyz, T w)
    {
        elements[0] = xyz.x;
        elements[1] = xyz.y;
        elements[2] = xyz.z;
        elements[3] = w;
    }

    T& operator[](const size_t index)
    {
        MOON_ASSERT(index >= 0 && index < 4, "Index out of range!");
        return elements[index];
    }

    const T& operator[](const size_t index) const
    {
        MOON_ASSERT(index >= 0 && index < 4, "Index out of range!");
        return elements[index];
    }
};

using Vec2f = Vec<2, float>;
using Vec3f = Vec<3, float>;
using Vec3i = Vec<3, int>;
using Vec4f = Vec<4, float>;

} // namespace moon::math
#if defined(MOON_COMPILER_CLANG)
    #pragma clang diagnostic pop
#elif defined(MOON_COMPILER_MSVC)
    #pragma warning(pop)
#elif defined(MOON_COMPILER_GCC)
    #pragma GCC diagnostic pop
#endif
#endif