#pragma once
#include "Maths.h"

class Camera
{
public:
    static Camera& Get();

    void Update(float dt);

    void StartShake(float duration, float intensity);

    Vector2f GetOffset() const;

private:
    Camera();

    float m_shakeTimer;
    float m_shakeDuration;
    float m_shakeIntensity;

    Vector2f m_offset;
};
