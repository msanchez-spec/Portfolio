#include "Player.h"
#include "Collider.h"
#include "Projectile.h"
#include "EntityManager.h"
#include "Utilities.h"

#include "Image.h"

#include <iostream>

Player::Player(Collider* collider, float speed, int maxHealth) : Character(collider, speed, maxHealth) 
{
	m_fireCouldown = PLAYER_FIRERATE;
	m_isDestroyed = false;

	m_damageBonus = false;
	m_shield = false;

	m_spawnBonusAfterDeath = false;
	m_cinematic = true;
}

void Player::Update(SDL_Renderer* renderer, float deltaTime)
{
	if(m_cinematic == false)
	{
		if (GetCollider()->GetLeft() <= 50)
			SetPosition(60, m_y);

		if (GetCollider()->GetRight() > WIDTH - 50)
			SetPosition(WIDTH - 60, m_y);

		if (GetCollider()->GetTop() <= 50 + HEIGHT / 2)
			SetPosition(m_x, 75 + HEIGHT / 2);

		if (GetCollider()->GetBottom() > HEIGHT - 50)
			SetPosition(m_x, HEIGHT - 75);
	}

	if (m_health <= m_maxHealth * 0.25)
	{
		SetCurrentFrame(3, 0);
	}
	else if (m_health <= m_maxHealth * 0.50)
	{
		SetCurrentFrame(2, 0);
	}
	else if (m_health <= m_maxHealth * 0.75)
	{
		SetCurrentFrame(1, 0);
	}
	else
	{
		SetCurrentFrame(0, 0);
	}

	Character::Update(renderer, deltaTime);
}

void Player::Shoot()
{
	if (m_fireTimer < m_fireCouldown)
		return;

	m_fireTimer = 0.f;

	Projectile* proj = m_projectile->Clone();
	proj->SetDirection(0, -1);
	proj->SetPosition(m_x, m_y);

	EntityManager& em = EntityManager::Get();
	em.AddPlayerProjectiles(proj);
}