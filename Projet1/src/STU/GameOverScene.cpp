#include "GameOverScene.h"
#include "SceneManager.h"
#include "GameManager.h"

#include "ProgressManager.h"
#include "SaveManager.h"
#include "AudioManager.h"

#include "AnimatedImage.h"
#include "Image.h"
#include "Button.h"
#include "Utilities.h"

GameOverScene::GameOverScene()
{
    m_background = nullptr;
    m_gameOverAnim = nullptr;
    m_restartButton = nullptr;
}

GameOverScene::~GameOverScene()
{
    delete m_background;
    delete m_gameOverAnim;
    delete m_restartButton;
}

void GameOverScene::Enter()
{
    AudioManager::Get().PlayMusic("../../Assets/Audio/AstralFloat.mp3");

    SDL_Renderer* renderer = GameManager::Get().GetRenderer();

    ProgressManager::Get().Reset();
    SaveManager::Get().Save();

    m_background = new Image(renderer, "../../Assets/BackGround/Background.png");
    m_background->Resize(WIDTH, HEIGHT);
    m_background->SetPosition(CENTER_X, CENTER_Y, 0.5, 0.5);

    m_gameOverAnim = new AnimatedImage(renderer, "../../Assets/BackGround/Death.gif");
    m_gameOverAnim->Resize(WIDTH/2, HEIGHT/2);
    m_gameOverAnim->SetPosition(CENTER_X, CENTER_Y, 0.5, 0.5);

    m_restartButton = new Button(renderer, "../../Assets/Button/Restart.png");
    m_restartButton->SetSpriteSheet(656, 135);
    m_restartButton->Resize(400, 300);
    m_restartButton->SetPosition(CENTER_X, CENTER_Y + 300, 0.5f, 0.5f);
}

void GameOverScene::Exit()
{

}

void GameOverScene::Update(SDL_Renderer* renderer, float dt)
{

    SDL_SetRenderDrawColor(renderer, 0, 0, 0, 0);
    SDL_RenderClear(renderer);
    SDL_SetRenderDrawColor(renderer, 255, 0, 0, 255);

    m_gameOverAnim->Update(dt);

    m_background->Draw(renderer);
    m_gameOverAnim->Draw(renderer);
    m_restartButton->Draw(renderer);

    if (m_restartButton->IsClicked())
        SceneManager::Get().ChangeScene(Scene::START);
}
