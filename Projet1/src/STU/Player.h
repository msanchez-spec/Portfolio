#pragma once
#include "Character.h"

class Player : public Character
{
private:
	bool m_damageBonus;
	bool m_shield;
	bool m_cinematic;

public:
	Player(Collider* collider, float speed, int maxHealth);

	void Shoot() override;

	void SetDamageBonus(bool damageBonus) { m_damageBonus = damageBonus; }
	void SetShield(bool shield) { m_shield = shield; }

	void SetCinematic(bool val) { m_cinematic = val; }
	bool IsCinematic() { return m_cinematic; }

	bool GetDamageBonus() { return m_damageBonus; }
	bool GetShield() { return m_shield; }
	int GetHealth() { return m_health; }

	void Update(SDL_Renderer* renderer, float deltatime) override;
};

