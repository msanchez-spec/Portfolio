#pragma once
#include "Enemy.h"
class RandomDirEnemy : public Enemy
{
private:
	int dirX = 1;
	float m_angle;
	float m_moveTimer = 0.f;
	float m_moveCooldown = 0.2f;
public:
	RandomDirEnemy(Collider* collider, float speed, int maxHealth);

	void Shoot() override;

	void Update(SDL_Renderer* renderer, float dt) override;
	void SetDirection(float x, float y) override;

	void ReverseDirection() { SetDirection(m_direction.x * -1, m_direction.y * -1); }
};

