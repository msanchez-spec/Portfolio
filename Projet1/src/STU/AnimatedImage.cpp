#include "AnimatedImage.h"
#include <iostream>

AnimatedImage::AnimatedImage(SDL_Renderer* renderer, const std::string& filePath) : Geometry(-1, -1)
{
    m_isSpriteSheet = false;
    m_currentFrame = 0;
    m_timeAccumulator = 0.f;

    IMG_Animation* anim = IMG_LoadAnimation(filePath.c_str());
    if (!anim)
    {
        std::cout << "Erreur GIF: " << IMG_GetError() << std::endl;
        exit(1);
    }

    m_frameCount = anim->count;

    for (int i = 0; i < anim->count; i++)
    {
        SDL_Texture* tex = SDL_CreateTextureFromSurface(renderer, anim->frames[i]);
        m_frames.push_back(tex);
        m_delays.push_back(anim->delays[i]);

        if (i == 0)
            SDL_QueryTexture(tex, nullptr, nullptr, &m_width, &m_height);
    }

    IMG_FreeAnimation(anim);
}

AnimatedImage::AnimatedImage(SDL_Renderer* renderer, const std::string& filePath, int stateWidth, int stateHeight, int frameDelayMs) : Geometry(-1, -1)
{
    m_isSpriteSheet = true;
    m_currentFrame = 0;
    m_timeAccumulator = 0.f;

    m_spriteSheet = IMG_LoadTexture(renderer, filePath.c_str());
    if (!m_spriteSheet)
    {
        std::cout << "Erreur spritesheet: " << IMG_GetError() << std::endl;
        exit(1);
    }

    int texW, texH;
    SDL_QueryTexture(m_spriteSheet, nullptr, nullptr, &texW, &texH);

    int cols = texW / stateWidth;
    int rows = texH / stateHeight;

    for (int y = 0; y < rows; y++)
    {
        for (int x = 0; x < cols; x++)
        {
            SDL_Rect r;
            r.x = x * stateWidth;
            r.y = y * stateHeight;
            r.w = stateWidth;
            r.h = stateHeight;
            m_srcRects.push_back(r);
            m_delays.push_back(frameDelayMs);
        }
    }

    m_frameCount = (int)m_srcRects.size();
    m_width = stateWidth;
    m_height = stateHeight;
}

AnimatedImage::~AnimatedImage()
{
    for (SDL_Texture* tex : m_frames)
        SDL_DestroyTexture(tex);

    if (m_spriteSheet)
        SDL_DestroyTexture(m_spriteSheet);
}

void AnimatedImage::Resize(int w, int h)
{
    float scaleX = (float)w / m_width;
    float scaleY = (float)h / m_height;
    float scale = (scaleX < scaleY ? scaleX : scaleY);

    m_width *= scale;
    m_height *= scale;
}

void AnimatedImage::Update(float dt)
{
    m_timeAccumulator += dt * 1000.0f;

    if (m_timeAccumulator >= m_delays[m_currentFrame])
    {
        m_timeAccumulator = 0.f;
        m_currentFrame = (m_currentFrame + 1) % m_frameCount;
    }
}

void AnimatedImage::Draw(SDL_Renderer* renderer)
{
    SDL_Rect dst{ m_x, m_y, m_width, m_height };

    if (m_isSpriteSheet)
    {
        SDL_RenderCopy(renderer, m_spriteSheet, &m_srcRects[m_currentFrame], &dst);
    }
    else
    {
        SDL_RenderCopy(renderer, m_frames[m_currentFrame], NULL, &dst);
    }
}

