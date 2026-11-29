#include "Rectangle.h"

void Rectangle::Draw(SDL_Renderer* renderer)
{
	SDL_Rect rect = { m_x, m_y, m_width, m_height };
	SDL_RenderDrawRect(renderer, &rect);
}