#pragma once

class ProgressManager
{
public:
    static ProgressManager& Get();

    void Reset();

    void UnlockLevel(int level);
    bool IsLevelUnlocked(int level) const;

    int GetMaxUnlockedLevel() const;

private:
    ProgressManager();
    int m_maxUnlockedLevel;
};
