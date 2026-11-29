#pragma once
#include "Boss.h"

class HomingBoss : public Boss
{
private:
	float m_homingTimer;
	float m_homingCouldown;

public:
	HomingBoss(Collider* collider, float speed, int maxHealth, int phaseNumber);

	void Shoot() override;
	

	void Update(SDL_Renderer* renderer, float dt) override;
};

