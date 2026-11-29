#include "LevelSelectScene.h"
#include "LevelScene.h"
#include "AudioManager.h"
#include "SceneManager.h"
#include "GameManager.h"
#include "ProgressManager.h"
#include "Button.h"
#include "AnimatedImage.h"
#include "Utilities.h"

#include <iostream>

LevelSelectScene::LevelSelectScene()
{
    m_background = nullptr;
    m_galaxy = nullptr;
    m_level1Button = nullptr;
    m_level2Button = nullptr;
    m_level3Button = nullptr;
    m_level4Button = nullptr;

    m_galaxyWidth = 0;
    m_galaxyHeight = 0;
    m_isCLicked = false;

    m_timer = 0.f;
    m_couldown = 1.f;

    m_firstEntrance = true;
}

LevelSelectScene::~LevelSelectScene()
{
    delete m_background;
    delete m_level1Button;
    delete m_level2Button;
    delete m_level3Button;
    delete m_level4Button;
}

void LevelSelectScene::Enter()
{
    AudioManager::Get().PlayMusic("../../Assets/Audio/AstralFloat.mp3");

    m_galaxyWidth = WIDTH / 2;
    m_galaxyHeight = HEIGHT / 2;

    if (m_firstEntrance)
    {
        SDL_Renderer* renderer = GameManager::Get().GetRenderer();

        m_background = new Image(renderer, "../../Assets/BackGround/Background.png");
        m_background->Resize(WIDTH, HEIGHT);
        m_background->SetPosition(CENTER_X, CENTER_Y, 0.5, 0.5);

        m_galaxy = new AnimatedImage(renderer, "../../Assets/BackGround/StartBackGround.gif");

        m_level1Button = new Button(renderer, "../../Assets/Button/Level1.png");
        m_level1Button->SetSpriteSheet(100, 100);
        m_level1Button->Resize(150, 150);
        m_level1Button->SetPosition(CENTER_X - WIDTH / 3, CENTER_Y + HEIGHT / 6, 0.5f, 0.5f);

        m_level2Button = new Button(renderer, "../../Assets/Button/Level2.png");
        m_level2Button->SetSpriteSheet(100, 100);
        m_level2Button->Resize(150, 150);
        m_level2Button->SetPosition(CENTER_X - WIDTH / 9, CENTER_Y + HEIGHT / 6, 0.5f, 0.5f);

        m_level3Button = new Button(renderer, "../../Assets/Button/Level3.png");
        m_level3Button->SetSpriteSheet(100, 100);
        m_level3Button->Resize(150, 150);
        m_level3Button->SetPosition(CENTER_X + WIDTH / 9, CENTER_Y + HEIGHT / 6, 0.5f, 0.5f);

        m_level4Button = new Button(renderer, "../../Assets/Button/Level4.png");
        m_level4Button->SetSpriteSheet(100, 100);
        m_level4Button->Resize(150, 150);
        m_level4Button->SetPosition(CENTER_X + WIDTH / 3, CENTER_Y + HEIGHT / 6, 0.5f, 0.5f);

        m_firstEntrance = false;
    }

    m_galaxy->Resize(m_galaxyWidth, m_galaxyWidth);
    m_galaxy->SetPosition(CENTER_X, CENTER_Y - HEIGHT / 8, 0.5, 0.5);

    ProgressManager& pm = ProgressManager::Get();

    m_level1Button->SetClickable(pm.IsLevelUnlocked(1));
    m_level2Button->SetClickable(pm.IsLevelUnlocked(2));
    m_level3Button->SetClickable(pm.IsLevelUnlocked(3));
    m_level4Button->SetClickable(pm.IsLevelUnlocked(4));
}

void LevelSelectScene::Exit()
{

}

void LevelSelectScene::Update(SDL_Renderer* renderer, float dt)
{
    SDL_SetRenderDrawColor(renderer, 0, 0, 0, 0);
    SDL_RenderClear(renderer);
    SDL_SetRenderDrawColor(renderer, 255, 0, 0, 255);

    SceneManager& sm = SceneManager::Get();
    LevelScene* level = static_cast<LevelScene*>(sm.GetLevelScene());

    if (m_level1Button->IsClicked())
    {
        level->SetLevel(1);
        m_isCLicked = true;
    }

    else if (m_level2Button->IsClicked())
    {
        level->SetLevel(2);
        m_isCLicked = true;
    }

    else if (m_level3Button->IsClicked())
    {
        level->SetLevel(3);
        m_isCLicked = true;
    }

    else if (m_level4Button->IsClicked())
    {
        level->SetLevel(4);
        m_isCLicked = true;
    }

    m_background->Draw(renderer);

    if (m_isCLicked)
    {
        m_timer += dt;

        m_galaxyWidth += 30;
        m_galaxyHeight += 30;
        m_galaxy->Resize(m_galaxyWidth, m_galaxyWidth);
        m_galaxy->SetPosition(CENTER_X, CENTER_Y, 0.5, 0.5);
        
        if (m_timer >= m_couldown)
        {
            m_timer = 0.f;
            m_isCLicked = false;
            sm.ChangeScene(Scene::LEVEL);
            return;
        }
    }

    m_galaxy->Update(dt);
    m_galaxy->Draw(renderer);
    
    if (m_isCLicked == false)
    {
        m_level1Button->Draw(renderer);
        m_level2Button->Draw(renderer);
        m_level3Button->Draw(renderer);
        m_level4Button->Draw(renderer);
    }
}
