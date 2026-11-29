#pragma once
#include "Bonus.h"

class HealthBonus : public Bonus
{
public:
	HealthBonus(Collider* collider, float speed, BonusType type);
};

