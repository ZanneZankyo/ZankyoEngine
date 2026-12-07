#pragma once

class RHISemaphore
{
public:
    virtual ~RHISemaphore() = default;
};

class RHIFence
{
public:
    virtual ~RHIFence() = default;
    virtual bool Wait() = 0;
    virtual void Reset() = 0;
};