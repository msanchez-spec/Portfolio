#pragma once
#include <SDL.h>
#include <vector>
#include "Utilities.h"

class Entity;
class Obstacle;
class Projectile;
class Player;
class Collider;
class Image;
class AnimatedImage;

class GameManager
{	
private:
	bool m_isRunning;

	SDL_Window* m_window;
	SDL_Renderer* m_renderer;

	GameManager();

public:

	static GameManager& Get();

	void Init();
	void Loop();
	void Shutdown();

	SDL_Renderer* GetRenderer() { return m_renderer; }
};

