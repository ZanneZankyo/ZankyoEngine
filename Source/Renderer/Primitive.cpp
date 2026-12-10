#include "Primitive.h"

#include "RHI/RHIGraphicsPipeline.h"

void Primitive::SetVertices(const std::vector<Vector3f>& vertices)
{
    uint32 byteSize = ByteSize(vertices);
    VertexBuffer = RHIBuffer::Create({
        .ByteSize = byteSize,
        .Usage = RHIBufferUsageMask::StorageBuffer
    });
    std::memcpy(VertexBuffer->MapData(), vertices.data(), byteSize);
    VertexBuffer->UnmapData();
    
    VertexCount = static_cast<int>(vertices.size());
}

void Primitive::SetIndices(const std::vector<uint32>& indices)
{
    uint32 byteSize = static_cast<uint32>(indices.size()) * sizeof(uint32);
    IndexBuffer = RHIBuffer::Create({
        .ByteSize = byteSize,
        .Usage = RHIBufferUsageMask::StorageBuffer | RHIBufferUsageMask::IndexBuffer
    });
    std::memcpy(IndexBuffer->MapData(), indices.data(), byteSize);
    IndexBuffer->UnmapData();
    
    IndexCount = static_cast<int>(indices.size());
}

void Primitive::SetColors(const std::vector<Vector3f>& colors)
{
    uint32 byteSize = ByteSize(colors);
    ColorBuffer = RHIBuffer::Create({
        .ByteSize = byteSize,
        .Usage = RHIBufferUsageMask::StorageBuffer
    });
    std::memcpy(ColorBuffer->MapData(), colors.data(), byteSize);
    ColorBuffer->UnmapData();
}

void Primitive::SetGraphicsPipeline(const RHIGraphicsPipelineDesc& desc)
{
    GraphicsPipeline = RHIGraphicsPipeline::GetOrCreate(desc);
}
