#pragma once

#include "Enemy.h"

class BouncyYEnemy : public Enemy
{
private:
	int dirY = 1;
public:
	BouncyYEnemy(Collider* collider, float speed, int maxHealth);

	void Shoot() override;

	void Update(SDL_Renderer* renderer, float dt) override;
};
