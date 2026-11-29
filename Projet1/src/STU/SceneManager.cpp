#include "SceneManager.h"
#include "SceneBase.h"

SceneManager& SceneManager::Get()
{
    static SceneManager instance;
    return instance;
}

SceneBase* SceneManager::GetLevelScene() const
{
    for (auto it : m_scenes)
    {
        if (it.first == Scene::LEVEL)
        {
            return it.second;
        }
    }
    return nullptr;
}

SceneBase* SceneManager::GetLevelSelectScene() const
{
    for (auto it : m_scenes)
    {
        if (it.first == Scene::LEVEL_SELECTOR)
        {
            return it.second;
        }
    }
    return nullptr;
}

SceneManager::SceneManager()
{
    m_sceneChangeRequested = false;
    m_currentScene = Scene::START;
    m_nextScene = Scene::START;
}

SceneManager::~SceneManager()
{
    for (auto& pair : m_scenes)
        delete pair.second;

    m_scenes.clear();
}

void SceneManager::RegisterScene(Scene id, SceneBase* scene)
{
    m_scenes[id] = scene;
}

void SceneManager::ChangeScene(Scene newScene)
{
    m_nextScene = newScene;
    m_sceneChangeRequested = true;
}

void SceneManager::Update(SDL_Renderer* renderer, float dt)
{
    if (m_sceneChangeRequested)
    {
        m_scenes[m_currentScene]->Exit();

        m_currentScene = m_nextScene;

        m_scenes[m_currentScene]->Enter();

        m_sceneChangeRequested = false;
    }

    m_scenes[m_currentScene]->Update(renderer, dt);
}