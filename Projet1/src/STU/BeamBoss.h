#pragma once
#include "Boss.h"

#define BEAM_COULDOWN 10.f

class Beam;

class BeamBoss : public Boss
{
private:
	float m_beamTimer;
	float m_beamCouldown;

	Beam* m_beam;
	Beam* m_beam2;

public:
	BeamBoss(Collider* collider, float speed, int maxHealth, int phaseNumber);

	void Shoot() override;


	void Update(SDL_Renderer* renderer, float dt) override;
};

