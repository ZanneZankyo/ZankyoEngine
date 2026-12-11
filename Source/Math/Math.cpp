#include "Math.h"
#include <atomic>
#include <cmath>
#include <random>

namespace
{
	std::atomic<std::mt19937::result_type> gNextRandomSeed{std::mt19937::default_seed};
}

std::mt19937& MathDetail::GetRandomNumberGenerator() noexcept
{
	thread_local std::mt19937 generator{gNextRandomSeed.fetch_add(1, std::memory_order_relaxed)};
	return generator;
}

float Math::RandomZeroToOne()
{
	return std::uniform_real_distribution<float>{0.f, 1.f}(MathDetail::GetRandomNumberGenerator());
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
