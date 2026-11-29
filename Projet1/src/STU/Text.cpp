#include "Text.h"
#include "Utilities.h"
#include <iostream>

Text::Text(SDL_Renderer* renderer, const char* fontPath, int fontSize, const std::string& text) : Geometry(-1, -1)
{
    m_font = TTF_OpenFont(fontPath, fontSize);
    if (!m_font)
    {
        std::cout << "Erreur TTF_OpenFont: " << TTF_GetError() << std::endl;
        exit(1);
    }

    m_texture = nullptr;
    m_color = { 255, 255, 255, 255 };
    m_text = text;

    UpdateTexture(renderer);
}

Text::~Text()
{
    if (m_texture)
        SDL_DestroyTexture(m_texture);

    if (m_font)
        TTF_CloseFont(m_font);
}

void Text::SetText(SDL_Renderer* renderer, const std::string& text)
{
    m_text = text;
    UpdateTexture(renderer);
}

void Text::UpdateTexture(SDL_Renderer* renderer)
{
    if (m_texture)
    {
        SDL_DestroyTexture(m_texture);
        m_texture = nullptr;
    }

    int wrapLength = (int)(WIDTH * 0.9);

    SDL_Surface* surface = TTF_RenderUTF8_Blended_Wrapped(m_font, m_text.c_str(), m_color, wrapLength);

    if (!surface)
        return;

    m_texture = SDL_CreateTextureFromSurface(renderer, surface);

    m_width = surface->w;
    m_height = surface->h;

    SDL_FreeSurface(surface);
}

void Text::Draw(SDL_Renderer* renderer)
{
    if (!m_texture)
        return;

    SDL_Rect dst{(int)m_x, (int)m_y, m_width, m_height};

    SDL_RenderCopy(renderer, m_texture, nullptr, &dst);
}
