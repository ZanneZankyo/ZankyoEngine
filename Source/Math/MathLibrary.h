#pragma once

#define PI 3.1415926

class MathLibrary
{
public:
	static float RandomZeroToOne();
	static float RandomFloat(float min, float max);
	static float SinRadian(float radian);
	static float CosRadian(float radian);
	static float SinDegree(float degree);
	static float CosDegree(float degree);
};