#pragma once
#include "Geometry.h"
#include <SDL_ttf.h>
#include <string>

class Text : public Geometry
{
public:
    Text(SDL_Renderer* renderer, const char* fontPath, int fontSize, const std::string& text);
    ~Text();

    void SetText(SDL_Renderer* renderer, const std::string& text);
    void SetColor(SDL_Color color) { m_color = color; }

    void Draw(SDL_Renderer* renderer) override;

private:
    void UpdateTexture(SDL_Renderer* renderer);

private:
    TTF_Font* m_font;
    SDL_Texture* m_texture;

    std::string m_text;
    SDL_Color m_color;
};