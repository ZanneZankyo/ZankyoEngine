#pragma once

#include "Matrix.h"

#include <cmath>
#include <limits>
#include <numbers>

// Right-handed rotations. Components are stored as (x, y, z, w).
// FromDirection maps local +X to forward and local +Z toward the supplied up.
template<std::floating_point T>
struct TQuaternion
{
    T x, y, z, w;

    // A default rotation must be identity, not the invalid zero quaternion.
    constexpr TQuaternion(T ax = T{}, T ay = T{}, T az = T{}, T aw = T{1}) noexcept
        : x(ax), y(ay), z(az), w(aw) {}

    template<std::floating_point U>
    explicit constexpr TQuaternion(const TQuaternion<U>& other) noexcept
        : x(static_cast<T>(other.x)), y(static_cast<T>(other.y)),
          z(static_cast<T>(other.z)), w(static_cast<T>(other.w)) {}

    constexpr operator Vector4<T>() const noexcept { return {x, y, z, w}; }

    static constexpr TQuaternion Identity() noexcept { return {}; }

    static constexpr T Dot(const TQuaternion& left, const TQuaternion& right) noexcept
    {
        return left.x * right.x + left.y * right.y + left.z * right.z + left.w * right.w;
    }

    constexpr T LengthSquared() const noexcept { return Dot(*this, *this); }

    TQuaternion GetNormalized() const noexcept
    {
        const Vector4<T> normalized = Vector4<T>{x, y, z, w}.GetNormalized();
        if (normalized.LengthSquared() == T{}) return Identity();
        return {normalized.x, normalized.y, normalized.z, normalized.w};
    }

    constexpr TQuaternion Conjugate() const noexcept { return {-x, -y, -z, w}; }

    // Hamilton product: (a * b) rotates by b first, then by a.
    friend constexpr TQuaternion operator*(const TQuaternion& a, const TQuaternion& b) noexcept
    {
        return {
            a.w * b.x + a.x * b.w + a.y * b.z - a.z * b.y,
            a.w * b.y - a.x * b.z + a.y * b.w + a.z * b.x,
            a.w * b.z + a.x * b.y - a.y * b.x + a.z * b.w,
            a.w * b.w - a.x * b.x - a.y * b.y - a.z * b.z
        };
    }

    // Requires a unit quaternion. FromDirection returns one.
    constexpr Vector3<T> RotateVector(const Vector3<T>& value) const noexcept
    {
        const Vector3<T> imaginary{x, y, z};
        const Vector3<T> twiceCross = T{2} * Vector3<T>::Cross(imaginary, value);
        return value + w * twiceCross + Vector3<T>::Cross(imaginary, twiceCross);
    }

    // Direction queries require a unit quaternion.
    constexpr Vector3<T> Forward() const noexcept { return RotateVector(XAxisT<T>); }
    constexpr Vector3<T> Back() const noexcept { return -Forward(); }
    constexpr Vector3<T> Left() const noexcept { return RotateVector(YAxisT<T>); }
    constexpr Vector3<T> Right() const noexcept { return -Left(); }
    constexpr Vector3<T> Up() const noexcept { return RotateVector(ZAxisT<T>); }
    constexpr Vector3<T> Down() const noexcept { return -Up(); }

    // Positive pitch turns toward local up about the local right axis.
    void RotateUpDegree(T degrees) noexcept
    {
        if (degrees == T{} || !std::isfinite(degrees)) return;
        const T halfAngle = std::remainder(degrees, T{360}) * (std::numbers::pi_v<T> / T{360});
        const TQuaternion pitch{T{}, -std::sin(halfAngle), T{}, std::cos(halfAngle)};
        *this = (*this * pitch).GetNormalized();
    }

    // Positive yaw turns right about the world up axis.
    void RotateRightDegree(T degrees) noexcept
    {
        if (degrees == T{} || !std::isfinite(degrees)) return;
        const T halfAngle = std::remainder(degrees, T{360}) * (std::numbers::pi_v<T> / T{360});
        const TQuaternion yaw{T{}, T{}, -std::sin(halfAngle), std::cos(halfAngle)};
        *this = (yaw * *this).GetNormalized();
    }

