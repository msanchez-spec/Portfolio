#pragma once
#include "SceneBase.h"

class Image;
class AnimatedImage;
class Button;

class MenuScene : public SceneBase
{
public:
    MenuScene();
    ~MenuScene();

    void Enter() override;
    void Exit() override;
    void Update(SDL_Renderer* renderer, float dt) override;

private:
    Image* m_background;
    AnimatedImage* m_menuStar;
    Button* m_continueButton;
    Button* m_quitButton;
};
