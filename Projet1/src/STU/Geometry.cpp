#include "Geometry.h"

void Geometry::SetPosition(float x, float y, float anchorX, float anchorY)
{
	m_x = x - m_width * anchorX;
	m_y = y - m_height * anchorY;
}

void Geometry::Move(float x, float y)
{
	m_x += x;
	m_y += y;
}

Vector2f Geometry::GetPosition(float anchorX, float anchorY)
{
	Vector2f pos;
	pos.x = m_x + m_width * anchorX;
	pos.y = m_y + m_height * anchorY;
	return pos;
}