#pragma once
#include "Entity.h"
#include "AnimatedImage.h"
#include "Collider.h"

enum class BeamState
{
    WARNING,
    FIRING,
    FINISHED
};

class Beam : public Entity
{
public:
    Beam(int x, int y, int damage, float warningDuration = 1.5f, float beamDuration = 2.5f);
    ~Beam();

    void Update(SDL_Renderer* renderer, float dt) override;

    bool IsFinished() const { return m_state == BeamState::FINISHED; }

    int GetDamage() { return m_damage; }

private:
    void StartBeam();

    int m_damage;

    BeamState m_state;
    float m_timer;

    AnimatedImage* m_warningEffect;
    AnimatedImage* m_beam;

    Collider* m_collider;

    float m_warningDuration; 
    float m_beamDuration;  

    int m_tileCount;
};
