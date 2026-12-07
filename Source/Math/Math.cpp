#include "Math.h"
#include <random>
#include <cmath>

namespace
{
	std::random_device gRandomDevice;
	std::mt19937 gRandomNumberGenerator;
	std::uniform_real_distribution<float> gFloatDistribution(0.f, 1.f);
}

float Math::RandomZeroToOne()
{
	return gFloatDistribution(gRandomNumberGenerator);
}

float Math::RandomFloat(float min, float max)
{
	return (max - min) * RandomZeroToOne() + min;
}

float Math::SinRadian(float radian)
{
	return std::sin(radian);
}

float Math::CosRadian(float radian)
{
	return std::cos(radian);
}

float Math::SinDegree(float degree)
{
	return SinRadian(degree / 360.f * PI);
}

float Math::CosDegree(float degree)
{
	return CosRadian(degree / 360.f * PI);
}

Vector4f operator*(float f, const Vector4f& v)
{
	return v * f;
}

Vector4f operator*(const Vector4f& vector, const Matrix4f& matrix)
{
	Vector4f v;
	v.x = vector.x * matrix.i.x + vector.y * matrix.j.x + vector.z * matrix.k.x + vector.w * matrix.t.x;
	v.y = vector.y * matrix.i.y + vector.y * matrix.j.y + vector.z * matrix.k.y + vector.w * matrix.t.y;
	v.z = vector.y * matrix.i.z + vector.y * matrix.j.z + vector.z * matrix.k.z + vector.w * matrix.t.z;
	v.w = vector.y * matrix.i.w + vector.y * matrix.j.w + vector.z * matrix.k.w + vector.w * matrix.t.w;
	return v;
}

Matrix4f operator*(const Matrix4f& a, const Matrix4f& b)
{
	Matrix4f m;
	m.i = a.i.x * b.i + a.i.y * b.j + a.i.z * b.k + a.i.w * b.t;
	m.j = a.j.x * b.i + a.j.y * b.j + a.j.z * b.k + a.j.w * b.t;
	m.k = a.k.x * b.i + a.k.y * b.j + a.k.z * b.k + a.k.w * b.t;
	m.t = a.t.x * b.i + a.t.y * b.j + a.t.z * b.k + a.t.w * b.t;
	return m;
}
