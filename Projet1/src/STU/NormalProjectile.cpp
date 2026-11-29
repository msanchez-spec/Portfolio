#include "NormalProjectile.h"
#include "Collider.h"
#include "Image.h"

NormalProjectile::NormalProjectile(Collider* collider, float speed, int damage)
	: Projectile(collider, speed, damage)
{}

Projectile* NormalProjectile::Clone()
{
	NormalProjectile* p = new NormalProjectile(m_collider->Clone(), m_speed, m_damage);

	p->SetSprite(nullptr, m_sprite->GetFilePath());
	p->GetSprite()->Resize(32, 32);

	return p;
}
