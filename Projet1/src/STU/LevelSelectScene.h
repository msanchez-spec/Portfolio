#pragma once
#include "SceneBase.h"
#include "Button.h"

class Image;
class AnimatedImage;

class LevelSelectScene : public SceneBase
{
public:
    LevelSelectScene();
    ~LevelSelectScene();

    void Enter() override;
    void Exit() override;
    void Update(SDL_Renderer* renderer, float dt) override;

private:
    Image* m_background;
    AnimatedImage* m_galaxy;

    Button* m_level1Button;
    Button* m_level2Button;
    Button* m_level3Button;
    Button* m_level4Button;

    int m_galaxyWidth;
    int m_galaxyHeight;
    bool m_isCLicked;

    float m_timer;
    float m_couldown;

    bool m_firstEntrance;
};
