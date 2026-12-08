#pragma once

#include "RHI.h"

class RHIBuffer
{
public:
    virtual ~RHIBuffer() = default;
    virtual void* MapData() = 0;
    virtual void UnmapData() = 0;
    
    const RHIBufferDesc& GetDesc() const { return Desc; }
    uint32 GetBindlessIndex() const { return BindlessIndex; }
    
    static RHIBuffer* Create(const RHIBufferDesc& desc);
protected:
    RHIBufferDesc Desc;
    uint32 BindlessIndex = INDEX_NONE;
};

inline RHIBuffer* RHIBuffer::Create(const RHIBufferDesc& desc)
{
    RHI* rhi = RHI::GetInstance();
    return rhi->CreateBuffer(desc);
}