#include "Entity.h"
#include "Collider.h"
#include "Image.h"
#include "Utilities.h"
#include <cmath>
#include <iostream>

Entity::Entity(Collider* collider, float speed)
{
	m_collider = collider;
	m_speed = speed;
	m_x = 0;
	m_y = 0;
	m_direction = { 0.f, 0.f };

	m_isDestroyed = false;
	m_bordureAffected = true;

	m_sprite = nullptr;

	m_frameX = 0;
	m_frameY = 0;
}

Entity::~Entity()
{
	delete m_collider;
	delete m_sprite;
}

void Entity::SetPosition(float x, float y)
{
	m_x = x;
	m_y = y;

	m_sprite->SetPosition(x, y, 0.5f, 0.5f);

	m_collider->SetPosition(x, y);
}

void Entity::Move(float dx, float dy)
{
	SetPosition(m_x + dx, m_y + dy);
}

void Entity::Draw(SDL_Renderer* renderer, bool debug)
{
	if (!m_sprite)
		return;

	SDL_Rect src = m_sprite->GetFrame(m_frameX, m_frameY);
	m_sprite->Draw(renderer, src);

	if (debug && m_collider)
	{
		SDL_SetRenderDrawColor(renderer, 0, 255, 0, 255);
		m_collider->Draw(renderer);
	}
}

void Entity::SetDirection(float x, float y)
{
    m_direction.x = x;
    m_direction.y = y;

    float length = std::sqrt(x * x + y * y);

    if (length > 0.0001f)
    {
        m_direction.x /= length;
        m_direction.y /= length;
    }
    else
    {
        m_direction = { 0, 0 };
    }
}

void Entity::SetSprite(SDL_Renderer* renderer, const char* filePath)
{
	if(m_sprite)
		delete m_sprite;

	m_sprite = new Image(renderer, filePath);
}

bool Entity::IsOutOfScreen(int windowWidth, int windowHeight)
{
	float left = m_collider->GetLeft();
	float right = m_collider->GetRight();
	float top = m_collider->GetTop();
	float bottom = m_collider->GetBottom();

	if (right < 0 || left > windowWidth ||
		bottom < 0 || top > windowHeight)
		return true;

	return false;
}

void Entity::Update(SDL_Renderer* renderer, float dt)
{
    float dx = m_direction.x * m_speed * dt;
    float dy = m_direction.y * m_speed * dt;

    Move(dx, dy);

	if (IsOutOfScreen(WIDTH, HEIGHT) && m_bordureAffected)
		Destroy();
}

void Entity::Destroy()
{
	m_isDestroyed = true;
}
