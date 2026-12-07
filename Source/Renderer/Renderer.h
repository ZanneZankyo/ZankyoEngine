#pragma once
#include "EngineCore.h"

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
    uint32 SwapChainIndex = 0;
    
    UniquePtr<RHISemaphore> PresentCompleteSemaphore;
    UniquePtr<RHISemaphore> RenderFinishedSemaphore;
    UniquePtr<RHIFence> DrawFence;
};
