#include "EntityManager.h"
#include "BonusManager.h"
#include "GameManager.h"
#include "Player.h"
#include "Obstacle.h"
#include "Enemy.h"
#include "BouncyXEnemy.h"
#include "BouncyYEnemy.h"
#include "RandomDirEnemy.h"

#include "FinalBoss.h"
#include "HomingBoss.h"
#include "BombBoss.h"
#include "BeamBoss.h"

#include "NormalProjectile.h"
#include "HomingProjectile.h"
#include "BombProjectile.h"
#include "Beam.h"

#include "Projectile.h"
#include "DamageBonus.h"
#include "HealthBonus.h"
#include "ShieldBonus.h"

#include "RectCollider.h"
#include "CircleCollider.h"

#include "Image.h"

#include <iostream>

EntityManager& EntityManager::Get()
{
	static EntityManager Instance;
	return Instance;
}

EntityManager::EntityManager()
{
	m_renderer = nullptr;
	m_p = nullptr;
	m_boss = nullptr;
}

void EntityManager::CreatePlayer(Collider* col, int speed, int maxHealth, int spriteWidth, int spriteHeight, int x, int y)
{
	m_p = new Player(col, speed, maxHealth);
	m_p->SetSprite(m_renderer, "../../Assets/Player/Player.png");
	m_p->GetSprite()->SetSpriteSheet(48, 48);
	m_p->GetSprite()->Resize(spriteWidth, spriteHeight);
	m_p->SetPosition(x, y);

	Projectile* proj = new NormalProjectile(new RectCollider(10, 18), 500, PLAYER_PROJECTILE_DAMAGE);
	proj->SetSprite(m_renderer, "../../Assets/VFX/PlayerLaser.png");

	m_p->SetProjectile(proj);
}

void EntityManager::CreateObstacle(Collider* col, int speed, int maxHealth, int x ,int spriteWidth, int spriteHeight)
{
	std::vector<const char*> spritePath = { "../../Assets/Obstacles/Obstacle1.png", "../../Assets/Obstacles/Obstacle2.png",
	"../../Assets/Obstacles/Obstacle3.png", "../../Assets/Obstacles/Obstacle4.png", "../../Assets/Obstacles/Obstacle5.png",
	"../../Assets/Obstacles/Obstacle6.png", "../../Assets/Obstacles/Obstacle7.png", "../../Assets/Obstacles/Obstacle8.png",
	"../../Assets/Obstacles/Obstacle9.png", "../../Assets/Obstacles/Obstacle10.png", };

	int index = Maths::GenerateRandomNumber(0, spritePath.size() - 1);

	Obstacle* ob = new Obstacle(col, speed, maxHealth);
	ob->SetSprite(m_renderer, spritePath[index]);
	ob->GetSprite()->Resize(spriteWidth, spriteHeight);
	ob->SetPosition(x, -10);
	ob->SetRandomDirection(30, 150);

	m_obstacles.push_back(ob);
}

