#pragma once
#include "SceneBase.h"

class LevelManager;
class SceneManager;
class EntityManager;
class InputManager;

class AnimatedImage;
class Image;
class TextBox;

struct Vector2f;

class Beam;

enum class LevelPhase
{
    INTRO_TEXT,
    PLAYER_CINEMATIC,
    GAMEPLAY,
    BOSS_CINEMATIC
};

class LevelScene : public SceneBase
{
public:
    LevelScene();
    ~LevelScene();

    void Enter() override;
    void Exit() override;
    void SpawnLevelBoss();
    void Update(SDL_Renderer* renderer, float dt) override;

    Vector2f ComputePlayerDir();

    void SetLevel(int level);
    void SetLevelText();
    void LoadLevel();

private:
    LevelManager* lm;
    SceneManager* sm;
    EntityManager* em;
    InputManager* im;

    Image* m_background;
    Image* m_background2;
    AnimatedImage* m_startPlanet;
    AnimatedImage* m_endPlanet;

    int m_currentLevel;
    bool m_isPaused;

    bool m_bossSpawned;

    LevelPhase m_phase;
    TextBox* m_introTextBox;
    TextBox* m_takeoff;
};

