#include "BouncyYEnemy.h"
#include "Utilities.h"
#include "Projectile.h"
#include "Image.h"
#include "EntityManager.h"

BouncyYEnemy::BouncyYEnemy(Collider* collider, float speed, int maxHealth) : Enemy(collider, speed, maxHealth) {}

void BouncyYEnemy::Shoot() {
	if (m_fireTimer < m_fireCouldown)
		return;

	m_fireTimer = 0.f;

	Projectile* proj = m_projectile->Clone();
	proj->SetPosition(m_x, m_y);
	proj->GetSprite()->Resize(32, 32);

	if (m_x > CENTER_X) {
		
		proj->SetDirection(-1, 0);
	}
	else {
		proj->SetDirection(1, 0);
	}

	EntityManager& em = EntityManager::Get();
	em.AddEnemyProjectiles(proj);
}

void BouncyYEnemy::Update(SDL_Renderer* renderer, float dt) 
{

	if (IsTouchingTheEdgeY(HEIGHT)) {

		dirY *= -1;
		SetDirection(0, dirY);
	}

	if (dirY > 0)
		m_sprite->SetFlip(SDL_FLIP_NONE); 
	else
		m_sprite->SetFlip(SDL_FLIP_VERTICAL);

	Enemy::Update(renderer, dt);
}