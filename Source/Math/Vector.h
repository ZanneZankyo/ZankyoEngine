#pragma once

#include "EngineCore.h"

struct Vector2f
{
	Vector2f() : X(0.f), Y(0.f) {}
	Vector2f(float x, float y) : X(x), Y(y) {}
	float X;
	float Y;
};

struct Vector3f
{
	Vector3f() : X(0.f), Y(0.f), Z(0.f) {}
	Vector3f(float x, float y, float z) : X(x), Y(y), Z(z) {}
	float X;
	float Y;
	float Z;
};

struct Vector4f
{
	Vector4f() : X(0.f), Y(0.f), Z(0.f), W(0.f) {}
	Vector4f(float x, float y, float z, float w = 1.f) : X(x), Y(y), Z(z), W(w) {}
	float X;
	float Y;
	float Z;
	float W;
};

struct Vector2i
{
	Vector2i() : X(0), Y(0) {}
	Vector2i(int x, int y) : X(x), Y(y) {}
	int X;
	int Y;
};

struct Vector3i
{
	Vector3i() : X(0), Y(0), Z(0) {}
	Vector3i(int x, int y, int z) : X(x), Y(y), Z(z) {}
	int X;
	int Y;
	int Z;
};

struct Vector2u
{
	Vector2u() : X(0), Y(0) {}
	Vector2u(uint32 x, uint32 y) : X(x), Y(y) {}
	uint32 X;
	uint32 Y;
};