void EntityManager::CreateEnemy(EnemyType type, Collider* col, int speed, int maxHealth, int x, int spriteWidth, int spriteHeight)
{
	Enemy* e = nullptr;
	Projectile* proj = nullptr;

	switch (type)
	{

	case EnemyType::BOUNCY_X:
		{
			e = new BouncyXEnemy(col, 300, 100);
			e->SetSprite(m_renderer, "../../Assets/Enemy/SpriteSheetEnemy1.png");
			e->GetSprite()->SetSpriteSheet(28, 28);
			e->GetSprite()->Resize(spriteWidth, spriteHeight);
			e->SetPosition(x, 100);
			e->SetDirection(1, 0);

			proj = new HomingProjectile(new RectCollider(10, 18), 500, 10, m_p);
			proj->SetSprite(m_renderer, "../../Assets/VFX/HomingProjectile.png");

			break;
		}

	case EnemyType::BOUNCY_Y:
		{
			e = new BouncyYEnemy(col, 300, 100);
			e->SetSprite(m_renderer, "../../Assets/Enemy/SpriteSheetEnemy2.png");
			e->GetSprite()->SetSpriteSheet(26, 26);
			e->GetSprite()->Resize(spriteWidth, spriteHeight);
			e->SetPosition(x, 100);
			e->SetDirection(0, 1);

			proj = new BombProjectile(new CircleCollider(10), 500, 10);
			proj->SetSprite(m_renderer, "../../Assets/VFX/BombProjectile.png");

			break;
		}

	case EnemyType::DIR_RAND:
		{
			e = new RandomDirEnemy(col, 300, 100);
			e->SetSprite(m_renderer, "../../Assets/Enemy/SpriteSheetEnemy3.png");
			e->GetSprite()->SetSpriteSheet(46, 36);
			e->GetSprite()->Resize(spriteWidth, spriteHeight);
			e->SetPosition(x, 100);
			e->SetRandomDirection(60, 60);

			proj = new NormalProjectile(new RectCollider(10, 18), 500, 10);
			proj->SetSprite(m_renderer, "../../Assets/VFX/EnemyLaser.png");

			break;
		}
	}

	e->SetProjectile(proj);

	AddObstacles(e);
}

void EntityManager::CreateBoss(BossType type, Collider* col, int speed, int maxHealth, int x, int spriteWidth, int spriteHeight)
{
	Projectile* proj = nullptr;
	Projectile* proj2 = nullptr;
	Projectile* proj3 = nullptr;

	switch (type) 
	{
	case BossType::FINAL:
		{
			m_boss = new FinalBoss(col, speed, 1000, 3);
			m_boss->SetSprite(m_renderer, "../../Assets/Boss/SpriteSheetFinalBoss.png");
			m_boss->GetSprite()->SetRotation(0.f);
			m_boss->GetSprite()->SetSpriteSheet(45, 44);
			m_boss->GetSprite()->Resize(spriteWidth, spriteHeight);
			m_boss->SetPosition(x, -400);

			proj = new NormalProjectile(new RectCollider(10, 18), 500, 10);
			proj->SetSprite(m_renderer, "../../Assets/VFX/EnemyLaser.png");

			proj2 = new HomingProjectile(new RectCollider(10, 18), 500, 30, m_p);
			proj2->SetSprite(m_renderer, "../../Assets/VFX/HomingProjectile.png");

			proj3 = new BombProjectile(new RectCollider(10, 18), 500, 20);
			proj3->SetSprite(m_renderer, "../../Assets/VFX/BombProjectile.png");

			break;
		}

	case BossType::HOMING:
		{
			m_boss = new HomingBoss(col, speed, maxHealth, 2);
			m_boss->SetSprite(m_renderer, "../../Assets/Boss/SpriteSheetHomingBoss.png");
			m_boss->GetSprite()->SetSpriteSheet(53, 32);
			m_boss->GetSprite()->Resize(spriteWidth, spriteHeight);
			m_boss->SetPosition(x, -400);

			proj = new NormalProjectile(new RectCollider(10, 18), 500, 10);
			proj->SetSprite(m_renderer, "../../Assets/VFX/EnemyLaser.png");

			proj2 = new HomingProjectile(new RectCollider(10, 18), 500, 30, m_p);
			proj2->SetSprite(m_renderer, "../../Assets/VFX/HomingProjectile.png");

			break;
		}
	case BossType::BOMB:
		{
			m_boss = new BombBoss(col, speed, maxHealth, 2);
			m_boss->SetSprite(m_renderer, "../../Assets/Boss/SpriteSheetBombBoss.png");
			m_boss->GetSprite()->SetSpriteSheet(39, 26);
			m_boss->GetSprite()->Resize(spriteWidth, spriteHeight);
			m_boss->SetPosition(x, -400);

			proj = new NormalProjectile(new RectCollider(10, 18), 500, 10);
			proj->SetSprite(m_renderer, "../../Assets/VFX/EnemyLaser.png");

			proj2 = new BombProjectile(new RectCollider(10, 18), 500, 20);
			proj2->SetSprite(m_renderer, "../../Assets/VFX/BombProjectile.png");

			break;
		}
	case BossType::BEAM:
		{
			m_boss = new BeamBoss(col, speed, maxHealth, 2);
			m_boss->SetSprite(m_renderer, "../../Assets/Boss/SpriteSheetBeamBoss.png");
			m_boss->GetSprite()->SetSpriteSheet(33, 30);
			m_boss->GetSprite()->Resize(spriteWidth, spriteHeight);
			m_boss->SetPosition(x, -400);

			proj = new NormalProjectile(new RectCollider(10, 18), 500, 10);
			proj->SetSprite(m_renderer, "../../Assets/VFX/EnemyLaser.png");


			break;
		}
	}
	m_boss->SetProjectile(proj);
	m_boss->SetProjectile2(proj2);
	m_boss->SetProjectile3(proj3);
	

	AddObstacles(m_boss);
}

