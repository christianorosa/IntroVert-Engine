#pragma once
#include "../../engine/maths/include/Camera.h"
#include "../../engine/maths/include/Matrix.h"

namespace Editor
{
    class EditorCamera
    {
    public:
        EditorCamera();
        void Reset();
        void Navigate(float forward, float right, float up,
            float mouseX, float mouseY, bool fast, double deltaTime);
        IntroVert::Matrix4x4 GetViewMatrix();
        IntroVert::Matrix4x4 GetProjectionMatrix(float aspect) const;
        IntroVert::Vector3D GetPosition() { return m_camera.GetPosition(); }
    private:
        IntroVert::Camera m_camera;
    };
}
