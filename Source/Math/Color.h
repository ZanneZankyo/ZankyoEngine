#pragma once

#include "EngineCore.h"
#include "Math.h"

struct Color3b
{
    uint32 ToData()
    {
        uint32 data = 0;
        data |= R << 0;
        data |= G << 8;
        data |= B << 16;
        data |= 0xFF << 24;
        return data;
    }
    
    static Color3b RandomColor(float min = 0.f, float max = 1.f)
    {
        return {
            .R = static_cast<uint8>(Math::RandomFloat(min, max) * 255.f),
            .G = static_cast<uint8>(Math::RandomFloat(min, max) * 255.f),
            .B = static_cast<uint8>(Math::RandomFloat(min, max) * 255.f)
        };
    }
    
    uint8 R = 0;
    uint8 G = 0;
    uint8 B = 0;
};

struct Color4b
{
    constexpr Color4b() {}
    constexpr Color4b(uint8 r, uint8 g, uint8 b, uint8 a = 255) : R(r), G(g), B(b), A(a) {}
    constexpr Color4b(const Color3b& color, uint8 a = 255) : R(color.R), G(color.G), B(color.B), A(a) {}
    
    uint32 ToData()
    {
        uint32 data = 0;
        data |= R << 0;
        data |= G << 8;
        data |= B << 16;
        data |= A << 24;
        return data;
    }
    
    static Color4b RandomColor(float min = 0.f, float max = 1.f)
    {
        return { Color3b::RandomColor(min, max), 255 };
    }
    
    uint8 R = 0;
    uint8 G = 0;
    uint8 B = 0;
    uint8 A = 255;
};

struct Color4f
{
    float R = 0.f;
    float G = 0.f;
    float B = 0.f;
    float A = 1.f;
};



