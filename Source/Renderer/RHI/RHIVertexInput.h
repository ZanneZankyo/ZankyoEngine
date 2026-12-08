#pragma once
#include "RHITypes.h"
#include "Math/Vector.h"

struct RHIVertexInputPositionOnly
{
    Vector3f Position;
    
    static RHIVertexInputBindingDesc GetBindingDesc() 
    { 
        return {
            .Binding = 0, 
            .Stride = sizeof(Position), 
            .InputRate = RHIVertexInputRate::Vertex
        }; 
    }
    static std::array<RHIVertexInputAttributeDesc, 1> getAttributeDescriptions()
    {
        return {
            {
                .Location = 0, 
                .Binding = 0, 
                .Format = RHIFormat::R32G32B32float, 
                .offset = offsetof(RHIVertexInputPositionOnly, Position)
            }
        };
    }
};

struct RHIVertexInputPositionAndColor
{
    Vector3f Position;
    Vector3f Color;
    
    static RHIVertexInputBindingDesc GetBindingDesc() 
    { 
        return {
            .Binding = 0, 
            .Stride = sizeof(Position) + sizeof(Color),
            .InputRate = RHIVertexInputRate::Vertex
        }; 
    }
    static std::array<RHIVertexInputAttributeDesc, 2> getAttributeDescriptions()
    {
        return {
            {
                .Location = 0, 
                .Binding = 0, 
                .Format = RHIFormat::R32G32B32float, 
                .offset = offsetof(RHIVertexInputPositionOnly, Position)
            },
            {
                .Location = 1, 
                .Binding = 0, 
                .Format = RHIFormat::R32G32B32float, 
                .offset = offsetof(RHIVertexInputPositionOnly, Color)
            }
        };
    }
};

