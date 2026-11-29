#include "Obstacle.h"
#include <iostream>

Obstacle::Obstacle(Collider* collider, float speed, int maxHealth) : Character(collider, speed, maxHealth) 
{}

void Obstacle::SetRandomDirection(float minAngle, float maxAngle)
{
	float angleDeg = Maths::GenerateRandomNumber(minAngle, maxAngle);
	float angleRad = angleDeg * M_PI / 180.0f;

	float dx = std::cos(angleRad);
	float dy = std::sin(angleRad);

	SetDirection(dx, dy);
}

