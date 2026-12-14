#pragma once

#define PI 3.1415926f
#include <algorithm>

#include "AABB.h"
#include "Matrix.h"

/*
 * Engine assumes right-handed coordinates:
 * Forward: +X
 * Left: +Y
 * Up: +Z
 */

class Math
{
public:
	static float RandomZeroToOne();
	static float RandomFloat(float min, float max);
	static float SinRadian(float radian);
	static float CosRadian(float radian);
	static float SinDegree(float degree);
	static float CosDegree(float degree);
	static float RangeMap(float in, float inMin, float inMax, float outMin, float outMax);
	static float SmoothStep3(float t);
	
	template<typename Type>
	static Type Max(const Type a, const Type b) { return a > b ? a : b; } 
	template<typename Type>
	static Type Min(const Type a, const Type b) { return a < b ? a : b; }

	template<MathScalar T, std::size_t N>
	requires (N == 2 || N == 3)
	static void ClampVector(TVector<T,N>& vector, const TAABB<T,N>& bounds);
};

template <MathScalar T, std::size_t N> requires (N == 2 || N == 3)
void Math::ClampVector(TVector<T, N>& vector, const TAABB<T, N>& bounds)
{
	vector.x = std::clamp(vector.x, bounds.Min.x, bounds.Max.x);
	vector.y = std::clamp(vector.y, bounds.Min.y, bounds.Max.y);
	if constexpr (N == 3)
	{
		vector.z = std::clamp(vector.z, bounds.Min.z, bounds.Max.z);
	}
}
