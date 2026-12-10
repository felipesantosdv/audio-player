#include "audio.hpp"

#include <filesystem>
#include <stdexcept>

Audio::Audio() {
    if (ma_engine_init(nullptr, &mEngine) != MA_SUCCESS) {
        throw std::runtime_error("Could not initialize ma_engine");
    }
}

Audio::~Audio() {
    unload();
    ma_engine_uninit(&mEngine);
}

bool Audio::load(const std::string &path) {
    unload();
    if (ma_sound_init_from_file(&mEngine, path.c_str(), MA_SOUND_FLAG_STREAM, nullptr, nullptr, &mSound) !=
        MA_SUCCESS) {
        return false;
    }

    mLoaded = true;
    mFileName = std::filesystem::path(path).filename().string();
    ma_sound_set_volume(&mSound, mVolume);
    ma_sound_start(&mSound);

    return true;
}

void Audio::unload() {
    ma_sound_uninit(&mSound);
    mLoaded = false;
}

void Audio::play() {
    if (mLoaded) ma_sound_start(&mSound);
}

void Audio::pause() {
    if (mLoaded) ma_sound_stop(&mSound);
}

void Audio::stop() {
    if (mLoaded) {
        ma_sound_stop(&mSound);
        ma_sound_seek_to_pcm_frame(&mSound, 0);
    }
}

bool Audio::isLoaded() const {
    return mLoaded;
}

bool Audio::isPlaying() const {
    return mLoaded && ma_sound_is_playing(&mSound);
}

float Audio::getDuration() {
    float s { };
    if (mLoaded) {
        ma_sound_get_length_in_seconds(&mSound, &s);
    }

    return s;
}

float Audio::getPosition() {
    float s { };
    if (mLoaded) {
        ma_sound_get_cursor_in_seconds(&mSound, &s);
    }

    return s;
}

void Audio::goTo(float seconds) {
    if (mLoaded) {
        ma_sound_seek_to_pcm_frame(&mSound, static_cast<ma_uint64>(seconds * ma_engine_get_sample_rate(&mEngine)));
    }
}

void Audio::setVolume(float v) {
    mVolume = v;
    if (mLoaded) {
        ma_sound_set_volume(&mSound, v);
    }
}

float Audio::getVolume() const {
    return mVolume;
}

const std::string &Audio::getFileName() const {
    return mFileName;
}
