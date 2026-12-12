#include "Camera.h"

#include "Input.h"

void Camera::Update(float)
{
}

void FreeCamera::Update(float deltaSeconds)
{
    if (Input::IsFocused())
    {
        if (Input::IsKeyDown('W') || Input::IsKeyDown(KeyCode::Up))
        {
            ViewPosition += ViewRotation.Forward() * CameraSpeed * deltaSeconds;
        }
        if (Input::IsKeyDown('S') || Input::IsKeyDown(KeyCode::Down))
        {
            ViewPosition += -ViewRotation.Forward() * CameraSpeed * deltaSeconds;
        }
        if (Input::IsKeyDown('A') || Input::IsKeyDown(KeyCode::Left))
        {
            ViewPosition += ViewRotation.Left() * CameraSpeed * deltaSeconds;
        }
        if (Input::IsKeyDown('D') || Input::IsKeyDown(KeyCode::Right))
        {
            ViewPosition += -ViewRotation.Left() * CameraSpeed * deltaSeconds;
        }

        const Vector2i screenCenter = Input::GetScreenCenter();
        const Vector2i mouseDelta = Input::GetCursorPosition() - screenCenter;
        const Vector2f& sensitivity = Input::GetMouseSensitivity();
        ViewRotation.RotateUpDegree(-static_cast<float>(mouseDelta.y) * sensitivity.y);
        ViewRotation.RotateRightDegree(static_cast<float>(mouseDelta.x) * sensitivity.x);
        Input::SetCursorPosition(screenCenter);
    }
}
