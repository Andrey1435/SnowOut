#include "SoundManager.h"
#include "audio/include/AudioEngine.h"
#include "base/ccMacros.h"
#include "math/Vec2.h"
#include "platform/CCFileUtils.h"
#include <algorithm>

#ifdef ERROR
#undef ERROR
#endif

using cocos2d::experimental::AudioEngine;

SoundManager::SoundManager() : _musicId(AudioEngine::INVALID_AUDIO_ID)
{
}

SoundManager& SoundManager::getInstance()
{
    static SoundManager instance;
    return instance;
}

bool SoundManager::hasAudioFile(const char* path)
{
    if (!path || !*path) return false;
    auto files = cocos2d::FileUtils::getInstance();
    const bool notify = files->isPopupNotify();
    files->setPopupNotify(false);
    const bool exists = files->isFileExist(path);
    files->setPopupNotify(notify);
    if (exists) return true;
    if (_missingPaths.emplace(path).second) CCLOG("Missing audio: %s", path);
    return false;
}

void SoundManager::playMusic(const char* path, bool loop)
{
    if (!hasAudioFile(path)) return;
    stopMusic();
    _musicId = AudioEngine::play2d(path, loop, _volume);
}

void SoundManager::stopMusic()
{
    if (_musicId == AudioEngine::INVALID_AUDIO_ID) return;
    AudioEngine::stop(_musicId);
    _musicId = AudioEngine::INVALID_AUDIO_ID;
}

void SoundManager::playSfx(const char* path)
{
    if (!hasAudioFile(path)) return;
    const auto finished = [](int id) {
        return AudioEngine::getState(id) == AudioEngine::AudioState::ERROR;
    };
    _sfxIds.erase(std::remove_if(_sfxIds.begin(), _sfxIds.end(), finished), _sfxIds.end());

    const int id = AudioEngine::play2d(path, false, _volume);
    if (id != AudioEngine::INVALID_AUDIO_ID) _sfxIds.push_back(id);
}

void SoundManager::setVolume(float volume)
{
    _volume = cocos2d::clampf(volume, 0.0f, 1.0f);
    if (_musicId != AudioEngine::INVALID_AUDIO_ID) AudioEngine::setVolume(_musicId, _volume);
    for (int id : _sfxIds) AudioEngine::setVolume(id, _volume);
}
