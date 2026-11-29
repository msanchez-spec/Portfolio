#pragma once
#include <string>

#define MAX_LEVEL_KEY "MAX_LEVEL="

class SaveManager
{
public:
    static SaveManager& Get();

    bool Save();
    bool Load();

private:
    SaveManager();

    std::string m_savePath;
};