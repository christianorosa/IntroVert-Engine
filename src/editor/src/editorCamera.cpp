#include "../include/editorCamera.h"
#include <algorithm>
#include <cmath>

namespace Editor
{
    EditorCamera::EditorCamera() { Reset(); }

    void EditorCamera::Reset()
    {
        m_camera.SetPosition(IntroVert::Vector3D(0, 0, 5));
        IntroVert::Vector3D target(0, 0, 0), up(0, 1, 0), right(1, 0, 0);
        m_camera.SetLookDirection(target);
        m_camera.SetUpDirection(up);
        m_camera.SetRightDirection(right);
    }

    void EditorCamera::Navigate(float forward, float right, float up,
        float mouseX, float mouseY, bool fast, double deltaTime)
    {
        m_camera.RotateCamera(mouseX, mouseY);
        auto direction = m_camera.GetLookDirection() - m_camera.GetPosition();
        direction.Normalize();
        auto movement = direction * forward + m_camera.GetRightDirection() * right
            + IntroVert::Vector3D(0, 1, 0) * up;
        if (movement.Magnitude() > 0.00001f && std::isfinite(deltaTime))
        {
            movement.Normalize();
            const float dt = static_cast<float>(std::clamp(deltaTime, 0.0, 0.1));
            m_camera.MoveCamera(movement, (fast ? 12.0f : 4.0f) * dt);
        }
    }

    IntroVert::Matrix4x4 EditorCamera::GetViewMatrix()
    {
        IntroVert::Matrix4x4 view;
        view.Identity();
        view.CreateViewMatrix(m_camera.GetPosition(),
            m_camera.GetLookDirection() - m_camera.GetPosition(),
            m_camera.GetUpDirection(), m_camera.GetRightDirection());
        return view;
    }

    IntroVert::Matrix4x4 EditorCamera::GetProjectionMatrix(float aspect) const
    {
        IntroVert::Matrix4x4 projection;
        projection.CreatePerspectiveMatrix(1.0471975512f, aspect, 0.1f, 1000.0f);
        return projection;
    }
}
