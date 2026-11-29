#pragma once
#include "Character.h"

class Obstacle : public Character
{
public:
	Obstacle(Collider* collider, float speed, int maxHealth);

	virtual void SetRandomDirection(float minAngle, float maxAngle);
};

