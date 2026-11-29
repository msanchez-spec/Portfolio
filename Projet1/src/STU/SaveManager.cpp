#include "SaveManager.h"
#include "ProgressManager.h"
#include <cstdio>
#include <cstring>

SaveManager& SaveManager::Get()
{
    static SaveManager instance;
    return instance;
}

SaveManager::SaveManager() 
{
    m_savePath = "../../Save/save.txt";
}

bool SaveManager::Save()
{
    FILE* file = nullptr;

    if (fopen_s(&file, m_savePath.c_str(), "w") != 0 || file == nullptr)
        return false;

    ProgressManager& pm = ProgressManager::Get();

    fprintf(file, MAX_LEVEL_KEY "%d\n", pm.GetMaxUnlockedLevel());

    fclose(file);
    return true;
}

bool SaveManager::Load()
{
    FILE* file = nullptr;

    if (fopen_s(&file, m_savePath.c_str(), "r") != 0 || file == nullptr)
        return false;

    ProgressManager& pm = ProgressManager::Get();
    pm.Reset();

    char line[256];

    while (fgets(line, sizeof(line), file))
    {
        if (strncmp(line, MAX_LEVEL_KEY, 10) == 0)
        {
            int level = atoi(line + strlen(MAX_LEVEL_KEY));
            if (level <= 1)
            {
                fclose(file);
                return false;
            }
            pm.UnlockLevel(level);
        }
    }

    fclose(file);
    return true;
}
