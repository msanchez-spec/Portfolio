#include "BonusManager.h"
#include "GameManager.h"
#include "EntityManager.h"
#include "Player.h"
#include "Collider.h"
#include "Bonus.h"
#include "AnimatedImage.h"

#include <iostream>

BonusManager::BonusManager() {
	
	m_damageBonus = false;
	m_shieldBonus = false;
	m_damageBonusTimer = 0.f;
	m_shieldTimer = 0.f;
	m_damageBonusCouldown = 10.f;
	m_shieldCouldown = 5.f;

	m_shieldAnim = new AnimatedImage(GameManager::Get().GetRenderer(), "../../Assets/Player/Shield1.png", 64, 64);
	m_shieldAnim->Resize(120, 120);
	m_damageBonusAnim = new AnimatedImage(GameManager::Get().GetRenderer(), "../../Assets/Player/BonusDamageEffect.png", 64, 64);
	m_damageBonusAnim->Resize(150, 150);
}

BonusManager::~BonusManager()
{
	delete m_shieldAnim;
	delete m_damageBonusAnim;
}

void BonusManager::Reset()
{
	m_damageBonus = false;
	m_shieldBonus = false;
	m_damageBonusTimer = 0.f;
	m_shieldTimer = 0.f;
}

BonusManager& BonusManager::Get() 
{
	static BonusManager Instance;
	return Instance;
}

void BonusManager::SetBonus(BonusType type) {

	Player* p = EntityManager::Get().GetPlayer();

	if (type == BonusType::DAMAGE)
	{
		m_damageBonusTimer = 0.f;
		m_damageBonus = true;
		p->SetDamageBonus(true);
		std::cout << p->GetDamageBonus() << std::endl;
	}
	if (type == BonusType::HEAL)
	{
		p->Heal(150);
		std::cout << p->GetHealth() << std::endl;
	}
	if (type == BonusType::SHIELD)
	{
		m_shieldTimer = 0.f;
		m_shieldBonus = true;
		p->SetShield(true);
		std::cout << p->GetShield() << std::endl;
	}
}

void BonusManager::Update(SDL_Renderer* renderer, float dt)
{
	Player* p = EntityManager::Get().GetPlayer();

	if (m_damageBonus && m_damageBonusTimer >= m_damageBonusCouldown)
	{
		m_damageBonus = false;
		p->SetDamageBonus(false);
	}
	else if (m_damageBonus && m_damageBonusTimer < m_damageBonusCouldown)
	{
		m_damageBonusAnim->SetPosition(p->GetCollider()->GetPos().x, p->GetCollider()->GetPos().y, 0.5, 0.5);
		m_damageBonusAnim->Update(dt);
		m_damageBonusAnim->Draw(renderer);
		m_damageBonusTimer += dt;
	}

	if (m_shieldBonus && m_shieldTimer >= m_shieldCouldown) 
	{
		m_shieldBonus = false;
		p->SetShield(false);
	}
	else if (m_shieldBonus && m_shieldTimer < m_shieldCouldown)
	{
		m_shieldAnim->SetPosition(p->GetCollider()->GetPos().x, p->GetCollider()->GetPos().y, 0.5, 0.5);
		m_shieldAnim->Update(dt);
		m_shieldAnim->Draw(renderer);
		m_shieldTimer += dt;
	}

}