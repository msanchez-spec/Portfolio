#include "Boss.h"
#include "Utilities.h"
#include "Projectile.h"
#include "EntityManager.h"
#include "Image.h"
#include "Player.h"
#include "Collider.h"

Boss::Boss(Collider* collider, float speed, int maxHealth, int phaseNumber) : Enemy(collider, speed, maxHealth)
{
	m_phaseNumber = phaseNumber;
	m_spawnBonusAfterDeath = false;

	m_projectile2 = nullptr;
	m_projectile3 = nullptr;

	m_bordureAffected = false;
}

void Boss::Shoot() {

	if (m_health <= m_maxHealth - m_maxHealth / m_phaseNumber && m_phase2 == false) {
		m_fireCouldown /= 2.f;
		m_phase2 = true;
	}

	if (m_fireTimer < m_fireCouldown)
		return;

	m_fireTimer = 0.f;

	Vector2f playerPos = EntityManager::Get().GetPlayer()->GetCollider()->GetPos();

	Vector2f ref = { 1,0 };

	float x = playerPos.x - m_x;
	float y = playerPos.y - m_y;

	Projectile* proj = m_projectile->Clone();
	proj->SetPosition(m_x, m_y);
	proj->GetSprite()->Resize(32, 32);
	proj->SetDirection(x, y);

	EntityManager& em = EntityManager::Get();
	em.AddEnemyProjectiles(proj);
}
