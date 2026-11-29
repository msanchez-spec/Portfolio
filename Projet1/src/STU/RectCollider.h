#pragma once
#include "Collider.h"
#include "Rectangle.h"

class RectCollider : public Collider
{
private:
    float m_width;
    float m_height;

public:
    RectCollider(float width, float height) : Collider(ColliderType::Rectangle), m_width(width), m_height(height) {}

    float GetLeft() const override { return m_x - m_width * 0.5f; }
    float GetRight() const override { return m_x + m_width * 0.5f; }
    float GetTop() const override { return m_y - m_height * 0.5f; }
    float GetBottom() const override { return m_y + m_height * 0.5f; }

    bool IsColliding(Collider* other) override;
    Collider* Clone() override;

    void Draw(SDL_Renderer* renderer) override
    {
        SDL_Rect r;
        r.x = (int)(m_x - m_width * 0.5f);
        r.y = (int)(m_y - m_height * 0.5f);
        r.w = (int)m_width;
        r.h = (int)m_height;

        SDL_RenderDrawRect(renderer, &r);
    }
};
