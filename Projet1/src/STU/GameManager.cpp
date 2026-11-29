#include <iostream>
#include <vector>
#include "GameManager.h"
#include "InputManager.h"
#include "EntityManager.h"
#include "SceneManager.h"

#include "StartScene.h"
#include "LevelSelectScene.h"
#include "LevelScene.h"
#include "MenuScene.h"
#include "GameOverScene.h"
#include "CreditScene.h"

#include "SDL_ttf.h"
#include "SDL_mixer.h"
#include "SDL_image.h"

GameManager::GameManager()
{
	m_isRunning = false;
	m_renderer = nullptr;
	m_window = nullptr;
}

GameManager& GameManager::Get()
{
	static GameManager Instance;
	return Instance;
}

bool InitAudio()
{
	if (Mix_OpenAudio(44100, MIX_DEFAULT_FORMAT, 2, 2048) < 0)
	{
		SDL_Log("SDL_mixer Error: %s", Mix_GetError());
		return false;
	}

	Mix_AllocateChannels(16);
	return true;
}

void GameManager::Init()
{ 
	if (SDL_Init(SDL_INIT_VIDEO) != 0)
	{
		std::cout << "SDL_Init Error: " << SDL_GetError() << std::endl;
	}

	m_window = SDL_CreateWindow("Ziendof Gaia", SDL_WINDOWPOS_CENTERED, SDL_WINDOWPOS_CENTERED, WIDTH, HEIGHT, SDL_WINDOW_SHOWN);

	IMG_Init(IMG_INIT_PNG);

	SDL_Surface* icon = IMG_Load("../../Assets/Icon/ZiendofGaia.png");
	if (icon)
	{
		SDL_SetWindowIcon(m_window, icon);
		SDL_FreeSurface(icon);
	}

	if (!m_window)
	{
		std::cout << "SDL_CreateWindow Error: " << SDL_GetError() << std::endl;
		SDL_Quit();
	}

	m_renderer = SDL_CreateRenderer(m_window, -1, 0);

	TTF_Init();
	InitAudio();

	EntityManager::Get().SetRenderer(m_renderer);

	SceneManager& sm = SceneManager::Get();
	sm.RegisterScene(Scene::START, new StartScene());
	sm.RegisterScene(Scene::LEVEL_SELECTOR, new LevelSelectScene());
	sm.RegisterScene(Scene::LEVEL, new LevelScene());
	sm.RegisterScene(Scene::MENU, new MenuScene());
	sm.RegisterScene(Scene::GAME_OVER, new GameOverScene());
	sm.RegisterScene(Scene::CREDIT, new CreditScene());
	
	sm.ChangeScene(Scene::START);

	m_isRunning = true;
}

void GameManager::Loop()
{
	float deltaTime = 0;

	InputManager& im = InputManager::Get();
	SceneManager& sm = SceneManager::Get();

	while (m_isRunning)
	{
		Uint64 start = SDL_GetTicks64();

		im.Update();
		sm.Update(m_renderer, deltaTime);
		
		SDL_RenderPresent(m_renderer);

		Uint64 end = SDL_GetTicks64();

		deltaTime = (end - start) / 1000.f;
		float diff = TARGET_DELTA_TIME - deltaTime;

		//Cap FPS
		if (diff > 0)
		{
			SDL_Delay(diff * 1000);
			deltaTime = TARGET_DELTA_TIME;
		}
	}
}

void GameManager::Shutdown()
{
	SDL_DestroyWindow(m_window);
	TTF_Quit();
	Mix_CloseAudio();
	Mix_Quit();
	SDL_Quit();
}
