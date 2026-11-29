#include "Beam.h"
#include "RectCollider.h"
#include "Utilities.h"

#include "GameManager.h"
#include "EntityManager.h"
#include "Player.h"
#include <iostream>

Beam::Beam(int x, int y, int damage, float warningDuration, float beamDuration) : Entity(nullptr, 0)
{
    m_x = x;
    m_y = y;

    m_damage = damage;

    m_state = BeamState::WARNING;
    m_timer = 0.f;

    m_warningDuration = warningDuration;
    m_beamDuration = beamDuration;

    SDL_Renderer* renderer = GameManager::Get().GetRenderer();

    m_warningEffect = new AnimatedImage(renderer, "../../Assets/VFX/BeamWarning.png", 32, 32);
    m_warningEffect->Resize(80, 80);
    m_warningEffect->SetPosition(m_x, m_y, 0.5f, 0.f);

    m_beam = new AnimatedImage(renderer, "../../Assets/VFX/Beam.png", 32, 32);
    m_beam->Resize(150, 150);
    m_beam->SetPosition(m_x, m_y, 0.5f, 0.f);

    m_collider = new RectCollider(32, HEIGHT - m_y);
    m_collider->SetActive(false);
    m_collider->SetOffset(0, (HEIGHT - m_y) / 2);
    m_collider->SetPosition(m_x, m_y);

    m_tileCount = ((HEIGHT - m_y) / 32) + 1;
}

Beam::~Beam()
{
    delete m_warningEffect;
    delete m_beam;
    delete m_collider;
}

void Beam::StartBeam()
{
    m_state = BeamState::FIRING;
    m_timer = 0.f;

    m_collider->SetActive(true);
}

void Beam::Update(SDL_Renderer* renderer, float dt)
{
    m_timer += dt;

    switch (m_state)
    {
    case BeamState::WARNING:
        m_warningEffect->Update(dt);

        if (m_timer >= m_warningDuration)
        {
            StartBeam();
        }

        m_warningEffect->Draw(renderer);
        break;

    case BeamState::FIRING:
        m_beam->Update(dt);

        if (m_timer >= m_beamDuration)
        {
            m_state = BeamState::FINISHED;
            m_collider->SetActive(false);
        }

        for (int i = 0; i < m_tileCount; i++)
        {
            float tileY = m_y + i * 32;
            m_beam->SetPosition(m_x, tileY, 0.5f, 0.f);
            m_beam->Draw(renderer);
        }

        break;

    case BeamState::FINISHED:
        break;
    }

    Player* p = EntityManager::Get().GetPlayer();
    if (m_collider->IsColliding(p->GetCollider()))
        p->TakeDamage(m_damage);
}

