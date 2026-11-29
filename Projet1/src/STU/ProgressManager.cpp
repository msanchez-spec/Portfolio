 #include "ProgressManager.h"

ProgressManager& ProgressManager::Get()
{
    static ProgressManager instance;
    return instance;
}

ProgressManager::ProgressManager()
{
    m_maxUnlockedLevel = 1; 
}

void ProgressManager::Reset()
{
    m_maxUnlockedLevel = 1;
}

void ProgressManager::UnlockLevel(int level)
{
    if (level > m_maxUnlockedLevel)
        m_maxUnlockedLevel = level;
}

bool ProgressManager::IsLevelUnlocked(int level) const
{
    return level <= m_maxUnlockedLevel;
}

int ProgressManager::GetMaxUnlockedLevel() const
{
    return m_maxUnlockedLevel;
}
