#pragma once
#include "Obstacle.h"
#include "Circle.h"
#include <array>

class Projectile;

class Enemy : public Obstacle
{
public:
	Enemy(Collider* collider, float speed, int maxHealth);

	void SetSprite(SDL_Renderer* renderer, const char* filePath) override;

	bool IsTouchingTheEdgeX(int windowWidth);
	bool IsTouchingTheEdgeY(int windowHeight);
	
	void Shoot() override;

	void Update(SDL_Renderer* renderer, float deltaTime) override;
};

