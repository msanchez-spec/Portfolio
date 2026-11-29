#include "BombBoss.h"
#include "Projectile.h"
#include "EntityManager.h"
#include "Collider.h"
#include <iostream>

BombBoss::BombBoss(Collider* collider, float speed, int maxHealth, int phaseNumber = 2) : Boss(collider, speed, maxHealth, phaseNumber)
{
	m_bombTimer = 0.f;
	m_bombCouldown = 1.f;
}

void BombBoss::Shoot()
{
	if (m_health <= m_maxHealth / 2 && m_phase2 == false) {
		m_bombCouldown /= 2;
	}

	if (m_bombCouldown <= m_bombTimer)
	{
		m_bombTimer = 0.f;

		Projectile* proj2 = m_projectile2->Clone();
		proj2->SetPosition(m_collider->GetLeft() + 80, m_collider->GetBottom());
		proj2->SetDirection(0, 1);

		EntityManager& em = EntityManager::Get();
		em.AddEnemyProjectiles(proj2);

		proj2 = m_projectile2->Clone();
		proj2->SetPosition(m_collider->GetRight() - 80, m_collider->GetBottom());
		proj2->SetDirection(0, 1);

		em.AddEnemyProjectiles(proj2);
	}

	Boss::Shoot();
}

void BombBoss::Update(SDL_Renderer* renderer, float dt) {

	Enemy::Update(renderer, dt);

	m_bombTimer += dt;
}