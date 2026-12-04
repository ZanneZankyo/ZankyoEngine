#include "MathLibrary.h"
#include <random>
#include <cmath>

namespace
{
	std::random_device gRandomDevice;
	std::mt19937 gRandomNumberGenerator;
	std::uniform_real_distribution<float> gFloatDistribution(0.f, 1.f);
}

float MathLibrary::RandomZeroToOne()
{
	return gFloatDistribution(gRandomNumberGenerator);
}

float MathLibrary::RandomFloat(float min, float max)
{
	return (max - min) * RandomZeroToOne() + min;
}

float MathLibrary::SinRadian(float radian)
{
	return std::sin(radian);
}

float MathLibrary::CosRadian(float radian)
{
	return std::cos(radian);
}

float MathLibrary::SinDegree(float degree)
{
	return SinRadian(degree / 360.f * PI);
}

float MathLibrary::CosDegree(float degree)
{
	return CosRadian(degree / 360.f * PI);
}
