#include "LevelScene.h"
#include "SceneManager.h"
#include "InputManager.h"
#include "EntityManager.h"
#include "LevelManager.h"
#include "GameManager.h"
#include "BonusManager.h"
#include "ProgressManager.h"
#include "SaveManager.h"
#include "AudioManager.h"

#include "Player.h"
#include "RectCollider.h"

#include "Image.h"
#include "AnimatedImage.h"

#include "Boss.h"
#include "TextBox.h"

#include "Camera.h"
#include "Maths.h"

LevelScene::LevelScene()
{
	lm = nullptr;
	sm = nullptr;
	em = nullptr;
	im = nullptr;
	m_background = nullptr;
	m_background2 = nullptr;
	m_startPlanet = nullptr;
	m_endPlanet = nullptr;

	m_currentLevel = 1;
	m_isPaused = false;

	m_bossSpawned = false;

	m_introTextBox = nullptr;
	m_takeoff = nullptr;

	m_phase = LevelPhase::INTRO_TEXT;
}

LevelScene::~LevelScene()
{
	delete m_background;
	delete m_background2;
	delete m_startPlanet;
	delete m_endPlanet;
	delete m_introTextBox;
	delete m_takeoff;
}

void LevelScene::Enter()
{
	AudioManager::Get().PlayMusic("../../Assets/Audio/ExplodingSun.mp3");

	if (m_isPaused)
	{
		m_isPaused = false;
		return;
	}

	em = &EntityManager::Get();
	lm = &LevelManager::Get();
	sm = &SceneManager::Get();
	im = &InputManager::Get();

	em->Reset();
	lm->Reset();
	m_bossSpawned = false;
	m_phase = LevelPhase::INTRO_TEXT;
	BonusManager::Get().Reset();

	LoadLevel();

	em->CreatePlayer(new RectCollider(20, 50), 500, PLAYER_HEALTH);

	SDL_Renderer* renderer = GameManager::Get().GetRenderer();

	m_background = new Image(renderer, "../../Assets/BackGround/Background.png");
	m_background->Resize(WIDTH, HEIGHT);
	m_background->SetPosition(CENTER_X, CENTER_Y, 0.5, 0.5);

	m_background2 = new Image(renderer, "../../Assets/BackGround/Background.png");
	m_background2->Resize(WIDTH, HEIGHT);
	m_background2->SetPosition(CENTER_X, - CENTER_Y, 0.5, 0.5);

	m_startPlanet = new AnimatedImage(renderer, lm->GetStartPlanetPath());
	m_startPlanet->Resize(WIDTH / 2, HEIGHT / 2);
	m_startPlanet->SetPosition(CENTER_X, CENTER_Y, 0.5, 0.5);

	m_endPlanet = new AnimatedImage(renderer, lm->GetEndPlanetPath());
	m_endPlanet->Resize(WIDTH / 2, HEIGHT / 2);
	m_endPlanet->SetPosition(CENTER_X, - CENTER_Y, 0.5, 0.5);

	m_introTextBox = new TextBox(renderer, "../../Assets/BackGround/DialogueBox.png", "../../Assets/Font/Minecraft.ttf", 18);
	SetLevelText();

	m_takeoff = new TextBox(renderer, "../../Assets/BackGround/DialogueBox.png", "../../Assets/Font/Minecraft.ttf", 18);
	m_takeoff->Resize(250, 250);
	m_takeoff->SetText("Decolage reussi ...");
	m_takeoff->SetPosition(0, 100, 0.f, 0.f);
}

void LevelScene::Exit()
{
	if (m_isPaused)
		return;

	delete m_background;
	delete m_background2;
	delete m_startPlanet;
	delete m_endPlanet;
}

void LevelScene::SpawnLevelBoss()
{
	EntityManager& em = EntityManager::Get();

	switch (m_currentLevel)
	{
	case 1:
		em.CreateBoss(BossType::HOMING, new RectCollider(400, 300), 150, 1000, CENTER_X, 500, 500);
		break;
	case 2:
		em.CreateBoss(BossType::BOMB, new RectCollider(300, 300), 150, 1000, CENTER_X, 500, 300);
		break;
	case 3:
		em.CreateBoss(BossType::BEAM, new RectCollider(300, 300), 150, 1000, CENTER_X, 500, 300);
		break;
	case 4:
		em.CreateBoss(BossType::FINAL, new RectCollider(430, 380), 150, 1000, CENTER_X, 500, 500);
		break;
	}
}

