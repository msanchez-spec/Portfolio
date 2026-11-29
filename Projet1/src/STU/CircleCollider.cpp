#include "CircleCollider.h"
#include "RectCollider.h"

bool CircleCollider::IsColliding(Collider* other)
{
    if (m_isActived == false || other->IsActived() == false)
        return false;

    if (other->GetType() == ColliderType::Circle)
    {
        CircleCollider* c = (CircleCollider*)other;

        float dx = c->m_x - m_x;
        float dy = c->m_y - m_y;
        float r = m_radius + c->m_radius;

        return dx * dx + dy * dy <= r * r;
    }
    else
    {
        return other->IsColliding(this);
    }
}

Collider* CircleCollider::Clone()
{
    return new CircleCollider(m_radius);
}
