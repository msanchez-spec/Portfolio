#include "main.h"
#include "GameManager.h"
#include "Maths.h"
#include "SDL_ttf.h"
#include <iostream>

int main(int argc, char* argv[])
{
	srand(time(NULL));
	rand();

	GameManager& gm = GameManager::Get();
	
	gm.Init();
	gm.Loop();
	gm.Shutdown();
	
	return 0;
}
