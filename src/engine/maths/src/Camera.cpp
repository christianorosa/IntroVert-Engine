

#include"../include/Camera.h"
#include"../include/Quaternion.h"


DECLARE_ENGINE_NAMESPACE


Camera::Camera()
{
   m_lookAt.z = -1;
   m_up.y = 1;
   m_right.x = 1;
}


Camera::Camera(Vector3D &pos, Vector3D &lookAt,
               Vector3D &up, Vector3D &right)
{
   m_pos = pos;
   m_lookAt = lookAt;
   m_up = up;
   m_right = right;
}


void Camera::MoveCamera(Vector3D &direction, float speed)
{
	m_pos += direction * speed;
	m_lookAt += direction * speed;
}


void Camera::StrafeCam(float speed)
{
   MoveCamera(m_right, speed);
}




void Camera::RotateCamera(float angle, Vector3D& axis)
{
    Vector3D dir = m_lookAt - m_pos;
    dir.Normalize();

    if (axis.Magnitude() < 0.00001f ||
        dir.Magnitude() < 0.00001f)
    {
        return;
    }

    Quaternion rotation;
    rotation.RotationAxisToQuaternion(angle, axis);

    Quaternion view(dir.x, dir.y, dir.z, 0.0f);
    Quaternion rotatedView =
        rotation * view * rotation.Conjugate();

    dir = Vector3D(
        rotatedView.x,
        rotatedView.y,
        rotatedView.z
    );

    dir.Normalize();
    m_lookAt = m_pos + dir;

    Vector3D worldUp(0.0f, 1.0f, 0.0f);
    m_right = dir.CrossProduct(worldUp);

    if (m_right.Magnitude() > 0.00001f)
    {
        m_right.Normalize();
        m_up = m_right.CrossProduct(dir);
        m_up.Normalize();
    }
}


void Camera::RotateCamera(float deltaX, float deltaY)
{
    Vector3D worldUp(0.0f, 1.0f, 0.0f);
    Vector3D dir = m_lookAt - m_pos;
    dir.Normalize();

    Vector3D right = dir.CrossProduct(worldUp);
    right.Normalize();

    RotateCamera(deltaY, right);
    RotateCamera(deltaX, worldUp);
}



END_ENGINE_NAMESPACE