void EntityManager::CreateBonus(float x, float y) {
	int bonusType = Maths::GenerateRandomNumber(0, 2);
	Bonus* b = nullptr;

	switch (bonusType)
	{
	case 0:
		{
			b = new DamageBonus(new CircleCollider(15), 150, BonusType::DAMAGE);
			b->SetSprite(m_renderer, "../../Assets/Bonus/DamageBonus.png");


			break;
		}
	case 1:
		{
			b = new HealthBonus(new CircleCollider(15), 150, BonusType::HEAL);
			b->SetSprite(m_renderer, "../../Assets/Bonus/HealBonus.png");

			break;
		}
	case 2:
		{
			b = new ShieldBonus(new CircleCollider(15), 150, BonusType::SHIELD);
			b->SetSprite(m_renderer, "../../Assets/Bonus/ShieldBonus.png");

			break;
		}
	}

	if (b)
	{
		b->SetPosition(x, y);
		b->SetDirection(0, 1);
		b->GetSprite()->Resize(25, 25);
		AddBonus(b);
	}
}

void EntityManager::Update(float deltaTime)
{
	//UPDATE
	m_p->Update(m_renderer, deltaTime);

	for(Entity* ent : m_playerProjectiles)
		ent->Update(m_renderer, deltaTime);

	for (Entity* ent : m_obstacles)
		ent->Update(m_renderer, deltaTime);

	for (Projectile* p : m_pendingEnemyProjectiles)
		m_enemyProjectiles.push_back(p);

	m_pendingEnemyProjectiles.clear();

	for (Entity* ent : m_enemyProjectiles)
		ent->Update(m_renderer, deltaTime);

	for (Entity* ent : m_bonus)
		ent->Update(m_renderer, deltaTime);

	for (AnimatedImage* ent : m_vfx)
		ent->Update(deltaTime);

	//CHECK COLLISION
	for (int i = 0; i < m_obstacles.size(); i++)
	{
		for (int j = 0; j < m_playerProjectiles.size(); j++)
		{
			if (m_playerProjectiles[j]->IsDestroyed())
				continue;

			// Collision entre un obstacle et un Projectile lancer par le joueur
			if (m_obstacles[i]->GetCollider()->IsColliding(m_playerProjectiles[j]->GetCollider()))
			{
				m_playerProjectiles[j]->Destroy();
				int projDamage = m_playerProjectiles[j]->GetDamage();

				if (m_p->GetDamageBonus()) 
				{
					m_obstacles[i]->TakeDamage(projDamage * 2);
					std::cout << m_p->GetDamageBonus() << std::endl;
				}
				else 
				{
					m_obstacles[i]->TakeDamage(projDamage);
				}
			}
		}

		// Collision entre un obstacle et le joeur
		if (m_p->GetCollider()->IsColliding(m_obstacles[i]->GetCollider()))
		{
			m_obstacles[i]->Destroy();
			if (m_p->GetShield() == false) {
				m_p->TakeDamage(200);
			}
		}
	}

	for (int i = 0; i < m_bonus.size(); i++)
	{
		// Collision entre le joueur et un bonus
		if (m_p->GetCollider()->IsColliding(m_bonus[i]->GetCollider())) 
		{
			BonusManager::Get().SetBonus(m_bonus[i]->GetBonusType());
			
			m_bonus[i]->Destroy();
		}
	}

	for (int i = 0; i < m_enemyProjectiles.size(); i++)
	{	
		if (m_enemyProjectiles[i]->IsDestroyed())
			continue;

		// Collision entre les projectiles ennemie et le joueur
		if (m_enemyProjectiles[i]->GetCollider()->IsColliding(m_p->GetCollider()))
		{
			m_enemyProjectiles[i]->Destroy();

			if (m_enemyProjectiles[i]->IsExplodeOnColliding())
			{
				AnimatedImage* exp = new AnimatedImage(GameManager::Get().GetRenderer(), "../../Assets/VFX/explosion.gif");
				exp->Resize(80, 80);
				Vector2f pos = m_enemyProjectiles[i]->GetCollider()->GetPos();
				exp->SetPosition(pos.x, pos.y, 0.5f, 0.5f);

				m_vfx.push_back(exp);
			}

			if (m_p->GetShield() == false)
			{
				m_p->TakeDamage(m_enemyProjectiles[i]->GetDamage());
			}
		}
	}

	//DESTROY
	for (int i = 0; i < m_obstacles.size();)
	{
		if (m_obstacles[i]->IsDestroyed())
		{
			delete m_obstacles[i];
			m_obstacles.erase(m_obstacles.begin() + i);
			continue;
		}

		i++;
	}

	for (int i = 0; i < m_playerProjectiles.size();)
	{
		if (m_playerProjectiles[i]->IsDestroyed())
		{
			delete m_playerProjectiles[i];
			m_playerProjectiles.erase(m_playerProjectiles.begin() + i);
			continue;
		}

		i++;
	}

	for (int i = 0; i < m_enemyProjectiles.size();)
	{
		if (m_enemyProjectiles[i]->IsDestroyed())
		{
			delete m_enemyProjectiles[i];
			m_enemyProjectiles.erase(m_enemyProjectiles.begin() + i);
			continue;
		}

		i++;
	}

	for (int i = 0; i < m_bonus.size();)
	{
		if (m_bonus[i]->IsDestroyed())
		{
			delete m_bonus[i];
			m_bonus.erase(m_bonus.begin() + i);
			continue;
		}

		i++;
	}

	for (int i = 0; i < m_vfx.size();)
	{
		if (m_vfx[i]->IsFinished())
		{
			delete m_vfx[i];
			m_vfx.erase(m_vfx.begin() + i);
			continue;
		}

		i++;
	}

	//DRAW
	for (Entity* ent : m_playerProjectiles)
		ent->Draw(m_renderer, DEBUG);

	for (Entity* ent : m_enemyProjectiles)
		ent->Draw(m_renderer, DEBUG);

	for (Entity* ent : m_obstacles)
		ent->Draw(m_renderer, DEBUG);

	for (Entity* ent : m_bonus)
		ent->Draw(m_renderer, DEBUG);

	m_p->Draw(m_renderer, DEBUG);

	for (AnimatedImage* ent : m_vfx)
		ent->Draw(m_renderer);
}

void EntityManager::Reset()
{
	if (m_p)
	{
		delete m_p;
		m_p = nullptr;
	}

	for (Obstacle* o : m_obstacles)
		delete o;
	m_obstacles.clear();

	for (Projectile* p : m_playerProjectiles)
		delete p;
	m_playerProjectiles.clear();

	for (Projectile* p : m_enemyProjectiles)
		delete p;
	m_enemyProjectiles.clear();
}