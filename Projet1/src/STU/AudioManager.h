#pragma once
#include <string>
#include <map>
#include "SDL_mixer.h"

class AudioManager
{
public:
    static AudioManager& Get();

    void PlayMusic(const std::string& path, int loops = -1);
    void StopMusic();
    void SetMusicVolume(int volume); // de 0 a 128

    void PlaySoundEffect(const std::string& path, int volume = 128);
    void StopAllSoundEffects();

private:
    AudioManager();
    ~AudioManager();

    Mix_Music* m_currentMusic;
    std::string m_currentMusicPath;

    std::map<std::string, Mix_Chunk*> m_sfxCache;
};
