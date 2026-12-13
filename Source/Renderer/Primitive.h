#pragma once
#include <vector>

#include "Engine/Pointers.h"
#include "RHI/RHIBuffer.h"

class Primitive
{
public:
    virtual ~Primitive() = default;
    void SetVertices(const std::vector<Vector3f>& vertices);
    void SetIndices(const std::vector<uint32>& indices);
    void SetColors(const std::vector<Vector3f>& colors);
    void SetGraphicsPipeline(const RHIGraphicsPipelineDesc& desc);
    
    RHIBuffer* GetVertexBuffer() const { return VertexBuffer.Get(); }
    RHIBuffer* GetIndexBuffer() const { return IndexBuffer.Get(); }
    RHIBuffer* GetColorBuffer() const { return ColorBuffer.Get(); }
    virtual RHIBuffer* GetInstanceBuffer() { return nullptr; }
    
    int GetVertexCount() const { return VertexCount; }
    int GetIndexCount() const { return IndexCount; }
    virtual int GetInstanceCount() const { return 1; }

    RHIGraphicsPipeline* GraphicsPipeline = nullptr;
protected:
    UniquePtr<RHIBuffer> VertexBuffer;
    UniquePtr<RHIBuffer> IndexBuffer;
    UniquePtr<RHIBuffer> ColorBuffer;
    
    int VertexCount = 0;
    int IndexCount = 0;
};
