#pragma once
#include "SDL.h"

enum class BonusType;
class AnimatedImage;

class BonusManager
{
private:
	bool m_damageBonus;
	bool m_shieldBonus;

	float m_damageBonusTimer;
	float m_damageBonusCouldown;

	float m_shieldTimer;
	float m_shieldCouldown;

	AnimatedImage* m_shieldAnim;
	AnimatedImage* m_damageBonusAnim;

public:

	BonusManager();
	~BonusManager();

	void Reset();

	static BonusManager& Get();

	void SetBonus(BonusType type);

	void Update(SDL_Renderer* renderer, float dt);
};

