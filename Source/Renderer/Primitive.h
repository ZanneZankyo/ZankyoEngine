#pragma once
#include <vector>

#include "Engine/Pointers.h"
#include "RHI/RHIBuffer.h"

class Primitive
{
public:
    void SetVertices(const std::vector<Vector3f>& vertices);
    void SetIndices(const std::vector<uint32>& indices);
    void SetColors(const std::vector<Vector3f>& colors);
    void SetGraphicsPipeline(const RHIGraphicsPipelineDesc& desc);
    
    RHIBuffer* GetVertexBuffer() const { return VertexBuffer.Get(); }
    RHIBuffer* GetIndexBuffer() const { return IndexBuffer.Get(); }
    RHIBuffer* GetColorBuffer() const { return ColorBuffer.Get(); }
    
    int GetDrawVertexCount() const { return DrawVertexCount; }

    RHIGraphicsPipeline* GraphicsPipeline = nullptr;
private:
    UniquePtr<RHIBuffer> VertexBuffer;
    UniquePtr<RHIBuffer> IndexBuffer;
    UniquePtr<RHIBuffer> ColorBuffer;
    
    int DrawVertexCount = 0;
    int DrawIndexCount = 0;
};
