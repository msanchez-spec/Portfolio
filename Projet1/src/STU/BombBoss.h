#pragma once
#include "Boss.h"

class BombBoss : public Boss
{
private:
	float m_bombTimer;
	float m_bombCouldown;

public:
	BombBoss(Collider* collider, float speed, int maxHealth, int phaseNumber);

	void Shoot() override;


	void Update(SDL_Renderer* renderer, float dt) override;
};

