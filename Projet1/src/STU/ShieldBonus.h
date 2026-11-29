#pragma once
#include "Bonus.h"

class ShieldBonus : public Bonus
{
public:
	ShieldBonus(Collider* collider, float speed, BonusType type);
};

