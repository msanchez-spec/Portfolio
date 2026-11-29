#include <iostream>
#include "Circle.h"

void Circle::Draw(SDL_Renderer* renderer)
{
	float step = (2 * M_PI) / m_precision;

	int radius = GetRadius();
	Vector2f center = GetPosition();

	int x1 = center.x + radius * cos(0);
	int y1 = center.y + radius * sin(0);

	for (int i = 0; i < m_precision; i++)
	{
		float nextAngle = (i + 1) * step;

		int x2 = center.x + radius * cos(nextAngle);
		int y2 = center.y + radius * sin(nextAngle);

		SDL_RenderDrawLine(renderer, x1, y1, x2, y2);

		x1 = x2;
		y1 = y2;
	}
}

bool Circle::isColliding(Circle target) {
	Vector2f pos1 = GetPosition(0.5, 0.5);
	Vector2f pos2 = target.GetPosition(0.5, 0.5);

	int dist = Maths::GetDistance(pos1.x, pos1.y, pos2.x, pos2.y);
	int totalRadius = GetRadius() + target.GetRadius();
	if (dist < totalRadius) {
		return true;
	}
	return false;
}