#pragma once
#include "Entity.h"

class Projectile : public Entity
{
protected:
	int m_damage;
	bool m_isExplodeOnExplosion;

public:
	Projectile(Collider* collider, float speed, int damage);
	virtual ~Projectile() = default;

	virtual Projectile* Clone() = 0;

	int GetDamage() const { return m_damage; }
	bool IsExplodeOnColliding() { return m_isExplodeOnExplosion; }
};
