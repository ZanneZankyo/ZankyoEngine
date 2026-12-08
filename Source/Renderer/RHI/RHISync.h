#pragma once

#include "RHI.h"

class RHISemaphore
{
public:
    virtual ~RHISemaphore() = default;
    
    static RHISemaphore* Create();
};

class RHIFence
{
public:
    virtual ~RHIFence() = default;
    virtual bool Wait() = 0;
    virtual void Reset() = 0;

    static RHIFence* Create();
};

inline RHISemaphore* RHISemaphore::Create()
{
    RHI* rhi = RHI::GetInstance();
    return rhi->CreateSemaphore();
}

inline RHIFence* RHIFence::Create()
{
    RHI* rhi = RHI::GetInstance();
    return rhi->CreateFence();
}