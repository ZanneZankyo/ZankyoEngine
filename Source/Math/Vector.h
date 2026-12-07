#pragma once

#include "EngineCore.h"

struct Vector2f
{
	Vector2f() : x(0.f), y(0.f) {}
	Vector2f(float ax, float ay) : x(ax), y(ay) {}
	float x;
	float y;
};

struct Vector3f
{
	Vector3f() : x(0.f), y(0.f), z(0.f) {}
	Vector3f(float ax, float ay, float az) : x(ax), y(ay), z(az) {}
	float x;
	float y;
	float z;
};

struct Vector4f
{
	Vector4f() : x(0.f), y(0.f), z(0.f), w(0.f) {}
	Vector4f(float ax, float ay, float az, float aw = 1.f) : x(ax), y(ay), z(az), w(aw) {}
	float x;
	float y;
	float z;
	float w;
	
	Vector4f& operator*= (float f)
	{
		x *= f;
		y *= f;
		z *= f;
		w *= f;
		return *this;
	}
	Vector4f operator* (float f) const
	{
		return Vector4f(x * f, y * f, z * f, w * f);
	}
	Vector4f operator+ (const Vector4f& v) const
	{
		return Vector4f(x + v.x, y + v.y, z + v.z, w + v.w);
	}
};

struct Vector2i
{
	Vector2i() : x(0), y(0) {}
	Vector2i(int ax, int ay) : x(ax), y(ay) {}
	int x;
	int y;
};

struct Vector3i
{
	Vector3i() : x(0), y(0), z(0) {}
	Vector3i(int ax, int ay, int az) : x(ax), y(ay), z(az) {}
	int x;
	int y;
	int z;
};

struct Vector2u
{
	Vector2u() : x(0), y(0) {}
	Vector2u(uint32 ax, uint32 ay) : x(ax), y(ay) {}
	uint32 x;
	uint32 y;
};