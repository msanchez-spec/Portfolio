#pragma once
#include "Enemy.h"



class Boss : public Enemy {
protected:
	bool m_phase2 = false;
	int m_phaseNumber;
	Projectile* m_projectile2;
	Projectile* m_projectile3;

public:
	Boss(Collider* collider, float speed, int maxHealth, int phaseNumber);

	void Shoot() override;

	void SetProjectile2(Projectile* projectile2) { m_projectile2 = projectile2; }
	void SetProjectile3(Projectile* projectile3) { m_projectile3 = projectile3; }
};