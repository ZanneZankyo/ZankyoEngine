#include "RHI.h"

namespace
{
    RHI* sRHIInstance = nullptr;
}

RHI::RHI()
{
    if (sRHIInstance == nullptr)
    {
        sRHIInstance = this;
    }
}

RHI::~RHI()
{
    if (sRHIInstance == this)
    {
        sRHIInstance = nullptr;
    }
}

RHI* RHI::GetInstance()
{
    return sRHIInstance;
}
