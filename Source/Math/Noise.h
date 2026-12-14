#pragma once
#include "Vector.h"

class Noise
{
public:
    static uint32 Noise1DUint(int positionX, uint32 seed);
    static uint32 Noise2DUint(int indexX, int indexY, uint32 seed);
    static float PerlinNoise2D(const Vector2f& position, float scale, uint32 numOctaves, float octavePersistence, float octaveScale, bool renormalize, unsigned int seed);
};
