#pragma once
#include <vector>
#include <SDL.h>
#include "Utilities.h"

class Entity;
class Obstacle;
class Projectile;
class Player;
class Bonus;
class AnimatedImage;
class Boss;

class Collider;

enum class EnemyType
{
	BOUNCY_X,
	BOUNCY_Y,
	DIR_RAND,
	BOSS
};

enum class BossType
{
	FINAL,
	HOMING,
	BOMB,
	BEAM
};

class EntityManager
{
public:
	static EntityManager& Get();

	void Reset();
	void Update(float deltaTime);

	void CreatePlayer(Collider* col, int speed, int maxHealth, int spriteWidth = 100, int spriteHeight = 100, int x = CENTER_X, int y = HEIGHT + 100);
	void CreateObstacle(Collider* col, int speed, int maxHealth, int x, int spriteWidth = 100, int spriteHeight = 100);
	void CreateEnemy(EnemyType type, Collider* col, int speed, int maxHealth, int x, int spriteWidth = 75, int spriteHeight = 75);
	void CreateBoss(BossType type, Collider* col, int speed, int maxHealth, int x, int spriteWidth, int spriteHeight);
	void CreateBonus(float x, float y);

	void AddObstacles(Obstacle* obs) { m_obstacles.push_back(obs); }
	void AddPlayerProjectiles(Projectile* proj) { m_playerProjectiles.push_back(proj); }
	void AddEnemyProjectiles(Projectile* proj) { m_pendingEnemyProjectiles.push_back(proj); }
	void AddBonus(Bonus* bonus) { m_bonus.push_back(bonus); }

	void SetRenderer(SDL_Renderer* renderer) { m_renderer = renderer; }

	Player* GetPlayer() { return m_p; }
	Boss* GetBoss() { return m_boss; }
	std::vector<Obstacle*>& GetObstacles() { return m_obstacles; }
	std::vector<Projectile*>& GetPlayerProjectiles() { return m_playerProjectiles; }
	std::vector<Projectile*>& GetEnemyProjectiles() { return m_enemyProjectiles; }

private:

	SDL_Renderer* m_renderer;

	Player* m_p;
	Boss* m_boss;

	std::vector<Obstacle*> m_obstacles;
	std::vector<Projectile*> m_playerProjectiles;
	std::vector<Projectile*> m_enemyProjectiles;
	std::vector<Projectile*> m_pendingEnemyProjectiles;
	std::vector<Bonus*> m_bonus;

	std::vector<AnimatedImage*> m_vfx;

	EntityManager();
};

