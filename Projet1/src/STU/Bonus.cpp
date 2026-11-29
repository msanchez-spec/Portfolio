#include "Bonus.h"
#include "Collider.h"


Bonus::Bonus(Collider* collider, float speed, BonusType type) : Entity( collider, speed) 
{
	m_bonusType = type;
}
