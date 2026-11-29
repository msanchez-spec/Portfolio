#pragma once
#include "Image.h"

class Button : public Image
{
public :
	Button(SDL_Renderer* r, const char* fp);

	bool IsReleased();
	bool IsHovered();
	bool IsClicked();

	void Draw(SDL_Renderer* renderer) override;

	void SetClickable(bool value) { m_isClickable = value; }

private:
	bool m_isClickable;
};

