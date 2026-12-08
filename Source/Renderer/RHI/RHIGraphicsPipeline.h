#pragma once

#include "RHI.h"

struct RHIGraphicsPipelineDesc;

class RHIGraphicsPipeline
{
public:
    virtual ~RHIGraphicsPipeline() = default;
    
    static RHIGraphicsPipeline* GetOrCreate(const RHIGraphicsPipelineDesc& desc);
};

inline RHIGraphicsPipeline* RHIGraphicsPipeline::GetOrCreate(const RHIGraphicsPipelineDesc& desc)
{
    RHI* rhi = RHI::GetInstance();
    return rhi->GetOrCreateGraphicsPipeline(desc);
}