#pragma once
#include "Entity.h"

class Projectile;

class Character : public Entity
{
protected:
	int m_health;
	int m_maxHealth;

	Projectile* m_projectile;

	float m_fireTimer;
	float m_fireCouldown;

	bool m_spawnBonusAfterDeath;

public:
	Character(Collider* collider, float speed, int maxHealth);

	virtual void Heal(int healPoint);
	virtual void TakeDamage(int damage);
	virtual bool IsAlive();

	virtual void Shoot() {}

	virtual void SetProjectile(Projectile* projectile) { m_projectile = projectile; }
	virtual Projectile* GetProjectile() { return m_projectile; }

	void Update(SDL_Renderer* renderer, float deltaTime) override;
};

