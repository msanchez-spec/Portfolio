#include "Enemy.h"
#include "Collider.h"
#include "Projectile.h"
#include "EntityManager.h"
#include "Utilities.h"
#include "Image.h"
#include <iostream>

Enemy::Enemy(Collider* collider, float speed, int maxHealth)  : Obstacle(collider, speed, maxHealth) 
{
	m_fireCouldown = ENEMY_FIRERATE;
}

void Enemy::SetSprite(SDL_Renderer* renderer, const char* filePath)
{
	Entity::SetSprite(renderer, filePath);
	m_sprite->SetRotation(180.f);
}

bool Enemy::IsTouchingTheEdgeX(int windowWidth) {
	if (GetCollider()->GetRight() >= windowWidth - 50 && GetDirection().x > 0)
		return true;

	else if (GetCollider()->GetLeft() <= 50 && GetDirection().x < 0)
		return true;

	return false;
}

bool Enemy::IsTouchingTheEdgeY(int windowHeight) {
	if (GetCollider()->GetBottom() >= windowHeight - 50 && GetDirection().y > 0)
		return true;

	else if (GetCollider()->GetTop() <= 50 && GetDirection().y < 0)
		return true;

	return false;
}

void Enemy::Shoot()
{
	if (m_fireTimer < m_fireCouldown)
		return;

	m_fireTimer = 0.f;

	Projectile* proj = m_projectile->Clone();
	proj->SetDirection(0, 1);
	proj->SetPosition(m_x, m_y);

	EntityManager& em = EntityManager::Get();
	em.AddEnemyProjectiles(proj);
}

void Enemy::Update(SDL_Renderer* renderer, float deltaTime)
{
	Shoot();

	Character::Update(renderer, deltaTime);
}


