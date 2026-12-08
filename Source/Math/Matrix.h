#pragma once

#include "Vector.h"

// Preserve the original MSVC anonymous-struct component aliases and byte layout.
#ifdef _MSC_VER
#pragma warning(push)
#pragma warning(disable: 4201)
#endif

namespace MathDetail
{
    template<MathScalar T, std::size_t N>
    struct MatrixStorage;

    template<MathScalar T>
    struct MatrixStorage<T, 3>
    {
        union
        {
            struct { Vector3<T> i, j, k; };
            struct
            {
                T m00, m01, m02;
                T m10, m11, m12;
                T m20, m21, m22;
            };
            T m[9];
        };

        constexpr MatrixStorage() noexcept : i(), j(), k() {}
        constexpr MatrixStorage(const Vector3<T>& ai, const Vector3<T>& aj,
                                const Vector3<T>& ak) noexcept
            : i(ai), j(aj), k(ak) {}
    };

    template<MathScalar T>
    struct MatrixStorage<T, 4>
    {
        union
        {
            struct { Vector4<T> i, j, k, t; };
            struct
            {
                T m00, m01, m02, m03;
                T m10, m11, m12, m13;
                T m20, m21, m22, m23;
                T m30, m31, m32, m33;
            };
            T m[16];
        };

        constexpr MatrixStorage() noexcept : i(), j(), k(), t() {}
        constexpr MatrixStorage(const Vector4<T>& ai, const Vector4<T>& aj,
                                const Vector4<T>& ak, const Vector4<T>& at) noexcept
            : i(ai), j(aj), k(ak), t(at) {}
    };
}

#ifdef _MSC_VER
#pragma warning(pop)
#endif

// Row-major storage, row vectors: transformed = vector * matrix.
// Default construction remains a zero matrix. Use Identity() explicitly.

template<MathScalar T, std::size_t N>
    requires (N == 3 || N == 4)
struct TMatrix : MathDetail::MatrixStorage<T, N>
{
    using Scalar = T;
    using Row = TVector<T, N>;
    using Storage = MathDetail::MatrixStorage<T, N>;
    static constexpr std::size_t Dimension = N;

    constexpr TMatrix() noexcept = default;

    constexpr TMatrix(const Row& ai, const Row& aj, const Row& ak) noexcept
        requires (N == 3)
        : Storage(ai, aj, ak) {}

    constexpr TMatrix(const Row& ai, const Row& aj, const Row& ak, const Row& at) noexcept
        requires (N == 4)
        : Storage(ai, aj, ak, at) {}

    template<MathScalar U>
    explicit constexpr TMatrix(const TMatrix<U, N>& other) noexcept
    {
        for (std::size_t row = 0; row < N; ++row)
            (*this)[row] = Row(other[row]);
    }

    constexpr Row& operator[](std::size_t row) noexcept
    {
        assert(row < N);
        if (row == 0) return this->i;
        if (row == 1) return this->j;
        if constexpr (N == 3) return this->k;
        else return row == 2 ? this->k : this->t;
    }

    constexpr const Row& operator[](std::size_t row) const noexcept
    {
        assert(row < N);
        if (row == 0) return this->i;
        if (row == 1) return this->j;
        if constexpr (N == 3) return this->k;
        else return row == 2 ? this->k : this->t;
    }

    constexpr T& operator()(std::size_t row, std::size_t column) noexcept
    {
        return (*this)[row][column];
    }

    constexpr const T& operator()(std::size_t row, std::size_t column) const noexcept
    {
        return (*this)[row][column];
    }

    static constexpr TMatrix Identity() noexcept
    {
        TMatrix result;
        for (std::size_t index = 0; index < N; ++index)
            result(index, index) = T{1};
        return result;
    }

    constexpr TMatrix GetTransposed() const noexcept
    {
        TMatrix result;
        for (std::size_t row = 0; row < N; ++row)
        {
            for (std::size_t column = 0; column < N; ++column)
                result(row, column) = (*this)(column, row);
        }
        return result;
    }

    friend constexpr TMatrix operator*(const TMatrix& left, const TMatrix& right) noexcept
    {
        TMatrix result;
        for (std::size_t row = 0; row < N; ++row)
        {
            for (std::size_t column = 0; column < N; ++column)
            {
                for (std::size_t inner = 0; inner < N; ++inner)
                    result(row, column) += left(row, inner) * right(inner, column);
            }
        }
        return result;
    }

    friend constexpr Row operator*(const Row& vector, const TMatrix& matrix) noexcept
    {
        Row result;
        for (std::size_t column = 0; column < N; ++column)
        {
            for (std::size_t row = 0; row < N; ++row)
                result[column] += vector[row] * matrix(row, column);
        }
        return result;
    }

    constexpr TMatrix& operator*=(const TMatrix& other) noexcept
    {
        return *this = *this * other;
    }

    friend constexpr bool operator==(const TMatrix& left, const TMatrix& right) noexcept
    {
        for (std::size_t row = 0; row < N; ++row)
        {
            if (left[row] != right[row]) return false;
        }
        return true;
    }
};

template<MathScalar T> using Matrix3 = TMatrix<T, 3>;
template<MathScalar T> using Matrix4 = TMatrix<T, 4>;

using Matrix3f = Matrix3<float>;
using Matrix4f = Matrix4<float>;
using Matrix3d = Matrix3<double>;
using Matrix4d = Matrix4<double>;
using Matrix3i = Matrix3<int32>;
using Matrix4i = Matrix4<int32>;
using Matrix3u = Matrix3<uint32>;
using Matrix4u = Matrix4<uint32>;
