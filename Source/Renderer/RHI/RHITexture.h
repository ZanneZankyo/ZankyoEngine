#pragma once

#include "Math/Vector.h"

struct RHITextureDesc
{
    Vector2u Dimension;
};

class RHITexture
{
public:
    const RHITextureDesc& GetDesc() const { return Desc; }
protected:
    RHITextureDesc Desc;
};