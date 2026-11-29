#include "BouncyXEnemy.h"
#include "Utilities.h"
#include "Projectile.h"
#include "Image.h"
#include "EntityManager.h"

BouncyXEnemy::BouncyXEnemy(Collider* collider, float speed, int maxHealth) : Enemy(collider, speed, maxHealth) {}

void BouncyXEnemy::Shoot() {
	if (m_fireTimer < m_fireCouldown)
		return;

	m_fireTimer = 0.f;

	Projectile* proj = m_projectile->Clone();
	proj->SetPosition(m_x, m_y);
	proj->GetSprite()->Resize(64, 64);

	if (m_y > CENTER_Y) {

		proj->SetDirection(0, -1);

	}
	else {
		proj->SetDirection(0, 1);
	}

	EntityManager& em = EntityManager::Get();
	em.AddEnemyProjectiles(proj);
}

void BouncyXEnemy::Update(SDL_Renderer* renderer, float dt) 
{

	if (IsTouchingTheEdgeX(WIDTH)) {

		dirX *= -1;

		SetDirection(dirX, 0);
	}

	Enemy::Update(renderer, dt);
}