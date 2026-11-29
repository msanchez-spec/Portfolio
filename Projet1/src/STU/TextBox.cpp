#include "TextBox.h"
#include "GameManager.h"
#include "InputManager.h"
#include <iostream>

TextBox::TextBox(SDL_Renderer* renderer, const char* backgroundPath, const char* fontPath, int fontSize) : Image(renderer, backgroundPath)
{
    m_font = TTF_OpenFont(fontPath, fontSize);
    if (!m_font)
    {
        std::cout << "Erreur TTF_OpenFont: " << TTF_GetError() << std::endl;
        exit(1);
    }

    m_textTexture = nullptr;
    m_textColor = { 255, 255, 255, 255 };

    m_timer = 0.f;
    m_charsPerSecond = 30.f;

    m_textWidth = 0;
    m_textHeight = 0;

    m_endTimer = 0.f;
    m_endDelay = 1.5f;

    SDL_Color skipColor{ 180, 180, 180, 255 };

    SDL_Surface* skipSurface = TTF_RenderUTF8_Blended(m_font, "Press SPACE to skip", skipColor);

    if (skipSurface)
    {
        m_skipTexture = SDL_CreateTextureFromSurface(renderer, skipSurface);
        m_skipWidth = skipSurface->w;
        m_skipHeight = skipSurface->h;
        SDL_FreeSurface(skipSurface);
    }
}

TextBox::~TextBox()
{
    if (m_textTexture)
        SDL_DestroyTexture(m_textTexture);

    if (m_skipTexture)
        SDL_DestroyTexture(m_skipTexture);

    TTF_CloseFont(m_font);
}

void TextBox::SetText(const std::string& text)
{
    m_fullText = text;
    m_displayedText.clear();
    m_timer = 0.f;
    m_endTimer = 0.f;

    if (m_textTexture)
    {
        SDL_DestroyTexture(m_textTexture);
        m_textTexture = nullptr;
    }
}

void TextBox::Update(SDL_Renderer* renderer, float dt)
{
    if (IsReadyToClose())
        return;

    InputManager& im = InputManager::Get();

    if (!IsFinished() && im.IsKeyDown(SDLK_SPACE))
    {
        Skip(renderer);
    }

    Image::Draw(renderer);

    if (IsFinished() == false)
    {
        m_timer += dt;

        int targetCharCount = (int)(m_timer * m_charsPerSecond);
        targetCharCount = std::min(targetCharCount, (int)m_fullText.size());

        if ((int)m_displayedText.size() != targetCharCount)
        {
            m_displayedText = m_fullText.substr(0, targetCharCount);
            UpdateTextTexture(renderer);
        }

        SDL_Rect skipDst{m_x + m_width - m_skipWidth - (m_width * 0.09), m_y + m_height - m_skipHeight - (m_height * 0.14), m_skipWidth, m_skipHeight};
        SDL_RenderCopy(renderer, m_skipTexture, nullptr, &skipDst);
    }
    else
    {
        m_endTimer += dt;
    }

    if (!m_textTexture)
        return;

    SDL_Rect dst{
        m_x + (m_width * 0.09),
        m_y + (m_height * 0.14),
        m_textWidth,
        m_textHeight
    };

    SDL_RenderCopy(renderer, m_textTexture, nullptr, &dst);
}

void TextBox::UpdateTextTexture(SDL_Renderer* renderer)
{
    if (m_textTexture)
    {
        SDL_DestroyTexture(m_textTexture);
        m_textTexture = nullptr;
    }

    SDL_Surface* surface = TTF_RenderUTF8_Blended_Wrapped(
        m_font,
        m_displayedText.c_str(),
        m_textColor,
        m_width - 100 
    );

    if (!surface)
        return;

    m_textTexture = SDL_CreateTextureFromSurface(renderer, surface);
    m_textWidth = surface->w;
    m_textHeight = surface->h;

    SDL_FreeSurface(surface);
}

void TextBox::Skip(SDL_Renderer* renderer)
{
    m_displayedText = m_fullText;
    UpdateTextTexture(renderer);
    m_timer = 0.f;
}

bool TextBox::IsFinished() const
{
    return m_displayedText.size() >= m_fullText.size();
}

bool TextBox::IsReadyToClose() const
{
    return IsFinished() && m_endTimer >= m_endDelay;
}
