#pragma once
#include "Geometry.h"
#include <vector>
#include <string>
#include <SDL.h>
#include <SDL_image.h>

#include <iostream>

class AnimatedImage : public Geometry
{
public:
    // GIF
    AnimatedImage(SDL_Renderer* renderer, const std::string& filePath);

    // SPRITESHEET
    AnimatedImage(SDL_Renderer* renderer, const std::string& filePath, int stateWidth, int stateHeight, int frameDelayMs = 100);

    ~AnimatedImage();

    void Update(float dt);
    void Draw(SDL_Renderer* renderer);

    bool IsFinished()
    {
        return (m_currentFrame >= (m_frameCount - 1));
    }

    void Resize(int w, int h);

private:
    // GIF
    std::vector<SDL_Texture*> m_frames;
    std::vector<int> m_delays;

    // Spritesheet
    SDL_Texture* m_spriteSheet = nullptr;
    std::vector<SDL_Rect> m_srcRects;

    bool m_isSpriteSheet = false;

    int m_currentFrame;
    int m_frameCount;
    float m_timeAccumulator;
};
