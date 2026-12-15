#pragma once
#include "Vector.h"

class Noise
{
public:
    static uint32 Uint1D(int positionX, uint32 seed);
    static uint32 Uint2D(int indexX, int indexY, unsigned int seed);
    static float ZeroToOne2D(int indexX, int indexY, unsigned int seed);
    static uint32 Noise2DUint(int indexX, int indexY, uint32 seed);
    static float PerlinNoise2D(const Vector2f& position, float scale, uint32 numOctaves, float octavePersistence, float octaveScale, bool renormalize, uint32 seed);
    static float FractalNoise2D(const Vector2f& position, float scale, uint32 numOctaves, float octavePersistence, float octaveScale, bool renormalize, uint32 seed);
};
