#pragma once
#include "Projectile.h"
#include <SDL.h>

class BombProjectile : public Projectile
{
private:
	float m_timer;
	float m_explodeTime;

public:
	BombProjectile(Collider* collider, float speed, int damage);

	void Update(SDL_Renderer* renderer, float dt) override;
	Projectile* Clone() override;

private:
	void Explode();
};
