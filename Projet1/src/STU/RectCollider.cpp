#include "RectCollider.h"
#include "CircleCollider.h"
#include <algorithm>

bool RectCollider::IsColliding(Collider* other)
{
    if (m_isActived == false || other->IsActived() == false)
        return false;

    if (other->GetType() == ColliderType::Rectangle)
    {
        RectCollider* r = (RectCollider*)other;

        return !(GetRight() < r->GetLeft() ||
            GetLeft() > r->GetRight() ||
            GetBottom() < r->GetTop() ||
            GetTop() > r->GetBottom());
    }
    else // Circle
    {
        CircleCollider* c = (CircleCollider*)other;

        Vector2f pos = c->GetPos();
        float radius = c->GetRadius();

        // clamp du point du cercle dans le rectangle
        float closestX = std::max(GetLeft(), std::min(pos.x, GetRight()));
        float closestY = std::max(GetTop(), std::min(pos.y, GetBottom()));

        float dx = closestX - pos.x;
        float dy = closestY - pos.y;

        return dx * dx + dy * dy <= radius * radius;
    }
}

Collider* RectCollider::Clone()
{
    return new RectCollider(m_width, m_height);
}
