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
    UniquePtr<RHISemaphore> PresentCompleteSemaphore;
    std::vector<UniquePtr<RHISemaphore>> RenderFinishedSemaphores;
    UniquePtr<RHIFence> DrawFence;
};