Vector2f LevelScene::ComputePlayerDir()
{
	Vector2f dir = { 0.f, 0.f };

	if (im->IsKeyHeld(SDLK_z))
		dir.y -= 1;

	if (im->IsKeyHeld(SDLK_s))
		dir.y += 1;

	if (im->IsKeyHeld(SDLK_d))
		dir.x += 1;

	if (im->IsKeyHeld(SDLK_q))
		dir.x -= 1;

	return dir;
}

void LevelScene::Update(SDL_Renderer* renderer, float dt)
{
	SDL_SetRenderDrawColor(renderer, 0, 0, 0, 0);
	SDL_RenderClear(renderer);

	m_background->Draw(renderer);
	m_background2->Draw(renderer);

	const float scrollSpeed = 100.f * dt;

	m_background->Move(0, scrollSpeed);
	m_background2->Move(0, scrollSpeed);

	if (m_background->GetPosition(0, 0).y > HEIGHT)
	{
		m_background->SetPosition(CENTER_X, m_background2->GetPosition(0.5f, 0.5f).y - HEIGHT, 0.5f, 0.5f);
	}

	if (m_background2->GetPosition(0, 0).y > HEIGHT)
	{
		m_background2->SetPosition(CENTER_X, m_background->GetPosition(0.5f, 0.5f).y - HEIGHT, 0.5f, 0.5f);
	}

	m_startPlanet->Update(dt);
	m_startPlanet->Draw(renderer);

	switch (m_phase)
	{
	// --------------------------------------------------
	// INTRO TEXTE
	// --------------------------------------------------
	case LevelPhase::INTRO_TEXT:
	{
		if (m_introTextBox)
		{
			m_introTextBox->Update(renderer, dt);

			if (m_introTextBox->IsReadyToClose())
			{
				delete m_introTextBox;
				m_introTextBox = nullptr;

				em->GetPlayer()->SetCinematic(true);
				m_phase = LevelPhase::PLAYER_CINEMATIC;
			}
		}
		break;
	}

	// --------------------------------------------------
	// PLAYER CINEMATIC
	// --------------------------------------------------
	case LevelPhase::PLAYER_CINEMATIC:
	{
		m_startPlanet->Move(0, 150 * dt);

		em->GetPlayer()->SetDirection(0, -1);

		if (em->GetPlayer()->GetCollider()->GetBottom() < HEIGHT - 200)
		{
			em->GetPlayer()->SetCinematic(false);
			m_phase = LevelPhase::GAMEPLAY;
		}
		break;
	}

	// --------------------------------------------------
	// GAMEPLAY 
	// --------------------------------------------------
	case LevelPhase::GAMEPLAY:
	{
		m_startPlanet->Move(0, 150 * dt);

		if (m_takeoff != nullptr && m_takeoff->IsReadyToClose())
		{
			delete m_takeoff;
			m_takeoff = nullptr;
		}

		if(m_takeoff != nullptr)
		{
			m_takeoff->Draw(renderer);
			m_takeoff->Update(renderer, dt);
		}

		if (im->IsKeyDown(SDLK_ESCAPE))
		{
			m_isPaused = true;
			sm->ChangeScene(Scene::MENU);
			return;
		}

		Vector2f dir = ComputePlayerDir();

		if (im->IsMouseHeld(1))
		{
			em->GetPlayer()->Shoot();
		}

		if (em->GetPlayer()->IsAlive())
		{
			em->GetPlayer()->SetDirection(dir.x, dir.y);
		}
		else
		{
			sm->ChangeScene(Scene::GAME_OVER);
			return;
		}

		if (lm->IsFinished() && em->GetObstacles().empty() && em->GetEnemyProjectiles().empty() && m_bossSpawned == false)
		{
			SpawnLevelBoss();
			AudioManager::Get().PlaySoundEffect("../../Assets/Audio/Shaking.mp3");
			Camera::Get().StartShake(4.f, 5.f);

			em->GetPlayer()->SetCinematic(true);
			m_bossSpawned = true;
			m_phase = LevelPhase::BOSS_CINEMATIC;
		}

		if (lm->IsFinished() && em->GetObstacles().empty() && em->GetEnemyProjectiles().empty() && m_bossSpawned)
		{
			m_endPlanet->Update(dt);
			m_endPlanet->Draw(renderer);
			m_endPlanet->Move(0, 150 * dt);

			if (m_endPlanet->GetPosition().y >= CENTER_Y)
			{
				if (m_currentLevel == 4)
				{
					sm->ChangeScene(Scene::CREDIT);
				}
				else
				{
					ProgressManager::Get().UnlockLevel(m_currentLevel + 1);
					SaveManager::Get().Save();
					sm->ChangeScene(Scene::LEVEL_SELECTOR);
				}
				return;
			}
		}

		if (BOSS_DEBUG)
		{
			lm->SetFinished(true);
		}
		else
		{
			lm->Update(dt);
		}

		break;
	}

	// --------------------------------------------------
	// BOSS CINEMATIC
	// --------------------------------------------------
	case LevelPhase::BOSS_CINEMATIC:
	{
		em->GetBoss()->SetDirection(0, 1);

		Vector2f dir = ComputePlayerDir();
		em->GetPlayer()->SetDirection(dir.x, dir.y);

		if (em->GetBoss()->GetCollider()->GetTop() >= 0)
		{
			em->GetBoss()->SetDirection(0, 0);
			em->GetPlayer()->SetCinematic(false);
			m_phase = LevelPhase::GAMEPLAY;
		}
		break;
	}
	}

	Camera::Get().Update(dt);
	em->Update(dt);
	BonusManager::Get().Update(renderer, dt);
}

