#include "Event.h"

#include <algorithm>

#include "Array.h"

namespace
{
    EventSystem sSystem;
}

void EventSystem::Update(float deltaSeconds)
{
    for (size_t i = sSystem.Timelines.size(); i > 0; --i)
    {
        size_t timelineIndex = i - 1;
        Timeline& timeline = sSystem.Timelines[timelineIndex];
        timeline.CurrentSecond = std::clamp(timeline.CurrentSecond + deltaSeconds, 0.0f, timeline.DurationSeconds);
        timeline.Callback(timeline.PrevSecond, timeline.CurrentSecond);
        timeline.PrevSecond = timeline.CurrentSecond;
        if (timeline.CurrentSecond >= timeline.DurationSeconds)
        {
            ArrayUtils::RemoveAndSwap(sSystem.Timelines, timelineIndex);
        }
    }
    for (size_t i = sSystem.Delays.size(); i > 0; --i)
    {
        size_t delayIndex = i - 1;
        Delay& delay = sSystem.Delays[delayIndex];
        delay.DelaySeconds -= deltaSeconds;
        if (delay.DelaySeconds <= 0.0f)
        {
            delay.Callback();
            ArrayUtils::RemoveAndSwap(sSystem.Delays, delayIndex);
        }
    }
}

void EventSystem::RegisterTimeline(Timeline&& timeline)
{
    sSystem.Timelines.push_back(std::move(timeline));
}

DelayHandle EventSystem::RegisterDelay(Delay&& delay)
{
    sSystem.Delays.push_back(std::move(delay));
    return sSystem.Delays.size() - 1;
}

void EventSystem::TriggerDelayNow(DelayHandle delayHandle)
{
    if (delayHandle < sSystem.Delays.size())
    {
        sSystem.Delays[delayHandle].Callback();
        ArrayUtils::RemoveAndSwap(sSystem.Delays, delayHandle);
    }
}
