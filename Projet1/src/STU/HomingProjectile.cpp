#include "HomingProjectile.h"
#include "Maths.h"
#include "Entity.h"
#include "Image.h"
#include "Collider.h"

HomingProjectile::HomingProjectile(Collider* collider, float speed, int damage, Entity* target) : Projectile(collider, speed, damage)
{
	m_target = target;
	m_homingTime = 0.5f;
	m_timer = 0.f;

	m_isExplodeOnExplosion = true;
}

void HomingProjectile::Update(SDL_Renderer* renderer, float dt)
{
    m_timer += dt;

    if (m_target && m_timer <= m_homingTime)
    {
        Vector2f targetPos = m_target->GetCollider()->GetPos();
        Vector2f myPos = m_collider->GetPos();

        Vector2f dir;
        dir.x = targetPos.x - myPos.x;
        dir.y = targetPos.y - myPos.y;

        SetDirection(dir.x, dir.y);

        float angle = atan2(dir.y, dir.x) * 180.f / M_PI;
        m_sprite->SetRotation(angle + 90.f);                            // +90 car sprite oriente vers le haut dans la spitesheet
    }

	Entity::Update(renderer, dt);
}

Projectile* HomingProjectile::Clone()
{
	HomingProjectile* p = new HomingProjectile(m_collider->Clone(), m_speed, m_damage, m_target);

	p->SetSprite(nullptr, m_sprite->GetFilePath());
	p->GetSprite()->Resize(70, 70);

	return p;
}
