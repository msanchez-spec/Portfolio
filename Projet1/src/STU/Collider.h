#pragma once
#include <SDL.h>
#include "Maths.h"

enum class ColliderType
{
    Rectangle,
    Circle
};

class Collider
{
protected:
    float m_x;
    float m_y;
    float m_offsetX;
    float m_offsetY;
    ColliderType m_type;

    bool m_isActived;

public:
    Collider(ColliderType type);
    virtual ~Collider() {}

    ColliderType GetType() const { return m_type; }
    Vector2f GetPos() const { return { m_x, m_y }; }

    virtual void SetOffset(float ox, float oy);
    virtual void SetPosition(float x, float y);
    virtual void SetActive(bool value) { m_isActived = value; }

    virtual bool IsActived() { return m_isActived; }

    virtual bool IsColliding(Collider* other) = 0;
    virtual Collider* Clone() = 0;

    virtual void Draw(SDL_Renderer* renderer) = 0; // debug

    virtual float GetLeft() const = 0;
    virtual float GetRight() const = 0;
    virtual float GetTop() const = 0;
    virtual float GetBottom() const = 0;
};
