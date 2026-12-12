#pragma once
#include <cstddef>
#include <cstdint>

namespace miguel_lips {
// Mean absolute amplitude of the decoded PCM, before hardware volume scaling.
// int32_t conversion avoids overflow for the signed 16-bit minimum.
inline uint32_t MeanMagnitude(const int16_t* data, size_t count) {
    if (!data || !count) return 0;
    uint64_t sum = 0;
    for (size_t i = 0; i < count; ++i) {
        const int32_t v = data[i];
        sum += uint32_t(v < 0 ? -v : v);
    }
    return uint32_t(sum / count);
}
inline uint32_t FreshLevel(uint32_t level, uint32_t stamp_ms, uint32_t now_ms) {
    // Unsigned subtraction is safe across the millisecond tick wrap.
    return uint32_t(now_ms - stamp_ms) <= 160 ? level : 0;
}
inline uint32_t Smooth(uint32_t previous, uint32_t input) {
    // Fast attack, gentle release; actual thresholds need acoustic calibration.
    return input >= previous ? (previous + 3 * input) / 4 :
                              (2 * previous + input) / 3;
}
inline int Pose(uint32_t level) {
    // -1 restores the original expression, including its natural closed mouth.
    if (level < 180) return -1;
    if (level < 450) return 0;
    if (level < 950) return 1;
    if (level < 1900) return 2;
    if (level < 3800) return 3;
    return 4;
}
}
