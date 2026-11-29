#pragma once
#include "Bonus.h"

class DamageBonus : public Bonus
{

public:
	DamageBonus(Collider* collider, float speed, BonusType type);
};

