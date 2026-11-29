#pragma once
#include "Entity.h"

enum class BonusType {
	HEAL,
	DAMAGE,
	SHIELD
};

class Bonus : public Entity
{
protected:
	BonusType m_bonusType;

public:
	Bonus(Collider* collider, float speed, BonusType type);

	BonusType GetBonusType() { return m_bonusType; }
};

