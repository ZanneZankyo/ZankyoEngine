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
