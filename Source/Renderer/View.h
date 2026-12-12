#pragma once

#include "Math/AABB.h"
#include "Math/Quaternion.h"
#include "Math/Vector.h"

class View
{
public:
    virtual ~View() = default;
    void SetRotation(const Vector3f& rotation) { ViewRotation = Quaternion::FromDirection(rotation); }

    // Returns identity if the viewport or perspective parameters are invalid.
    Matrix4f GetViewProjMatrix() const;

    AABB2i ViewRect;
    Vector3f ViewPosition;
    Quaternion ViewRotation;
    float Fov = 90.f;
    float Near = 0.1f;
    float Far = 10000.0f;
};
