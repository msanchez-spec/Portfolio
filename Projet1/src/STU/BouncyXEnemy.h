#pragma once
#include "Enemy.h"

class BouncyXEnemy : public Enemy
{
private:
	int dirX = 1;
public:
	BouncyXEnemy(Collider* collider, float speed, int maxHealth);

	void Shoot() override;

	void Update(SDL_Renderer* renderer, float dt) override;
};

