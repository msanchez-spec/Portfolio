#pragma once
#include <SDL.h>

class SceneBase
{
public:
    SceneBase() {}
    virtual ~SceneBase() {}

    virtual void Enter() = 0;
    virtual void Exit() = 0;

    virtual void Update(SDL_Renderer* renderer, float dt) = 0;
};
