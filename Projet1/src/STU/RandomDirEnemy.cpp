#include "RandomDirEnemy.h"
#include "Utilities.h"
#include "Projectile.h"
#include "Image.h"
#include "EntityManager.h"
#include <iostream>

RandomDirEnemy::RandomDirEnemy(Collider* collider, float speed, int maxHealth) : Enemy(collider, speed, maxHealth) 
{
	m_angle = 0;
}

void RandomDirEnemy::Shoot() {
	if (m_fireTimer < m_fireCouldown)
		return;

	m_fireTimer = 0.f;

	Projectile* proj = m_projectile->Clone();
	proj->SetPosition(m_x, m_y);
	proj->GetSprite()->Resize(32, 32);

	if (m_y > CENTER_Y) {

		proj->SetDirection(0, -1);

	}
	else {
		proj->SetDirection(0, 1);
	}
	EntityManager& em = EntityManager::Get();
	em.AddEnemyProjectiles(proj);
}


void RandomDirEnemy::Update(SDL_Renderer* renderer, float dt) {

	if(DEBUG)
		SDL_RenderDrawLine(renderer, 0, 300, 800, 300);
	
	if (m_moveTimer < m_moveCooldown) {
		m_moveTimer += dt;
	}
	if (m_moveCooldown <= m_moveTimer) {

		m_moveTimer = 0.f;

		SetRandomDirection(m_angle - 15, m_angle + 15);

		int w;
		int h;

		SDL_GetRendererOutputSize(renderer, &w, &h);
		
		if (IsTouchingTheEdgeX(w)) {

			SetDirection(m_direction.x * -1, m_direction.y);
		}

		if (IsTouchingTheEdgeY(h - 500))
		{
			SetDirection(m_direction.x, m_direction.y * -1);
		}
	}

	Enemy::Update(renderer, dt);
}


void RandomDirEnemy::SetDirection(float x, float y)
{
	Entity::SetDirection(x, y);

	Vector2f ref = { 1,0 };

	float a = (ref.x * m_direction.y) - (ref.y * m_direction.x);
	float b = (ref.x * m_direction.x) + (ref.y * m_direction.y);

	m_angle = atan2(a, b) * 180.f / M_PI;
}