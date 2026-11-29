#pragma once
#include "Projectile.h"
#include <SDL.h>

class Entity;

class HomingProjectile : public Projectile
{
private:
	Entity* m_target;
	float m_homingTime;
	float m_timer;

public:
	HomingProjectile(Collider* collider, float speed, int damage, Entity* target);

	void Update(SDL_Renderer* renderer, float dt) override;
	Projectile* Clone() override;
};