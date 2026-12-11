#pragma once

#include "EngineCore.h"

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
    
    uint8 R = 0;
    uint8 G = 0;
    uint8 B = 0;
};

struct Color4b
{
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



