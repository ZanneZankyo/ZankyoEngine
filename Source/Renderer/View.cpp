#include "View.h"

#include <cmath>
#include <numbers>

#include "Platform/Application.h"

Matrix4f View::GetViewProjMatrix() const
{
    
    int32 width = static_cast<int32>(ViewRect.Max.x) - ViewRect.Min.x;
    int32 height = static_cast<int32>(ViewRect.Max.y) - ViewRect.Min.y;
    if (width == 0 && height == 0)
    {
        Application* app = Application::GetInstance();
        app->GetFramebufferSize(width, height);
    }
    if (width <= 0 || height <= 0 || !(Fov > 0.0f && Fov < 180.0f) ||
        !(Near > 0.0f && Far > Near && std::isfinite(Far)))
        return Matrix4f::Identity();

    Matrix4f view = ViewRotation.GetNormalized().Conjugate().ToMatrix4();
    view.t = Vector4f{-ViewPosition, 1.0f} * view;

    const float aspectRatio = static_cast<float>(width) / static_cast<float>(height);
    const float verticalScale = static_cast<float>(1.0 / std::tan(Fov * (std::numbers::pi / 360.0)));
    const float depthScale = Far / (Far - Near);

    // Camera space uses +X forward, +Y left, and +Z up.
    // Vulkan's positive-height viewport has downward Y and depth in [0, 1].
    const Matrix4f projection{
        {0.0f, 0.0f, depthScale, 1.0f},
        {-verticalScale / aspectRatio, 0.0f, 0.0f, 0.0f},
        {0.0f, -verticalScale, 0.0f, 0.0f},
        {0.0f, 0.0f, -Near * depthScale, 0.0f}
    };

    return view * projection;
}