    // Requires a unit quaternion; returns a row-vector rotation matrix.
    constexpr Matrix3<T> ToMatrix3() const noexcept
    {
        const T xx = x * x, yy = y * y, zz = z * z;
        const T xy = x * y, xz = x * z, yz = y * z;
        const T wx = w * x, wy = w * y, wz = w * z;
        return {
            {T{1} - T{2} * (yy + zz), T{2} * (xy + wz), T{2} * (xz - wy)},
            {T{2} * (xy - wz), T{1} - T{2} * (xx + zz), T{2} * (yz + wx)},
            {T{2} * (xz + wy), T{2} * (yz - wx), T{1} - T{2} * (xx + yy)}
        };
    }

    constexpr Matrix4<T> ToMatrix4() const noexcept
    {
        const Matrix3<T> rotation = ToMatrix3();
        return {
            Vector4<T>{rotation.i, T{}},
            Vector4<T>{rotation.j, T{}},
            Vector4<T>{rotation.k, T{}},
            {T{}, T{}, T{}, T{1}}
        };
    }

    // Input must be an orthonormal rotation matrix with determinant +1.
    static TQuaternion FromRotationMatrix(const Matrix3<T>& rotation) noexcept
    {
        // The usual conversion formula uses a column-vector matrix.
        // Read its transpose explicitly because our basis vectors occupy rows.
        const T m00 = rotation.i.x, m01 = rotation.j.x, m02 = rotation.k.x;
        const T m10 = rotation.i.y, m11 = rotation.j.y, m12 = rotation.k.y;
        const T m20 = rotation.i.z, m21 = rotation.j.z, m22 = rotation.k.z;
        const T trace = m00 + m11 + m22;
        TQuaternion result;

        if (trace > T{})
        {
            const T scale = T{2} * std::sqrt(T{1} + trace);
            result = {(m21 - m12) / scale, (m02 - m20) / scale,
                      (m10 - m01) / scale, scale / T{4}};
        }
        else if (m00 >= m11 && m00 >= m22)
        {
            const T scale = T{2} * std::sqrt(T{1} + m00 - m11 - m22);
            result = {scale / T{4}, (m01 + m10) / scale,
                      (m02 + m20) / scale, (m21 - m12) / scale};
        }
        else if (m11 >= m22)
        {
            const T scale = T{2} * std::sqrt(T{1} + m11 - m00 - m22);
            result = {(m01 + m10) / scale, scale / T{4},
                      (m12 + m21) / scale, (m02 - m20) / scale};
        }
        else
        {
            const T scale = T{2} * std::sqrt(T{1} + m22 - m00 - m11);
            result = {(m02 + m20) / scale, (m12 + m21) / scale,
                      scale / T{4}, (m10 - m01) / scale};
        }
        return result.GetNormalized();
    }

    static TQuaternion FromDirection(const Vector3<T>& direction,
                                     const Vector3<T>& up = ZAxisT<T>) noexcept
    {
        using V = Vector3<T>;
        const V forward = direction.GetNormalized();
        if (forward.LengthSquared() == T{}) return Identity();

        V side = V::Cross(up.GetNormalized(), forward);
        // With normalized inputs, this is an angular near-parallel check.
        constexpr T parallelTolerance = T{32} * std::numeric_limits<T>::epsilon();
        if (side.LengthSquared() <= parallelTolerance * parallelTolerance)
        {
            // Up is zero/non-finite/parallel. Choose the least aligned world axis.
            // This fixes a deterministic roll when up cannot constrain it.
            const T absX = std::abs(forward.x);
            const T absY = std::abs(forward.y);
            const T absZ = std::abs(forward.z);
            V fallbackUp;
            if (absX <= absY && absX <= absZ) fallbackUp = XAxisT<T>;
            else if (absY <= absZ) fallbackUp = YAxisT<T>;
            else fallbackUp = ZAxisT<T>;
            side = V::Cross(fallbackUp, forward);
        }

        side = side.GetNormalized();
        const V correctedUp = V::Cross(forward, side).GetNormalized();
        return FromRotationMatrix(Matrix3<T>{forward, side, correctedUp});
    }

    static TQuaternion RandomRotation() noexcept
    {
        // A uniform unit quaternion induces a uniform rotation in SO(3).
        const Vector4<T> direction = Vector4<T>::RandomDirection();
        return {direction.x, direction.y, direction.z, direction.w};
    }
};

using Quaternionf = TQuaternion<float>;
using Quaterniond = TQuaternion<double>;
using Quaternion = Quaternionf;
