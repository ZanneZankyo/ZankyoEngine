#pragma once

#include <functional>

#include "EngineCore.h"

using TimelineCallback = std::function<void(float prevTime, float currentTime)>;
using DelayCallback = std::function<void()>;
using DelayHandle = size_t; 

struct Timeline
{
    float DurationSeconds = 0.f;
    TimelineCallback Callback;
    float CurrentSecond = 0.f;
    float PrevSecond = 0.f;
};

struct Delay
{
    float DelaySeconds = 0.f;
    DelayCallback Callback;
};

class EventSystem
{
    
public:
    static void Update(float deltaSeconds);
    static void RegisterTimeline(Timeline&& timeline);
    static DelayHandle RegisterDelay(Delay&& delay);
    static void TriggerDelayNow(DelayHandle delayHandle);
    
private:
    std::vector<Timeline> Timelines;
    std::vector<Delay> Delays;
};