#ifndef SOUND_MANAGER_H
#define SOUND_MANAGER_H

#include <string>
#include <unordered_set>
#include <vector>

class SoundManager
{
public:
    static SoundManager& getInstance();

    void playMusic(const char* path, bool loop = true);
    void stopMusic();
    void playSfx(const char* path);
    void setVolume(float volume);

private:
    SoundManager();
    SoundManager(const SoundManager&) = delete;
    SoundManager& operator=(const SoundManager&) = delete;

    bool hasAudioFile(const char* path);

    int _musicId;
    float _volume = 1.0f;
    std::vector<int> _sfxIds;
    std::unordered_set<std::string> _missingPaths;
};

#endif
