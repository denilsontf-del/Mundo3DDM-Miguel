#pragma once
#include <cmath>
#include <cstdint>

namespace miguel_motion {
enum class Event { None, Sleep, Wake, Happy, Confused, Surprise };
enum class Posture { Unknown, Upright, Lying, Side, Inverted };
struct Sample { float x, y, z, gx, gy, gz; };
class Detector {
public:
    Event Update(const Sample& s, uint32_t now) {
        const float norm = std::sqrt(s.x*s.x+s.y*s.y+s.z*s.z);
        const float speed = std::sqrt(s.gx*s.gx+s.gy*s.gy+s.gz*s.gz);
        const bool stationary = norm >= 0.8f && norm <= 1.2f && speed < 25.f;
        Posture p = Posture::Unknown;
        if (stationary) {
            if (s.y > 0.75f) p = Posture::Upright;
            else if (s.y < -0.75f) p = Posture::Inverted;
            else if (std::fabs(s.z) > 0.8f && std::fabs(s.y) < 0.45f) p = Posture::Lying;
            else if (std::fabs(s.x) > 0.8f && std::fabs(s.y) < 0.45f) p = Posture::Side;
        }
        if (p != candidate_) { candidate_ = p; since_ = now; }
        if (p != Posture::Unknown && p != stable_ && uint32_t(now-since_) >= 800) {
            const auto prior = stable_;
            stable_ = p;
            fast_ = gentle_ = 0;
            last_event_ = now;
            if (p == Posture::Lying) { asleep_ = true; return Event::Sleep; }
            if (p == Posture::Upright && asleep_) { asleep_ = false; return Event::Wake; }
            if (!asleep_ && prior != Posture::Unknown &&
                (p == Posture::Side || p == Posture::Inverted)) return Event::Surprise;
        }
        if (stable_ != Posture::Upright || asleep_ || uint32_t(now-last_event_) < 2500) {
            fast_ = gentle_ = 0; return Event::None;
        }
        const bool rapid = speed > 160.f || std::fabs(norm-1.f) > 0.40f;
        const bool mild = !rapid && speed > 35.f && speed < 100.f &&
                          std::fabs(norm-1.f) < 0.25f;
        fast_ = rapid ? fast_ + 1 : 0;
        gentle_ = mild ? gentle_ + 1 : 0;
        if (fast_ >= 3 || gentle_ >= 8) {
            const auto event = fast_ >= 3 ? Event::Confused : Event::Happy;
            fast_ = gentle_ = 0;
            last_event_ = now;
            return event;
        }
        return Event::None;
    }
    void MissingSample() { candidate_ = Posture::Unknown; fast_ = gentle_ = 0; }
private:
    Posture candidate_ = Posture::Unknown;
    Posture stable_ = Posture::Unknown;
    bool asleep_ = false;
    uint32_t since_ = 0, last_event_ = 0;
    int fast_ = 0, gentle_ = 0;
};
}
