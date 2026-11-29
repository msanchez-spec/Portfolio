#pragma once
#include "SceneBase.h"

class Image;
class Button;

class StartScene : public SceneBase
{
public:
    StartScene();
    ~StartScene();

    void Enter() override;
    void Exit() override;
    void Update(SDL_Renderer* renderer, float dt) override;
    
private:
    Image* m_background;
    Image* m_title;
    Button* m_startButton;
    Button* m_newGameButton;
};
