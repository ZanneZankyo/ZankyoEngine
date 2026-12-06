#pragma once

#include "Vector.h"

struct AABB2f
{
    Vector2f Min;
    Vector2f Max;
};

struct AABB3f
{
    Vector3f Min;
    Vector3f Max;
};

struct AABB2i
{
    Vector2i Min;
    Vector2i Max;
};