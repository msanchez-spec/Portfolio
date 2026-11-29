#pragma once
#include "Geometry.h"

class Image : public Geometry
{
protected:
    SDL_Texture* m_texture;
    const char* m_filePath;

    int m_texWidth;
    int m_texHeight;

    int m_frameWidth;
    int m_frameHeight;

    float m_angle;
    SDL_Point m_rotationCenter;
    SDL_RendererFlip m_flip;

public:
    Image(SDL_Renderer* r, const char* fp);
    virtual ~Image();

    virtual void SetSpriteSheet(int frameWidth, int frameHeight);

    SDL_Rect GetFrame(int indexX, int indexY) const;

    void Resize(int width, int height);

    void SetRotation(float angle);            
    void SetFlip(SDL_RendererFlip flip);
    void SetRotationCenter(int x, int y);
    void ResetTransform();

    void SetOpacity(Uint8 opacity);

    void Draw(SDL_Renderer* renderer);
    void Draw(SDL_Renderer* renderer, SDL_Rect src);

    const char* GetFilePath() { return m_filePath; }
};


