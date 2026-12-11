#pragma once

#include "EngineCore.h"

#include <cassert>
#include <cmath>
#include <concepts>
#include <random>
#include <type_traits>

template<typename T>
concept MathScalar = (std::integral<T> || std::floating_point<T>)
    && !std::same_as<T, bool>
    && std::same_as<T, std::remove_cv_t<T>>;

namespace MathDetail
{
    std::mt19937& GetRandomNumberGenerator() noexcept;

    template<MathScalar T, std::size_t N>
    struct VectorStorage;

    template<MathScalar T>
    struct VectorStorage<T, 2>
    {
        T x{}, y{};
    };

    template<MathScalar T>
    struct VectorStorage<T, 3>
    {
        T x{}, y{}, z{};
    };

    template<MathScalar T>
    struct VectorStorage<T, 4>
    {
        T x{}, y{}, z{}, w{};
    };
}


template<MathScalar T, std::size_t N>
    requires (N >= 2 && N <= 4)
struct TVector : MathDetail::VectorStorage<T, N>
{
    using Scalar = T;
    using Storage = MathDetail::VectorStorage<T, N>;
    static constexpr std::size_t Dimension = N;

    constexpr TVector() noexcept = default;

    constexpr TVector(T ax, T ay) noexcept requires (N == 2)
        : Storage{ax, ay} {}

    constexpr TVector(T ax, T ay, T az) noexcept requires (N == 3)
        : Storage{ax, ay, az} {}

    constexpr TVector(T ax, T ay, T az, T aw) noexcept requires (N == 4)
        : Storage{ax, ay, az, aw} {}
    
    constexpr TVector(T ax, T ay, T az) noexcept
        requires (N == 4 && std::floating_point<T>)
        : Storage{ax, ay, az, T{1}} {}

    constexpr TVector(const TVector<T, 3>& xyz, T aw) noexcept requires (N == 4)
        : Storage{xyz.x, xyz.y, xyz.z, aw} {}

    template<MathScalar U>
    explicit constexpr TVector(const TVector<U, N>& other) noexcept
    {
        for (std::size_t index = 0; index < N; ++index)
            (*this)[index] = static_cast<T>(other[index]);
    }

    constexpr T& operator[](std::size_t index) noexcept
    {
        assert(index < N);
        if (index == 0) return this->x;
        if constexpr (N == 2) return this->y;
        else
        {
            if (index == 1) return this->y;
            if constexpr (N == 3) return this->z;
            else return index == 2 ? this->z : this->w;
        }
    }

    constexpr const T& operator[](std::size_t index) const noexcept
    {
        assert(index < N);
        if (index == 0) return this->x;
        if constexpr (N == 2) return this->y;
        else
        {
            if (index == 1) return this->y;
            if constexpr (N == 3) return this->z;
            else return index == 2 ? this->z : this->w;
        }
    }

    constexpr TVector& operator+=(const TVector& other) noexcept
    {
        for (std::size_t index = 0; index < N; ++index)
            (*this)[index] += other[index];
        return *this;
    }

    constexpr TVector& operator-=(const TVector& other) noexcept
    {
        for (std::size_t index = 0; index < N; ++index)
            (*this)[index] -= other[index];
        return *this;
    }

    constexpr TVector& operator*=(T scalar) noexcept
    {
        for (std::size_t index = 0; index < N; ++index)
            (*this)[index] *= scalar;
        return *this;
    }

    constexpr TVector& operator/=(T scalar) noexcept
    {
        assert(scalar != T{});
        for (std::size_t index = 0; index < N; ++index)
            (*this)[index] /= scalar;
        return *this;
    }

    friend constexpr TVector operator+(TVector left, const TVector& right) noexcept
    {
        return left += right;
    }

    friend constexpr TVector operator-(TVector left, const TVector& right) noexcept
    {
        return left -= right;
    }

    constexpr TVector operator-() const noexcept requires (!std::is_unsigned_v<T>)
    {
        TVector result;
        for (std::size_t index = 0; index < N; ++index)
            result[index] = -(*this)[index];
        return result;
    }

    friend constexpr TVector operator*(TVector value, T scalar) noexcept
    {
        return value *= scalar;
    }

