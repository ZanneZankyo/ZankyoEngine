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
        timeline.CurrentTime = std::clamp(timeline.CurrentTime + deltaSeconds, 0.0f, timeline.Duration);
        timeline.Callback(timeline.PrevTime, timeline.CurrentTime);
        timeline.PrevTime = timeline.CurrentTime;
        if (timeline.CurrentTime >= timeline.Duration)
        {
            ArrayUtils::RemoveAndSwap(sSystem.Timelines, timelineIndex);
        }
    }
    for (size_t i = sSystem.Delays.size(); i > 0; --i)
    {
        size_t delayIndex = i - 1;
        Delay& delay = sSystem.Delays[delayIndex];
        delay.Duration -= deltaSeconds;
        if (delay.Duration <= 0.0f)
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

void EventSystem::RegisterDelay(Delay&& delay)
{
    sSystem.Delays.push_back(std::move(delay));
}
