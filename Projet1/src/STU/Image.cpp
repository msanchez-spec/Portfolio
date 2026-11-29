#include <iostream>
#include "Image.h"
#include "AssetManager.h"
#include "Camera.h"

Image::Image(SDL_Renderer* r, const char* fp) : Geometry(-1, -1)
{
	m_filePath = fp;

	AssetManager& am = AssetManager::Get();

	TextureData* tData = am.LoadTexture(fp, r);

	if (tData == nullptr)
	{
		std::cout << "Error tData Load" << std::endl;
		exit(0);
	}

	m_texture = tData->texture;
	m_texWidth = tData->width;
	m_texHeight = tData->height;

	m_frameWidth = m_texWidth;
	m_frameHeight = m_texHeight;

	m_width = m_frameWidth;
	m_height = m_frameHeight;

	m_angle = 0.f;
	m_flip = SDL_FLIP_NONE;
	m_rotationCenter = { -1, -1 }; 
}

void Image::SetSpriteSheet(int frameWidth, int frameHeight)
{
	m_frameWidth = frameWidth;
	m_frameHeight = frameHeight;

	m_width = frameWidth;
	m_height = frameHeight;
}

SDL_Rect Image::GetFrame(int x, int y) const
{
	return SDL_Rect{
		x * m_frameWidth,
		y * m_frameHeight,
		m_frameWidth,
		m_frameHeight
	};
}

void Image::Resize(int width, int height)
{
	float scaleX = (float)width / m_frameWidth;
	float scaleY = (float)height / m_frameHeight;
	float scale = std::min(scaleX, scaleY);

	m_width = (int)(m_frameWidth * scale);
	m_height = (int)(m_frameHeight * scale);
}

void Image::SetRotation(float angle)
{
	m_angle = angle;
}

void Image::SetFlip(SDL_RendererFlip flip)
{
	m_flip = flip;
}

void Image::SetRotationCenter(int x, int y)
{
	m_rotationCenter = { x, y };
}

void Image::ResetTransform()
{
	m_angle = 0.f;
	m_flip = SDL_FLIP_NONE;
	m_rotationCenter = { -1, -1 };
}

void Image::SetOpacity(Uint8 opacity)
{
	SDL_SetTextureBlendMode(m_texture, SDL_BLENDMODE_BLEND);
	SDL_SetTextureAlphaMod(m_texture, opacity);
}

Image::~Image()
{
	AssetManager& am = AssetManager::Get();
	am.UnsetTexture(m_filePath);

	m_texture = nullptr;
	m_filePath = nullptr;
}

void Image::Draw(SDL_Renderer* renderer)
{
	Vector2f cam = Camera::Get().GetOffset();

	SDL_Rect dst{ m_x + cam.x, m_y + cam.y, m_width, m_height };

	SDL_Point* center = nullptr;
	SDL_Point autoCenter;

	if (m_rotationCenter.x >= 0)
		center = &m_rotationCenter;
	else
	{
		autoCenter = { m_width / 2, m_height / 2 };
		center = &autoCenter;
	}

	SDL_RenderCopyEx(renderer, m_texture, nullptr, &dst, m_angle, center, m_flip);
}


void Image::Draw(SDL_Renderer* renderer, SDL_Rect src)
{
	Vector2f cam = Camera::Get().GetOffset();

	SDL_Rect dst{ m_x + cam.x, m_y + cam.y, m_width, m_height };

	SDL_Point* center = nullptr;
	SDL_Point autoCenter;

	if (m_rotationCenter.x >= 0)
		center = &m_rotationCenter;
	else
	{
		autoCenter = { m_width / 2, m_height / 2 };
		center = &autoCenter;
	}

	SDL_RenderCopyEx(renderer, m_texture, &src, &dst, m_angle, center, m_flip);
}
