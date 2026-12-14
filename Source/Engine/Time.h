#pragma once

class Time
{
public:
	static void Initialize();
	static float Update();
	static float GetDeltaSeconds();
	static float GetDeltaSecondsSinceThisFrame();
	static float GetTime();
	static double GetTimeStamp();
};