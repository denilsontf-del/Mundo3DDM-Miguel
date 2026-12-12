#include "miguel_audio.h"
#include "miguel_lips.h"
#include <atomic>
#include <esp_timer.h>

namespace {
std::atomic<uint32_t> amplitude{0};
std::atomic<uint32_t> measured_ms{0};
uint32_t NowMs() { return uint32_t(esp_timer_get_time() / 1000); }
void Publish(uint32_t level) {
    amplitude.store(level, std::memory_order_relaxed);
    measured_ms.store(NowMs(), std::memory_order_release);
}
}

int MiguelAudioCodec::Write(const int16_t* data, int samples) {
    if (!data || samples <= 0) {
        Publish(0);
        return 0;
    }
    // Keep the existing I2S path unchanged: one measurement per PCM write.
    // No drawing, dynamic allocation, or logging from the meter.
    Publish(miguel_lips::MeanMagnitude(data, static_cast<size_t>(samples)));
    const int written = NoAudioCodecSimplex::Write(data, samples);
    if (written <= 0) Publish(0);
    return written;
}

void MiguelAudioCodec::EnableOutput(bool enable) {
    if (!enable) Publish(0);
    NoAudioCodecSimplex::EnableOutput(enable);
}
uint32_t MiguelAudioCodec::PlaybackLevel() {
    const uint32_t stamp = measured_ms.load(std::memory_order_acquire);
    return miguel_lips::FreshLevel(amplitude.load(std::memory_order_relaxed), stamp, NowMs());
}
