#include "HomingBoss.h"
#include "Projectile.h"
#include "EntityManager.h"
#include "Collider.h"
#include <iostream>

HomingBoss::HomingBoss(Collider* collider, float speed, int maxHealth, int phaseNumber = 2) : Boss(collider, speed, maxHealth, phaseNumber)
{
	m_homingTimer = 0.f;
	m_homingCouldown = 1.f;
}

void HomingBoss::Shoot() 
{
	if (m_health <= m_maxHealth / 2 && m_phase2 == false) {
		m_homingCouldown /= 2;
	}

	if (m_homingCouldown <= m_homingTimer)
	{
		m_homingTimer = 0.f;

		Projectile* proj2 = m_projectile2->Clone();
		proj2->SetPosition(m_collider->GetLeft(), m_y);

		EntityManager& em = EntityManager::Get();
		em.AddEnemyProjectiles(proj2);

		proj2 = m_projectile2->Clone();
		proj2->SetPosition(m_collider->GetRight(), m_y);

		em.AddEnemyProjectiles(proj2);
	}

	Boss::Shoot();
}

void HomingBoss::Update(SDL_Renderer* renderer, float dt) {

	Enemy::Update(renderer, dt);

	m_homingTimer += dt;
}