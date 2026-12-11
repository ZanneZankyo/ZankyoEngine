#include "Time.h"
#include <chrono>

namespace
{
	using Clock = std::chrono::steady_clock;
	using TimePoint = std::chrono::time_point<Clock>;
	using Duration = std::chrono::duration<float>;
	TimePoint sStartTime;
	TimePoint sPrevTime;
	float sDeltaTime;
}

void Time::Initialize()
{
	sStartTime = Clock::now();
	sPrevTime = sStartTime;
	sDeltaTime = 0.f;
}

float Time::Update()
{
	TimePoint currentTime = Clock::now();
	Duration deltaDuration = currentTime - sPrevTime;
	sDeltaTime = deltaDuration.count();
	sPrevTime = currentTime;
	return sDeltaTime;
}

float Time::GetDeltaSeconds()
{
	return sDeltaTime;
}

float Time::GetDeltaSecondsSinceThisFrame()
{
	TimePoint currentTime = Clock::now();
	Duration deltaDuration = currentTime - sPrevTime;
	return deltaDuration.count();
}

float Time::GetTotalSeconds()
{
	TimePoint currentTime = Clock::now();
	Duration deltaDuration = currentTime - sStartTime;
	return deltaDuration.count();
}

float Time::GetTime()
{
	return Duration(sPrevTime - sStartTime).count();
}
