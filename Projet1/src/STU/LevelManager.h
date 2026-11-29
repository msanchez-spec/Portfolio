#pragma once
#include <vector>
#include <string>
#include "Utilities.h"

class LevelManager
{
public:
	static LevelManager& Get();
	
	bool Load(const std::string& filePath);
	void SpawnFromChar(char c, int x);
	void ReadLine(int index);
	void Update(float dt);

	void Reset();

	bool IsFinished() { return m_finished; }
	void SetFinished(bool val) { m_finished = val; }

	std::string& GetStartPlanetPath() { return m_startPlanetPath; }
	std::string& GetEndPlanetPath() { return m_endPlanetPath; }

private:
	std::vector<std::string> m_lines;  

	std::string m_startPlanetPath;
	std::string m_endPlanetPath;

	int m_currentLine;  
	int m_colNumber;
	float m_timer;               
	float m_lineInterval;        
	bool m_finished;           

	LevelManager();
};

