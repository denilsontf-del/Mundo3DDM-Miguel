#pragma once
#include "codecs/no_audio_codec.h"
#include <cstdint>

// Board-local PCM meter; does not change the common audio service or other boards.
class MiguelAudioCodec final : public NoAudioCodecSimplex {
public:
    using NoAudioCodecSimplex::NoAudioCodecSimplex;
    void EnableOutput(bool enable) override;
    static uint32_t PlaybackLevel();
protected:
    int Write(const int16_t* data, int samples) override;
};
