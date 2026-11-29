#include "CreditScene.h"
#include "GameManager.h"
#include "SceneManager.h"
#include "AudioManager.h"
#include "Image.h"
#include "AnimatedImage.h"
#include "Utilities.h"

#include "Text.h"

#include <iostream>

CreditScene::CreditScene()
{
    m_background = nullptr;
    m_background2 = nullptr;
    m_title = nullptr;
    m_endPlanet = nullptr;
    m_creditText = nullptr;

    m_timer = 0.f;
    m_creditStartTime = 1.f;

    m_loreFinished = false;
    m_titleShown = false;
}

CreditScene::~CreditScene()
{
    delete m_background;
    delete m_background2;
    delete m_title;
    delete m_endPlanet;
    delete m_creditText;
}

void CreditScene::Enter()
{
    AudioManager::Get().PlayMusic("../../Assets/Audio/AstralFloat.mp3");

    SDL_Renderer* renderer = GameManager::Get().GetRenderer();

    m_background = new Image(renderer, "../../Assets/BackGround/Background.png");
    m_background->Resize(WIDTH, HEIGHT);
    m_background->SetPosition(CENTER_X, CENTER_Y, 0.5, 0.5);

    m_background2 = new Image(renderer, "../../Assets/BackGround/Background.png");
    m_background2->Resize(WIDTH, HEIGHT);
    m_background2->SetPosition(CENTER_X, -CENTER_Y, 0.5, 0.5);

    m_title = new Image(renderer, "../../Assets/BackGround/Title.png");
    m_title->Resize(500, 500);
    m_title->SetPosition(CENTER_X, HEIGHT + 100, 0.5f, 0.5f);

    m_endPlanet = new AnimatedImage(renderer, "../../Assets/BackGround/End.gif");
    m_endPlanet->Resize(WIDTH / 2, HEIGHT / 2);
    m_endPlanet->SetPosition(CENTER_X, CENTER_Y, 0.5f, 0.5f);

    m_loreText = new Text(renderer, "../../Assets/Font/Minecraft.ttf", 45, " ");

    m_loreText->SetText(renderer,
        "Apres avoir detruit le vaisseau mere de Gaia, nous sommes arrives sur la planete MASSAGE - 2 (A - B) b (plus communement appelee Zieurse).\n\n C'est la planete parfaite, temperature moyenne de 15 degres, atmosphere avec un taux de 20% d'oxygene, une grande variete de vegetation et une faune abondante, nous allons donc nous installer sur celle - ci."
    );

    m_loreText->SetPosition(CENTER_X, HEIGHT + 100, 0.5f, 0.0f);


    m_creditText = new Text(renderer, "../../Assets/Font/Minecraft.ttf", 45, "Credit :\n\nDeveloppeurs Outils :\nMermin Kylian, Sanchez Maxence\n\nDeveloppeurs Gameplay :\nMermin Kylian, Sanchez Maxence\n\nGame Designer :\nMermin Kylian, Sanchez Maxence\n\nLevel Designer :\nMermin Kylian, Sanchez Maxence\n\nGraphisme :\nitch.io - Pixel Planet Generator\nitch.io - Foozle - Main Ship\nitch.io - Disruptor Art - Tiny Ships (FREE Spaceships)\nitch.io - LinkNinja - Pixel Art Animation - Explosion\n\nMusiques :\nitch.io - Kyra's Voice - 8-bits Space Music - Astral Float\nitch.io - Kyra's Voice - 8-bits Space Music - Exploding Sun\n\nRemerciement special:\n\nUn grand merci a notre intervenant Peter Vystavel pour l'aide qu'il nous a apporte.");
    m_creditText->SetPosition(CENTER_X, HEIGHT + 100, 0.5f, 0.0f);
}

void CreditScene::Exit()
{

}

void CreditScene::Update(SDL_Renderer* renderer, float dt)
{
    SDL_SetRenderDrawColor(renderer, 0, 0, 0, 0);
    SDL_RenderClear(renderer);

    m_background->Draw(renderer);
    m_background2->Draw(renderer);

    const float scrollSpeed = 100.f * dt;

    if (m_background->GetPosition(0, 1).y < 0)
    {
        m_background->SetPosition(CENTER_X, m_background2->GetPosition(0.5f, 0.5f).y + HEIGHT, 0.5f, 0.5f);
    }

    if (m_background2->GetPosition(0, 1).y < 0)
    {
        m_background2->SetPosition(CENTER_X, m_background->GetPosition(0.5f, 0.5f).y + HEIGHT, 0.5f, 0.5f);
    }

    m_endPlanet->Update(dt);
    m_endPlanet->Draw(renderer);

    m_timer += dt;

    if (m_timer >= m_creditStartTime)
    {
        m_background->Move(0, -scrollSpeed);
        m_background2->Move(0, -scrollSpeed);
        m_endPlanet->Move(0, -150.f * dt);

        m_loreText->Move(0, -100 * dt);
        m_loreText->Draw(renderer);

        float loreTextBottom = m_loreText->GetPosition(1, 1).y;
        float creditTextBottom = m_creditText->GetPosition(1, 1).y;

        if (m_loreFinished == false && loreTextBottom < CENTER_Y)
        {
            m_loreFinished = true;
        }

        if (m_loreFinished)
        {
            m_creditText->Move(0, -100 * dt);
            m_creditText->Draw(renderer);
        }

        if (m_loreFinished && !m_titleShown && creditTextBottom < CENTER_Y)
        {
            m_titleShown = true;
            m_title->SetPosition(CENTER_X, HEIGHT + 100, 0.5f, 0.5f);
        }

        if (m_titleShown)
        {
            m_title->Move(0, -100 * dt);
            m_title->Draw(renderer);
        }

        if (m_title->GetPosition(0.5, 0.5).y <= CENTER_Y / 2 + 50)
        {
            SceneManager::Get().ChangeScene(Scene::START);
        }
    }
    else
    {
        m_background->Move(0, scrollSpeed);
        m_background2->Move(0, scrollSpeed);
    }
}
