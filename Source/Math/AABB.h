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

    // Visit each point on the inclusive surface once.
    template<typename Callback>
        requires (N == 3 && std::integral<T> && std::invocable<Callback&, T, T, T>)
    constexpr void ForEachCoordsOnEdge(Callback&& callback) const
    {
        if (Min.x > Max.x || Min.y > Max.y || Min.z > Max.z) return;

        const auto visitFace = [&](T z)
        {
            for (T y = Min.y;; ++y)
            {
                for (T x = Min.x;; ++x)
                {
                    callback(T{x}, T{y}, T{z});
                    if (x == Max.x) break;
                }
                if (y == Max.y) break;
            }
        };

        visitFace(Min.z);
        if (Min.z == Max.z) return;

        const TAABB<T, 2> xyBounds = {{Min.x, Min.y}, {Max.x, Max.y}};
        for (T z = Min.z; ++z < Max.z;)
        {
            xyBounds.ForEachCoordsOnEdge([&](T x, T y)
            {
                callback(T{x}, T{y}, T{z});
            });
        }
        visitFace(Max.z);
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
