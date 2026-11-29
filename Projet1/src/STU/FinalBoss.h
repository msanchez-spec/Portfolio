#pragma once
#include "Boss.h"

#define BEAM_COULDOWN 10.f

class Beam;

class FinalBoss : public Boss
{
private:
	bool m_phase3;

	float m_beamTimer;
	float m_beamCouldown;

	float m_bombTimer;
	float m_bombCouldown;

	float m_homingTimer;
	float m_homingCouldown;


	Beam* m_beam;
	Beam* m_beam2;

public:
	FinalBoss(Collider* collider, float speed, int maxHealth, int phaseNumber);

	void Shoot() override;

	void Update(SDL_Renderer* renderer, float dt) override;
};


