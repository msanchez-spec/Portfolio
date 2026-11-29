#include "MenuScene.h"
#include "SceneManager.h"
#include "GameManager.h"
#include "Button.h"
#include "AnimatedImage.h"
#include "Utilities.h"

MenuScene::MenuScene()
{
    m_background = nullptr;
    m_menuStar = nullptr;
    m_continueButton = nullptr;
    m_quitButton = nullptr;
}

MenuScene::~MenuScene()
{
    delete m_background;
    delete m_continueButton;
}

void MenuScene::Enter()
{
    SDL_Renderer* renderer = GameManager::Get().GetRenderer();

    m_background = new Image(renderer, "../../Assets/BackGround/MenuBackground.png");
    m_background->Resize(WIDTH, HEIGHT);
    m_background->SetOpacity(128);
    m_background->SetPosition(CENTER_X, CENTER_Y, 0.5, 0.5);

    m_continueButton = new Button(renderer, "../../Assets/Button/Continue.png");
    m_continueButton->SetSpriteSheet(658, 125);
    m_continueButton->Resize(300, 300);
    m_continueButton->SetPosition(CENTER_X, CENTER_Y + 50, 0.5f, 0.5f);

    m_quitButton = new Button(renderer, "../../Assets/Button/Quit.png");
    m_quitButton->SetSpriteSheet(656, 131);
    m_quitButton->Resize(300, 300);
    m_quitButton->SetPosition(CENTER_X, CENTER_Y + 150, 0.5f, 0.5f);

    m_menuStar = new AnimatedImage(renderer, "../../Assets/BackGround/MenuBackGround.gif");
    m_menuStar->Resize(WIDTH - WIDTH/3, HEIGHT - HEIGHT/3);
    m_menuStar->SetPosition(CENTER_X, HEIGHT/4, 0.5, 0.5);
}

void MenuScene::Exit()
{

}

void MenuScene::Update(SDL_Renderer* renderer, float dt)
{
    SDL_SetRenderDrawColor(renderer, 0, 0, 0, 0);
    SDL_RenderClear(renderer);
    SDL_SetRenderDrawColor(renderer, 255, 0, 0, 255);

    if (m_continueButton->IsClicked())
    {
        SceneManager::Get().ChangeScene(Scene::LEVEL);
    }
    else if (m_quitButton->IsClicked())
    {
        SceneManager::Get().ChangeScene(Scene::START);
    }

    SceneManager::Get().GetLevelScene()->Update(renderer, 0);

    m_background->Draw(renderer);

    m_menuStar->Update(dt);
    m_menuStar->Draw(renderer);
    m_continueButton->Draw(renderer);
    m_quitButton->Draw(renderer);
}
