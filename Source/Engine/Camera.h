#pragma once
#include "Renderer/View.h"

class Camera : public View
{
public:
    virtual void Update(float deltaSeconds);
};

class FreeCamera : public Camera
{
public:
    virtual void Update(float deltaSeconds) override;
public:
    float CameraSpeed = 1.f;
};