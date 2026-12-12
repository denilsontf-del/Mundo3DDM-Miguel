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
    void Request(uint32_t now) {
        pending_ = true;
        requested_at_ = now;
        temporary_ = false;
    }
    void SetPermanent(bool enabled) {
        permanent_ = enabled;
        pending_ = false;
        temporary_ = false;
    }
    bool IsSleeping() const { return sleeping_; }
    bool IsPermanent() const { return permanent_; }
    void SetSleeping(bool sleeping) {
        sleeping_ = sleeping;
        pending_ = false;
        temporary_ = false;
    }
    bool Update(uint32_t now, bool eligible, bool valid_time) {
        // Never display the clock on a periodic timer.
        if (pending_ && uint32_t(now - requested_at_) >= 60000) pending_ = false;
        if (!eligible || !valid_time) {
            temporary_ = false;
            return false;
        }
        if (sleeping_ || permanent_) {
            pending_ = false;
            temporary_ = false;
            return true;
        }
        if (pending_) {
            pending_ = false;
            temporary_ = true;
            shown_at_ = now;
        }
        if (temporary_ && uint32_t(now - shown_at_) >= 10000) temporary_ = false;
        return temporary_;
    }
private:
    bool permanent_ = false;
    bool sleeping_ = false;
    bool pending_ = false;
    bool temporary_ = false;
    uint32_t requested_at_ = 0;
    uint32_t shown_at_ = 0;
};
}
