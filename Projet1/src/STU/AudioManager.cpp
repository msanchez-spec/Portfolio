#include "AudioManager.h"
#include <iostream>

AudioManager& AudioManager::Get()
{
    static AudioManager instance;
    return instance;
}

AudioManager::AudioManager()
{
    m_currentMusic = nullptr;
}

AudioManager::~AudioManager()
{
    StopMusic();
    StopAllSoundEffects();

    for (auto& pair : m_sfxCache)
        Mix_FreeChunk(pair.second);

    m_sfxCache.clear();
}

void AudioManager::PlayMusic(const std::string& path, int loops)
{
    if (m_currentMusic && m_currentMusicPath == path)
        return;

    StopMusic();

    m_currentMusic = Mix_LoadMUS(path.c_str());
    if (!m_currentMusic)
    {
        std::cout << "Erreur Mix_LoadMUS: " << Mix_GetError() << std::endl;
        return;
    }

    m_currentMusicPath = path;
    Mix_PlayMusic(m_currentMusic, loops);
}

void AudioManager::StopMusic()
{
    if (m_currentMusic)
    {
        Mix_HaltMusic();
        Mix_FreeMusic(m_currentMusic);
        m_currentMusic = nullptr;
        m_currentMusicPath.clear();
    }
}

void AudioManager::SetMusicVolume(int volume)
{
    Mix_VolumeMusic(volume); 
}

void AudioManager::PlaySoundEffect(const std::string& path, int volume)
{
    Mix_Chunk* chunk = nullptr;

    // Cache : on charge une seule fois
    if (m_sfxCache.count(path) == 0)
    {
        chunk = Mix_LoadWAV(path.c_str());
        if (!chunk)
        {
            std::cout << "Erreur Mix_LoadWAV: " << Mix_GetError() << std::endl;
            return;
        }
        m_sfxCache[path] = chunk;
    }
    else
    {
        chunk = m_sfxCache[path];
    }

    Mix_VolumeChunk(chunk, volume);

    Mix_PlayChannel(-1, chunk, 0);
}

void AudioManager::StopAllSoundEffects()
{
    Mix_HaltChannel(-1);
}


