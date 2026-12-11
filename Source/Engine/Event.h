#pragma once

#include <functional>

#include "EngineCore.h"

using TimelineCallback = std::function<void(float prevTime, float currentTime)>;
using DelayCallback = std::function<void()>;

struct Timeline
{
    float Duration = 0.f;
    TimelineCallback Callback;
    float CurrentTime = 0.f;
    float PrevTime = 0.f;
};

struct Delay
{
    float Duration = 0.f;
    DelayCallback Callback;
};

class EventSystem
{
    
public:
    static void Update(float deltaSeconds);
    static void RegisterTimeline(Timeline&& timeline);
    static void RegisterDelay(Delay&& delay);
    
private:
    std::vector<Timeline> Timelines;
    std::vector<Delay> Delays;
};