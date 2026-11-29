#pragma once
#include "Collider.h"
#include "Circle.h"

class CircleCollider : public Collider
{
private:
    float m_radius;

public:
    CircleCollider(float radius) : Collider(ColliderType::Circle), m_radius(radius) {}

    float GetRadius() const { return m_radius; }

    bool IsColliding(Collider* other) override;
    Collider* Clone() override;

    void Draw(SDL_Renderer* renderer) override
    {
        for (int i = 0; i < 360; i++)
        {
            float rad = i * M_PI / 180.f;
            int px = m_x + cos(rad) * m_radius;
            int py = m_y + sin(rad) * m_radius;
            SDL_RenderDrawPoint(renderer, px, py);
        }
    }

    float GetLeft() const override { return m_x - m_radius; }
    float GetRight() const override { return m_x + m_radius; }
    float GetTop() const override { return m_y - m_radius; }
    float GetBottom() const override { return m_y + m_radius; }
};
