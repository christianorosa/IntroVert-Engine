#ifndef _INTROVERT_CAMERA_H_
#define _INTROVERT_CAMERA_H_

#include "NameSpace.h"
#include "../include/Vector3D.h"

DECLARE_ENGINE_NAMESPACE

class Camera
{
public:
    Camera();

    Camera(
        Vector3D& pos,
        Vector3D& lookAt,
        Vector3D& up,
        Vector3D& right
    );

    void MoveCamera(Vector3D& direction, float speed);
    void StrafeCam(float speed);

    // Rotación alrededor de un eje. Ángulo en radianes.
    void RotateCamera(float angle, Vector3D& axis);

    // Rotación mediante desplazamiento del ratón en píxeles.
    void RotateCamera(float deltaX, float deltaY);

    void SetPosition(const Vector3D& pos)
    {
        m_pos = pos;
    }

    void SetLookDirection(Vector3D& at)
    {
        m_lookAt = at;
    }

    void SetUpDirection(Vector3D& up)
    {
        m_up = up;
    }

    void SetRightDirection(Vector3D& right)
    {
        m_right = right;
    }

    Vector3D GetPosition()
    {
        return m_pos;
    }

    Vector3D GetLookDirection()
    {
        return m_lookAt;
    }

    Vector3D GetUpDirection()
    {
        return m_up;
    }

    Vector3D GetRightDirection()
    {
        return m_right;
    }

private:
    Vector3D m_pos;
    Vector3D m_lookAt;
    Vector3D m_up;
    Vector3D m_right;
};

END_ENGINE_NAMESPACE

#endif