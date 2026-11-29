#pragma once
#include "Maths.h"
#include <SDL.h>
#include <string>

class AnimatedImage;
class Collider;
class Image;

class Entity
{
protected:
	float m_x;
	float m_y;
	float m_speed;
	Image* m_sprite;
	Collider* m_collider;
	Vector2f m_direction;

	bool m_isDestroyed;
	bool m_bordureAffected;

	int m_frameX;
	int m_frameY;

public:
	Entity(Collider* collider, float speed);
	virtual ~Entity();

	virtual void Move(float x, float y);
	virtual void SetPosition(float x, float y);
	virtual void Draw(SDL_Renderer* renderer, bool debug);

	bool IsOutOfScreen(int windowWidth, int windowHeight);

	virtual void Update(SDL_Renderer* renderer, float deltaTime);

	virtual void SetDirection(float x, float y);
	virtual void SetSprite(SDL_Renderer* renderer, const char* filePath);
	virtual void SetCurrentFrame(int frameX, int frameY) { m_frameX = frameX; m_frameY = frameY; }

	virtual void Destroy();

	virtual float GetSpeed() { return m_speed; }
	virtual Image* GetSprite() const { return m_sprite; }
	virtual Collider* GetCollider() { return m_collider; }
	virtual Vector2f GetDirection() { return m_direction; }

	virtual bool IsDestroyed() { return m_isDestroyed; }
};

