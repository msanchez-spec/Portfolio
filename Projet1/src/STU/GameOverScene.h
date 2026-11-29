#pragma once
#include "SceneBase.h"

class Image;
class AnimatedImage;
class Button;

class GameOverScene : public SceneBase
{
public:
    GameOverScene();
    ~GameOverScene();

    void Enter() override;
    void Exit() override;
    void Update(SDL_Renderer* renderer, float dt) override;

private:
    Image* m_background;
    AnimatedImage* m_gameOverAnim;

    Button* m_restartButton;
};