void LevelScene::SetLevel(int level)
{
	m_currentLevel = level;
}

void LevelScene::SetLevelText()
{
	switch (m_currentLevel)
	{
	case 1:
		m_introTextBox->SetText(
			"Vous voici a la recherche d'une nouvelle planete habitable. Lors de votre periple vous croiserez des obstacles et differents membre du groupe Gaia qui vise a stopper l'espece humaine dans sa recherche d'une nouvelle planete habitable car ils jugent que l'Homme est un fleau pour la vie. Pour esquive ou detruire les differents asteroides et ennemies que vous rencontrerez vous pouvez vous deplacer avec les touches Z, Q, S, D et vous pouvez tirer avec le click gauche. Lorsque vous detruirez un obstacle ou un ennemie il y a une chance qu'un bonus apparaisse."
		);

		m_introTextBox->Resize(600, 350);
		break;
	case 2:
		m_introTextBox->SetText(
			"AttleRock est une planete qui ne possede aucune atmosphere et qui est trop petite pour en generer une artificiellement car ça gravite n'est pas assez forte, il n'est donc pas envisageable de s'arreter ici, il faut continuer les recherches."
		);

		m_introTextBox->Resize(600, 250);
		break;
	case 3:
		m_introTextBox->SetText(
			"Cette planete est bien trop loin de son etoile, sans ce parametre les condition seraient toutes remplies. Cependant a cause de cette longue distance avec son Soleil, la temperature de Issadje ne depasse jamais les -40 degres. Ce qui la rend donc completement invivable."
		);

		m_introTextBox->Resize(600, 250);
		break;
	case 4:
		m_introTextBox->SetText(
			"La planete Zenezer ne possede pas un ecosystem viable a cause de sa chaleur extreme. Sur sa croute terrestre, on peux voir des craquelure avec du magma qui en jaillis ce qui fait monter ça temperature exterieur a plus de 450 degres. Si l'enfer etait une planete ce serais celle la ! Bref encore une planete inhabitable."
		);

		m_introTextBox->Resize(600, 300);
		break;
	}

	m_introTextBox->SetPosition(CENTER_X, CENTER_Y + 200, 0.5f, 0.5f);
	m_introTextBox->SetEndDelay(5.f);
}

void LevelScene::LoadLevel()
{
	switch (m_currentLevel)
	{
	case 1:
		lm->Load("../../Levels/Level1.txt");
		break;

	case 2:
		lm->Load("../../Levels/Level2.txt");
		break;

	case 3:
		lm->Load("../../Levels/Level3.txt");
		break;

	case 4:
		lm->Load("../../Levels/Level4.txt");
		break;
	}
}

