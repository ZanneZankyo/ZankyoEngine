#pragma once

#define PI 3.1415926f
#include "Matrix.h"

class Math
{
public:
	static float RandomZeroToOne();
	static float RandomFloat(float min, float max);
	static float SinRadian(float radian);
	static float CosRadian(float radian);
	static float SinDegree(float degree);
	static float CosDegree(float degree);
	template<typename Type>
	static Type Max(const Type a, const Type b) { return a > b ? a : b; } 
	template<typename Type>
	static Type Min(const Type a, const Type b) { return a < b ? a : b; }
};
