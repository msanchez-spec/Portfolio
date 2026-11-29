#include "BombProjectile.h"
#include "EntityManager.h"
#include "NormalProjectile.h"
#include "CircleCollider.h"
#include "Image.h"

BombProjectile::BombProjectile(Collider* collider, float speed, int damage) : Projectile(collider, speed, damage)
{
	m_timer = 0.f;
	m_explodeTime = 0.5f;
}

void BombProjectile::Update(SDL_Renderer* renderer, float dt)
{
	m_timer += dt;

	if (m_timer >= m_explodeTime)
	{
		Explode();
		Destroy();
	}

	Entity::Update(renderer, dt);
}

void BombProjectile::Explode()
{
	static const Vector2f dirs[8] = {
		{ 0,-1 }, { 0,1 }, { -1,0 }, { 1,0 },
		{ -1,-1 }, { 1,-1 }, { -1,1 }, { 1,1 }
	};

	EntityManager& em = EntityManager::Get();

	for (const auto& d : dirs)
	{
		NormalProjectile* p = new NormalProjectile(new CircleCollider(7), 400, 10);

		p->SetSprite(nullptr, m_sprite->GetFilePath());
		p->GetSprite()->Resize(24, 24);
		p->SetPosition(m_x, m_y);
		p->SetDirection(d.x, d.y);

		em.AddEnemyProjectiles(p);
	}
}

Projectile* BombProjectile::Clone()
{
	BombProjectile* p = new BombProjectile(m_collider->Clone(), m_speed, m_damage);

	p->SetSprite(nullptr, m_sprite->GetFilePath());
	p->GetSprite()->Resize(32, 32);

	return p;
}
