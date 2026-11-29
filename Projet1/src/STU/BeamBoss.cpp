#include "BeamBoss.h"
#include "Beam.h"
#include "Projectile.h"
#include "EntityManager.h"
#include "Collider.h"
#include <iostream>

BeamBoss::BeamBoss(Collider* collider, float speed, int maxHealth, int phaseNumber = 2) : Boss(collider, speed, maxHealth, phaseNumber)
{
	m_beamTimer = 0.f;
	m_beamCouldown = BEAM_COULDOWN;

	m_beam = nullptr;
	m_beam2 = nullptr;
}

void BeamBoss::Shoot()
{
	if (m_phase2 && m_beamCouldown == BEAM_COULDOWN) {
		m_beamCouldown = BEAM_COULDOWN / 2;
	}

	if (m_beamCouldown <= m_beamTimer)
	{
		m_beamTimer = 0.f;

		
		m_beam = new Beam(m_collider->GetLeft() + 25, m_collider->GetBottom() - 25, 20);
		m_beam2 = new Beam(m_collider->GetRight() - 25, m_collider->GetBottom() - 25, 20);

	}

	Boss::Shoot();
}

void BeamBoss::Update(SDL_Renderer* renderer, float dt) {

	Enemy::Update(renderer, dt);

	if (m_beam != nullptr && m_beam2 != nullptr) {
		m_beam->Update(renderer, dt);
		m_beam2->Update(renderer, dt);

		if (m_beam->IsFinished() && m_beam2->IsFinished()) {
			delete m_beam;
			m_beam = nullptr;

			delete m_beam2;
			m_beam = nullptr;
		}
	}

	else
	{
		m_beamTimer += dt;
	}
	
}