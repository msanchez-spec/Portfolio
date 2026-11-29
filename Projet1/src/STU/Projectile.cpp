#include "Projectile.h"
#include "Image.h"
#include "Collider.h"

Projectile::Projectile(Collider* collider, float speed, int damage) : Entity(collider, speed)
{
	m_damage = damage;
	m_isExplodeOnExplosion = false;
}


