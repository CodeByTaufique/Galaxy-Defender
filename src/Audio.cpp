#include "Audio.h"

AudioManager::AudioManager() : initialized(false), isMuted(false)
{
}

AudioManager::~AudioManager()
{
    shutdown();
}

bool AudioManager::init()
{
    // STUB: initialize OpenAL device/context here when audio is added.
    initialized = true;
    return true;
}

void AudioManager::shutdown()
{
    initialized = false;
}

bool AudioManager::loadSound(const std::string& /*name*/, const std::string& /*path*/)
{
    // STUB: decode a WAV/OGG file and upload PCM data into an AL buffer.
    return false;
}

void AudioManager::playSound(const std::string& /*name*/, float /*volume*/) const
{
    // STUB: no-op until OpenAL sources are wired up.
}

void AudioManager::playMusic(const std::string& /*path*/, bool /*loop*/)
{
    // STUB: stream background music through a dedicated AL source.
}

void AudioManager::stopMusic()
{
    // STUB
}

void AudioManager::setMusicVolume(float /*volume*/)
{
    // STUB
}
