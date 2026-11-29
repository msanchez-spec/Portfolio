#include "LevelManager.h"
#include "EntityManager.h"
#include "RectCollider.h"
#include "CircleCollider.h"
#include <iostream>

LevelManager& LevelManager::Get()
{
	static LevelManager Instance;
	return Instance;
}

LevelManager::LevelManager()
{
	m_currentLine = 0;
    m_colNumber = 0;
	m_timer = 0.f;
	m_lineInterval = 5.f;
	m_finished = false;
}

bool LevelManager::Load(const std::string& filePath)
{
    // INIT
    FILE* file = nullptr;

    if (fopen_s(&file, filePath.c_str(), "rb") != 0 || file == nullptr)
        return false;

    fseek(file, 0, SEEK_END);
    long size = ftell(file);
    fseek(file, 0, SEEK_SET);

    if (size <= 0)
    {
        fclose(file);
        return false;
    }

    std::string buffer;
    buffer.resize(size);

    fread(&buffer[0], 1, size, file);
    fclose(file);

    // RESET
    m_lines.clear();
    m_currentLine = 0;
    m_timer = 0.f;
    m_finished = false;

    // SET BUFFER
    std::string currentLine;
    bool firstDataLine = true;
    bool secondDataLine = false;

    for (char c : buffer)
    {
        if (c == '\n')
        {
            if (currentLine.empty() == false && currentLine[0] != '#')
            {
                if (firstDataLine)
                {
                    m_startPlanetPath = currentLine;
                    firstDataLine = false;
                    secondDataLine = true;
                }

                else if (secondDataLine)
                {
                    m_endPlanetPath = currentLine;
                    secondDataLine = false;
                }

                else
                {
                    m_lines.push_back(currentLine);
                }
            }

            currentLine.clear();
        }
        else if (c != '\r')
        {
            currentLine.push_back(c);
        }
    }

    if (!currentLine.empty() && currentLine[0] != '#')
        m_lines.push_back(currentLine);

    // Inversin du vecteur (sens de lecture de bas en haut)
    std::reverse(m_lines.begin(), m_lines.end());

    return true;
}


void LevelManager::SpawnFromChar(char c, int x)
{
    float cellWidth = WIDTH / (float)m_colNumber;
    float posX = x * cellWidth + cellWidth * 0.5f;

    switch (c)
    {
    case 'O':
        EntityManager::Get().CreateObstacle(new CircleCollider(30), 150, 30, posX);
        break;
  
    case 'X':
        EntityManager::Get().CreateEnemy(EnemyType::BOUNCY_X, new RectCollider(65, 50), 150, 100, posX);
        break;

    case 'Y':
        EntityManager::Get().CreateEnemy(EnemyType::BOUNCY_Y, new RectCollider(65, 50), 150, 100, posX);
        break;

    case 'D':
        EntityManager::Get().CreateEnemy(EnemyType::DIR_RAND, new RectCollider(80, 30), 150, 100, posX);
        break;
    default:
        break;
    }
}


void LevelManager::ReadLine(int index)
{
    const std::string& line = m_lines[index];
    m_colNumber = line.size();

    for (int x = 0; x < line.size(); x++)
    {
        char c = line[x];
        SpawnFromChar(c, x);
    }
}


void LevelManager::Update(float dt)
{
    if (m_finished) return;

    m_timer += dt;

    if (m_timer >= m_lineInterval)
    {
        m_timer = 0.f;

        ReadLine(m_currentLine);

        m_currentLine++;

        if (m_currentLine >= m_lines.size())
        {
            m_finished = true;
            std::cout << "Level termine !" << std::endl;
        }
    }
}

void LevelManager::Reset()
{
    m_lines.clear();
    m_currentLine = 0;
    m_colNumber = 0;
    m_timer = 0.f;
    m_finished = false;
}


