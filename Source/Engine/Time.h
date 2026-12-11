#pragma once

class Time
{
public:
	static void Initialize();
	static float Update();
	static float GetDeltaSeconds();
	static float GetDeltaSecondsSinceThisFrame();
	static float GetTotalSeconds();
	static float GetTime();
};