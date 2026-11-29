#pragma once
#include <map>
#include "SDL.h"

class SceneBase;

enum class Scene
{
	START,
	LEVEL_SELECTOR,
	LEVEL,
	MENU,
	GAME_OVER,
    CREDIT
};

class SceneManager
{
public:
    static SceneManager& Get();

    void RegisterScene(Scene id, SceneBase* scene);
    void ChangeScene(Scene newScene);
    void Update(SDL_Renderer* renderer, float dt);

    Scene GetCurrentScene() const { return m_currentScene; }

    SceneBase* GetLevelScene() const;
    SceneBase* GetLevelSelectScene() const;

private:
    SceneManager();
    ~SceneManager();

    Scene m_currentScene;
    Scene m_nextScene;
    bool m_sceneChangeRequested;

    std::map<Scene, SceneBase*> m_scenes;
};