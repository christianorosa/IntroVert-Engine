
#include "../include/Camera.h"

#include <cmath>

DECLARE_ENGINE_NAMESPACE

namespace
{
    constexpr float PI = 3.14159265358979323846f;
    constexpr float DEG_TO_RAD = PI / 180.0f;

    constexpr float MOUSE_SENSITIVITY = 0.15f;
    constexpr float MAX_PITCH = 89.0f * DEG_TO_RAD;
    constexpr float EPSILON = 0.00001f;

    float ClampFloat(float value, float minimum, float maximum)
    {
        if (value < minimum)
            return minimum;

        if (value > maximum)
            return maximum;

        return value;
    }

    Vector3D RotateVector(
        Vector3D vector,
        Vector3D axis,
        float angle)
    {
        if (axis.Magnitude() < EPSILON)
            return vector;

        axis.Normalize();

        const float cosine = std::cos(angle);
        const float sine = std::sin(angle);

        const Vector3D cross = axis.CrossProduct(vector);
        const float dot = axis.Dot3(vector);

        return vector * cosine
            + cross * sine
            + axis * (dot * (1.0f - cosine));
    }
}

Camera::Camera()
{
    m_pos = Vector3D(0.0f, 0.0f, 0.0f);
    m_lookAt = Vector3D(0.0f, 0.0f, -1.0f);
    m_up = Vector3D(0.0f, 1.0f, 0.0f);
    m_right = Vector3D(1.0f, 0.0f, 0.0f);
}

Camera::Camera(
    Vector3D& pos,
    Vector3D& lookAt,
    Vector3D& up,
    Vector3D& right)
{
    m_pos = pos;
    m_lookAt = lookAt;
    m_up = up;
    m_right = right;
}

void Camera::MoveCamera(Vector3D& direction, float speed)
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
    Vector3D direction = m_lookAt - m_pos;

    if (direction.Magnitude() < EPSILON ||
        axis.Magnitude() < EPSILON)
    {
        return;
    }

    direction.Normalize();
    direction = RotateVector(direction, axis, angle);

    if (direction.Magnitude() < EPSILON)
        return;

    direction.Normalize();

    const Vector3D worldUp(0.0f, 1.0f, 0.0f);

    Vector3D right = direction.CrossProduct(worldUp);

    // Evitar una base degenerada cuando la dirección es casi vertical.
    if (right.Magnitude() < EPSILON)
        right = m_right;

    if (right.Magnitude() < EPSILON)
        return;

    right.Normalize();

    Vector3D up = right.CrossProduct(direction);

    if (up.Magnitude() < EPSILON)
        return;

    up.Normalize();

    m_right = right;
    m_up = up;
    m_lookAt = m_pos + direction;
}

void Camera::RotateCamera(float deltaX, float deltaY)
{
    Vector3D direction = m_lookAt - m_pos;

    if (direction.Magnitude() < EPSILON)
        return;

    direction.Normalize();

    const Vector3D worldUp(0.0f, 1.0f, 0.0f);

    // Rotación horizontal (yaw).
    const float yaw =
        -deltaX * MOUSE_SENSITIVITY * DEG_TO_RAD;

    direction = RotateVector(direction, worldUp, yaw);

    if (direction.Magnitude() < EPSILON)
        return;

    direction.Normalize();

    // Calcular la inclinación vertical actual.
    const float currentPitch = std::asin(
        ClampFloat(direction.y, -1.0f, 1.0f)
    );

    // Limitar la inclinación para evitar invertir la cámara.
    const float targetPitch = ClampFloat(
        currentPitch -
        deltaY * MOUSE_SENSITIVITY * DEG_TO_RAD,
        -MAX_PITCH,
        MAX_PITCH
    );

    const float pitchDelta = targetPitch - currentPitch;

    // Eje horizontal de la cámara para aplicar el pitch.
    Vector3D right = direction.CrossProduct(worldUp);

    if (right.Magnitude() < EPSILON)
        return;

    right.Normalize();

    direction = RotateVector(
        direction,
        right,
        pitchDelta
    );

    if (direction.Magnitude() < EPSILON)
        return;

    direction.Normalize();

    // Reconstruir los tres vectores de orientación.
    right = direction.CrossProduct(worldUp);

    if (right.Magnitude() < EPSILON)
        return;

    right.Normalize();

    Vector3D up = right.CrossProduct(direction);

    if (up.Magnitude() < EPSILON)
        return;

    up.Normalize();

    m_right = right;
    m_up = up;
    m_lookAt = m_pos + direction;
}

END_ENGINE_NAMESPACE
