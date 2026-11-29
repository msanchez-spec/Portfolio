#pragma once
#include "SceneBase.h"

class Image;
class AnimatedImage;
class Text;

class CreditScene : public SceneBase
{
public:
    CreditScene();
    ~CreditScene();

    void Enter() override;
    void Exit() override;
    void Update(SDL_Renderer* renderer, float dt) override;

private:
    Image* m_background;
    Image* m_background2;
    Image* m_title;
    AnimatedImage* m_endPlanet;

    Text* m_loreText;
    Text* m_creditText;

    float m_timer;
    float m_creditStartTime;

    bool m_loreFinished;
    bool m_titleShown;
};
