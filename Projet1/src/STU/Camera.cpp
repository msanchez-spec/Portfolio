#include "Camera.h"
#include <cstdlib>

Camera& Camera::Get()
{
    static Camera instance;
    return instance;
}

Camera::Camera()
{
    m_shakeTimer = 0.f;
    m_shakeDuration = 0.f;
    m_shakeIntensity = 0.f;
    m_offset = { 0.f, 0.f };
}

void Camera::StartShake(float duration, float intensity)
{
    m_shakeDuration = duration;
    m_shakeTimer = duration;
    m_shakeIntensity = intensity;
}

void Camera::Update(float dt)
{
    if (m_shakeTimer > 0.f)
    {
        m_shakeTimer -= dt;

        float x = ((rand() % 200 - 100) / 100.f) * m_shakeIntensity;
        float y = ((rand() % 200 - 100) / 100.f) * m_shakeIntensity;

        m_offset = { x, y };
    }
    else
    {
        m_offset = { 0.f, 0.f };
    }
}

Vector2f Camera::GetOffset() const
{
    return m_offset;
}
