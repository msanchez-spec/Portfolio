#include "Collider.h"

Collider::Collider(ColliderType type)
{
    m_type = type;
    m_x = 0;
    m_y = 0;
    m_offsetX = 0;
    m_offsetY = 0;

    m_isActived = true;
}

void Collider::SetOffset(float ox, float oy)
{
    m_offsetX = ox;
    m_offsetY = oy;
}

void Collider::SetPosition(float x, float y)
{
    m_x = x + m_offsetX;
    m_y = y + m_offsetY;
}