#pragma once
#include "Image.h"
#include <string>
#include <SDL_ttf.h>

class TextBox : public Image
{
public:
    TextBox(SDL_Renderer* renderer,
        const char* backgroundPath,
        const char* fontPath,
        int fontSize);

    ~TextBox();

    void SetText(const std::string& text);
    void Update(SDL_Renderer* renderer, float dt);

    void SetTextColor(SDL_Color color) { m_textColor = color; }
    void SetTextSpeed(float charsPerSecond) { m_charsPerSecond = charsPerSecond; }

    bool IsFinished() const;

    void SetEndDelay(float seconds) { m_endDelay = seconds; }
    bool IsReadyToClose() const;

    void UpdateTextTexture(SDL_Renderer* renderer);

    void Skip(SDL_Renderer* renderer);

private:
    TTF_Font* m_font;
    SDL_Texture* m_textTexture;

    SDL_Texture* m_skipTexture;
    int m_skipWidth;
    int m_skipHeight;

    std::string m_fullText;
    std::string m_displayedText;

    float m_timer;
    float m_charsPerSecond;

    SDL_Color m_textColor;

    int m_textWidth;
    int m_textHeight;

    float m_endTimer;
    float m_endDelay;
};
