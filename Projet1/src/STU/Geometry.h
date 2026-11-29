#pragma once
#include <SDL.h>
#include "Maths.h"

class Geometry
{
protected:
	float m_x;
	float m_y;
	int m_width;
	int m_height;

public:
	Geometry(int w, int h) : m_width(w), m_height(h) {}
	~Geometry() {}

	virtual void Draw(SDL_Renderer* renderer) = 0;
	void SetPosition(float x, float y, float anchorX, float anchorY);
	void Move(float x, float y);
	Vector2f GetPosition(float anchorX = 0.5f , float anchorY = 0.5f);
};

