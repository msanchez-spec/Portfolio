#include "FinalBoss.h"
#include "Beam.h"
#include "Projectile.h"
#include "EntityManager.h"
#include "Collider.h"
#include <iostream>

FinalBoss::FinalBoss(Collider* collider, float speed, int maxHealth, int phaseNumber) : Boss(collider, speed, maxHealth, phaseNumber)
{
	m_beamTimer = 0.f;
	m_beamCouldown = BEAM_COULDOWN;
	m_bombTimer = 0.f;
	m_bombCouldown = 1.f;
	m_homingTimer = 0.f;
	m_homingCouldown = 1.f;

	m_phase3 = false;

	m_beam = nullptr;
	m_beam2 = nullptr;
}

void FinalBoss::Shoot()
{
	EntityManager& em = EntityManager::Get();

	if (m_phase2 && m_beamCouldown == BEAM_COULDOWN) {
		m_beamCouldown = BEAM_COULDOWN / 2;
	}

	if (m_health <= m_maxHealth - m_maxHealth / m_phaseNumber && m_phase2 == false) {
		m_homingCouldown =  m_homingCouldown / 2;
	}
	if (m_health <= m_maxHealth / m_phaseNumber && m_phase3 == false) {
		m_bombCouldown /= 2.f;
		m_phase3 = true;
	}

	if (m_homingCouldown <= m_homingTimer) 
	{
		m_homingTimer = 0.f;

		Projectile* proj2 = m_projectile2->Clone();
		proj2->SetPosition(m_collider->GetLeft() + 40, m_collider->GetBottom());
		proj2->SetDirection(0, 1);

		em.AddEnemyProjectiles(proj2);

		proj2 = m_projectile2->Clone();
		proj2->SetPosition(m_collider->GetRight() - 40, m_collider->GetBottom());
		proj2->SetDirection(0, 1);

		em.AddEnemyProjectiles(proj2);
	}

	if (m_phase2 && m_bombCouldown <= m_bombTimer) 
	{
		m_bombTimer = 0.f;

		Projectile* proj3 = m_projectile3->Clone();
		proj3->SetPosition(m_collider->GetLeft() + 20, m_collider->GetBottom());
		proj3->SetDirection(0, 1);

		em.AddEnemyProjectiles(proj3);

		proj3 = m_projectile3->Clone();
		proj3->SetPosition(m_collider->GetRight() - 20, m_collider->GetBottom());
		proj3->SetDirection(0, 1);

		em.AddEnemyProjectiles(proj3);
	}

	if (m_phase3 && m_beamCouldown <= m_beamTimer)
	{
		m_beamTimer = 0.f;


		m_beam = new Beam(m_collider->GetLeft() - 10, m_collider->GetBottom(), 20, 1.5, 10);
		m_beam2 = new Beam(m_collider->GetRight() - 10, m_collider->GetBottom(), 20, 1.5, 10);

	}


	Boss::Shoot();
}

void FinalBoss::Update(SDL_Renderer* renderer, float dt) {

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



	m_homingTimer += dt;

	if (m_phase2)
	{
		m_bombTimer += dt;
	}

}