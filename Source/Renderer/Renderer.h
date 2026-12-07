#pragma once
#include "EngineCore.h"

#include <vector>

class RHISemaphore;
class RHIFence;

class Renderer
{
public:
    Renderer();
    ~Renderer();
    void Render();
    
    static Renderer* GetInstance();
private:
    std::vector<UniquePtr<RHISemaphore>> PresentCompleteSemaphores;
    std::vector<UniquePtr<RHIFence>> InFlightFences;
    uint32 FrameIndex = 0;
};
