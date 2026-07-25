#pragma once
#include <string>

// ---------------------------------------------------------------------------
// Audio.h
// STUB: sound is not wired up in this pass. All methods are safe no-ops so
// gameplay code (Game.cpp etc.) can call them now and get real audio later
// without changing call sites.
//
// Planned backend: OpenAL. Typical future usage:
//
//   AudioManager audio;
//   audio.init();
//   audio.loadSound("shoot", "assets/sounds/shoot.wav");
//   audio.playSound("shoot");
//   audio.playMusic("assets/sounds/menu_theme.ogg", true);
// ---------------------------------------------------------------------------

class AudioManager
{
public:
    AudioManager();
    ~AudioManager();

    bool init();
    void shutdown();

    bool loadSound(const std::string& name, const std::string& path);
    void playSound(const std::string& name, float volume = 1.0f) const;

    void playMusic(const std::string& path, bool loop = true);
    void stopMusic();
    void setMusicVolume(float volume);

    void setMuted(bool muted) { isMuted = muted; }
    bool getMuted() const { return isMuted; }

private:
    bool initialized;
    bool isMuted;
};
