#pragma once
#include "Geometry.h"

#define DEFAULT_PRECISION 30

class Circle : public Geometry
{
private:
	int m_precision;
public:
	Circle(int r, int p = DEFAULT_PRECISION) : 
		Geometry(r*2, r*2), 
		m_precision(p) {}

	void Draw(SDL_Renderer* renderer) override;

	int GetRadius() const { return m_width / 2; }

	bool isColliding(Circle target);
};

