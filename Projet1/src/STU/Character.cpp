#include "Character.h"
#include "Projectile.h"
#include "EntityManager.h"
#include "Bonus.h"
#include "CircleCollider.h"

Character::Character(Collider* collider, float speed, int maxHealth) : Entity(collider, speed)
{
	m_health = maxHealth;
	m_maxHealth = maxHealth;

	m_projectile = nullptr;

	m_fireTimer = 0.f;
	m_fireCouldown = 0.f;

	m_spawnBonusAfterDeath = true;
}

void Character::Heal(int healPoint)
{
	m_health += healPoint;

	if (m_health > m_maxHealth)
		m_health = m_maxHealth;
}

void Character::TakeDamage(int damage)
{
	m_health -= damage;
}

bool Character::IsAlive()
{
	if (m_health <= 0)
		return false;

	return true;
}

void Character::Update(SDL_Renderer* renderer, float deltaTime)
{
	if (m_fireTimer < m_fireCouldown)
		m_fireTimer += deltaTime;

	if (IsAlive() == false)
	{
		if (Maths::GenerateRandomNumber(1, 4) > 1 && m_spawnBonusAfterDeath)
		{
			EntityManager::Get().CreateBonus(m_x, m_y);
		}
		Destroy();
	}

	Entity::Update(renderer, deltaTime);
}
