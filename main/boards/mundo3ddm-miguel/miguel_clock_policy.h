#pragma once
#include <cstdint>
namespace miguel_clock {
enum class Style : int { ClassicRed, NeonBlue, SportRed, BlackWhite };
inline Style ValidStyle(int value, Style fallback) {
    return value >= 0 && value <= 3 ? static_cast<Style>(value) : fallback;
}
inline bool Night(int hour, int start, int end) {
    if (hour < 0 || hour > 23 || start < 0 || start > 23 || end < 0 || end > 23 || start == end) return false;
    return start < end ? hour >= start && hour < end : hour >= start || hour < end;
}
class Schedule {
public:
    bool Update(uint32_t now, bool eligible, bool valid_time) {
        if (!initialized_) {
            initialized_ = true;
            last_start_ = now;
        }
        if (!eligible || !valid_time) {
            showing_ = false;
            return false;
        }
        if (showing_ && uint32_t(now - last_start_) >= 10000) showing_ = false;
        if (!showing_ && uint32_t(now - last_start_) >= 300000) {
            last_start_ = now;
            showing_ = true;
        }
        return showing_;
    }
private:
    bool initialized_ = false;
    bool showing_ = false;
    uint32_t last_start_ = 0;
};
}
