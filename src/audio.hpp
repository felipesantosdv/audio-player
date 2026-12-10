#pragma once

#include <string>

#include "miniaudio.h"

class Audio {
   public:
    Audio();
    ~Audio();

    bool load(const std::string &path);
    void play();
    void pause();
    void stop();

    bool isPlaying() const;
    bool isLoaded() const;

    float getDuration();
    float getPosition();
    void goTo(float seconds);

    void setVolume(float v);
    float getVolume() const;

    const std::string &getFileName() const;

   private:
    ma_engine mEngine;
    ma_sound mSound;
    float mVolume { 1.0f };
    bool mLoaded { false };
    std::string mFileName;

    void unload();
};
