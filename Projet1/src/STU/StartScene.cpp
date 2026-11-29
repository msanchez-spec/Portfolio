#include "StartScene.h"
#include "LevelScene.h"
#include "SceneManager.h"
#include "SaveManager.h"
#include "GameManager.h"
#include "ProgressManager.h"
#include "AudioManager.h"
#include "Button.h"
#include "Utilities.h"

#include <iostream>

StartScene::StartScene()
{
    m_background = nullptr;
    m_title = nullptr;
    m_startButton = nullptr;
    m_newGameButton = nullptr;
}

StartScene::~StartScene()
{
    delete m_background;
    delete m_title;
    delete m_startButton;
    delete m_newGameButton;
}

void StartScene::Enter()
{
    AudioManager::Get().PlayMusic("../../Assets/Audio/AstralFloat.mp3");

    SDL_Renderer* renderer = GameManager::Get().GetRenderer();

    m_background = new Image(renderer, "../../Assets/BackGround/Background.png");
    m_background->Resize(WIDTH, HEIGHT);
    m_background->SetPosition(CENTER_X, CENTER_Y, 0.5, 0.5);

    m_title = new Image(renderer, "../../Assets/BackGround/Title.png");
    m_title->Resize(500, 500);
    m_title->SetPosition(CENTER_X, CENTER_Y/2 + 50, 0.5f, 0.5f);

    const char* buttonPath = "../../Assets/Button/Start.png";

    if (SaveManager::Get().Load())
    {
        buttonPath = "../../Assets/Button/Continue.png";

        m_newGameButton = new Button(renderer, "../../Assets/Button/NewGame.png");
        m_newGameButton->SetSpriteSheet(283, 77);
        m_newGameButton->Resize(400, 300);
        m_newGameButton->SetPosition(CENTER_X, CENTER_Y + 300, 0.5f, 0.5f);
    }

    m_startButton = new Button(renderer, buttonPath);
    m_startButton->SetSpriteSheet(656, 135);
    m_startButton->Resize(400, 300);
    m_startButton->SetPosition(CENTER_X, CENTER_Y + 150, 0.5f, 0.5f);
}

void StartScene::Exit()
{
    delete m_newGameButton;
    m_newGameButton = nullptr;
}

void StartScene::Update(SDL_Renderer* renderer, float dt)
{
    SDL_SetRenderDrawColor(renderer, 0, 0, 0, 0);
    SDL_RenderClear(renderer);
    SDL_SetRenderDrawColor(renderer, 255, 0, 0, 255);

    if (m_startButton->IsClicked())
    {
        SceneManager::Get().ChangeScene(Scene::LEVEL_SELECTOR);
    }

    if (m_newGameButton != nullptr && m_newGameButton->IsClicked())
    {
        ProgressManager::Get().Reset();
        SaveManager::Get().Save();
        SceneManager::Get().ChangeScene(Scene::LEVEL_SELECTOR);
        return;
    }

    m_background->Draw(renderer);
    m_title->Draw(renderer);
    m_startButton->Draw(renderer);

    if (m_newGameButton != nullptr)
        m_newGameButton->Draw(renderer);
}
