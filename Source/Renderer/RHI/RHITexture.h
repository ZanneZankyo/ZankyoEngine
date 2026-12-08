#pragma once

#include "RHI.h"
#include "Math/Vector.h"

struct RHITextureDesc
{
    Vector2u Dimension;
    RHIFormat Format = RHIFormat::R32G32B32A32float;
};

class RHITexture
{
public:
    virtual ~RHITexture() = default;
    const RHITextureDesc& GetDesc() const { return Desc; }
protected:
    RHITextureDesc Desc;
};