    friend constexpr TVector operator*(T scalar, TVector value) noexcept
    {
        return value *= scalar;
    }

    friend constexpr TVector operator/(TVector value, T scalar) noexcept
    {
        return value /= scalar;
    }

    friend constexpr bool operator==(const TVector& left, const TVector& right) noexcept
    {
        for (std::size_t index = 0; index < N; ++index)
        {
            if (left[index] != right[index]) return false;
        }
        return true;
    }

    static constexpr T Dot(const TVector& left, const TVector& right) noexcept
    {
        T result{};
        for (std::size_t index = 0; index < N; ++index)
            result += left[index] * right[index];
        return result;
    }

    static constexpr TVector Cross(const TVector& left, const TVector& right) noexcept
        requires (N == 3)
    {
        return {
            left.y * right.z - left.z * right.y,
            left.z * right.x - left.x * right.z,
            left.x * right.y - left.y * right.x
        };
    }

    constexpr T LengthSquared() const noexcept { return Dot(*this, *this); }

    bool IsFinite() const noexcept requires std::floating_point<T>
    {
        for (std::size_t index = 0; index < N; ++index)
        {
            if (!std::isfinite((*this)[index])) return false;
        }
        return true;
    }

    T Length() const noexcept requires std::floating_point<T>
    {
        // hypot avoids overflow/underflow in intermediate squared components.
        if constexpr (N == 2) return std::hypot(this->x, this->y);
        else if constexpr (N == 3) return std::hypot(this->x, this->y, this->z);
        else return std::hypot(std::hypot(this->x, this->y), std::hypot(this->z, this->w));
    }

    // Zero and non-finite inputs return zero. Every finite nonzero magnitude is valid.
    TVector GetNormalized() const noexcept requires std::floating_point<T>
    {
        T scale{};
        for (std::size_t index = 0; index < N; ++index)
        {
            const T component = (*this)[index];
            if (!std::isfinite(component)) return {};
            const T magnitude = std::abs(component);
            if (magnitude > scale) scale = magnitude;
        }
        if (scale == T{}) return {};

        const TVector scaled = *this / scale;
        return scaled / std::sqrt(scaled.LengthSquared());
    }

    bool Normalize() noexcept requires std::floating_point<T>
    {
        *this = GetNormalized();
        return LengthSquared() > T{};
    }

    static TVector RandomDirection() noexcept requires std::floating_point<T>
    {
        auto& generator = MathDetail::GetRandomNumberGenerator();
        std::uniform_real_distribution<T> sampleComponent{T{-1}, T{1}};

        // Uniform points in the unit ball give uniform directions after normalization.
        for (;;)
        {
            TVector direction;
            for (std::size_t index = 0; index < N; ++index)
                direction[index] = sampleComponent(generator);

            const T lengthSquared = direction.LengthSquared();
            if (lengthSquared > T{} && lengthSquared <= T{1})
                return direction / std::sqrt(lengthSquared);
        }
    }
};

template<MathScalar T> using Vector2 = TVector<T, 2>;
template<MathScalar T> using Vector3 = TVector<T, 3>;
template<MathScalar T> using Vector4 = TVector<T, 4>;

using Vector2f = Vector2<float>;
using Vector3f = Vector3<float>;
using Vector4f = Vector4<float>;
using Vector2d = Vector2<double>;
using Vector3d = Vector3<double>;
using Vector4d = Vector4<double>;
using Vector2i = Vector2<int32>;
using Vector3i = Vector3<int32>;
using Vector4i = Vector4<int32>;
using Vector2u = Vector2<uint32>;
using Vector3u = Vector3<uint32>;
using Vector4u = Vector4<uint32>;

template<MathScalar T> inline constexpr Vector3<T> XAxisT{T{1}, T{}, T{}};
template<MathScalar T> inline constexpr Vector3<T> YAxisT{T{}, T{1}, T{}};
template<MathScalar T> inline constexpr Vector3<T> ZAxisT{T{}, T{}, T{1}};

inline constexpr Vector3f XAxis = XAxisT<float>;
inline constexpr Vector3f YAxis = YAxisT<float>;
inline constexpr Vector3f ZAxis = ZAxisT<float>;
