#pragma once
#include "Projectile.h"

class NormalProjectile : public Projectile
{
public:
	NormalProjectile(Collider* collider, float speed, int damage);

	Projectile* Clone() override;
};