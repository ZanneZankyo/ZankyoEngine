#pragma once

#include "Vector.h"

#include <concepts>

template<MathScalar T, std::size_t N>
    requires (N == 2 || N == 3)
struct TAABB
{
    TVector<T, N> Min;
    TVector<T, N> Max;

    // Visit the inclusive perimeter in min Y, min X, max Y, max X order.
    template<typename Callback>
        requires (N == 2 && std::integral<T> && std::invocable<Callback&, T, T>)
    constexpr void ForEachCoordsOnEdge(Callback&& callback) const
    {
        const T minX = Min.x;
        const T minY = Min.y;
        const T maxX = Max.x;
        const T maxY = Max.y;
        if (minX > maxX || minY > maxY) return;

        callback(T{minX}, T{minY});
        for (T x = minX; x < maxX;)
            callback(T{++x}, T{minY});
        for (T y = minY; y < maxY;)
            callback(T{minX}, T{++y});

        if (minX == maxX || minY == maxY) return;

        for (T x = minX; x < maxX;)
            callback(T{++x}, T{maxY});
        for (T y = static_cast<T>(maxY - 1); y > minY; --y)
            callback(T{maxX}, T{y});
    }
};

template<MathScalar T> using AABB2 = TAABB<T, 2>;
template<MathScalar T> using AABB3 = TAABB<T, 3>;

using AABB2f = AABB2<float>;
using AABB3f = AABB3<float>;
using AABB2d = AABB2<double>;
using AABB3d = AABB3<double>;
using AABB2i = AABB2<int32>;
using AABB3i = AABB3<int32>;
using AABB2u = AABB2<uint32>;
using AABB3u = AABB3<uint32>;
