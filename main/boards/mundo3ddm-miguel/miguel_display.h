#pragma once
#include "display/lcd_display.h"
#include <cstdint>
#include "miguel_portrait.h"
#include "miguel_clock.h"
#include "miguel_motion.h"

// Original placeholder artwork; no personal portrait is stored in this public fork.
class MiguelDisplay final : public SpiLcdDisplay {
public:
    using SpiLcdDisplay::SpiLcdDisplay;
    ~MiguelDisplay() override;
    void SetupUI() override;
    // Commands shared by MCP and future local motion/mobile input.
    bool RequestClock();
    bool SetClockOnly(bool enabled);
    bool SetSleeping(bool sleeping);
    bool CanAnnounceBirthday();
    bool ApplyMotion(miguel_motion::Event event);
    bool SetEmotion(const char* emotion) override;
    void SetChatMessage(const char* role, const char* content) override;
    void ClearChatMessages() override;
    void RemoveChatMessage(const char* role, const char* content) override;
private:
    enum class Mood { Neutral, Happy, Sad, Angry, Surprise, Confused };
    lv_obj_t* face_ = nullptr;
    lv_obj_t* eyes_[2] = {};
    lv_obj_t* pupils_[2] = {};
    lv_obj_t* brows_[2] = {};
    lv_obj_t* mouth_ = nullptr;
    lv_obj_t* status_ = nullptr;
    lv_obj_t* dot_ = nullptr;
    lv_timer_t* timer_ = nullptr;
    MiguelPortrait portrait_;
    MiguelClock clock_;
    lv_obj_t* voice_ring_ = nullptr;
    uint32_t next_look_ = 0;
    uint32_t look_start_ = 0;
    bool looking_ = false;
    bool look_right_ = false;
    Mood mood_ = Mood::Neutral;
    Mood motion_mood_ = Mood::Neutral;
    uint32_t motion_until_ = 0;
    bool motion_active_ = false;
    bool native_emotion_ = false;
    std::string system_message_;
    uint32_t next_blink_ = 0;
    uint32_t blink_start_ = 0;
    bool blinking_ = false;
    bool shown_ = false;
    int last_state_ = -1;
    int last_mood_ = -1;
    int last_mouth_ = -1;
    uint32_t lip_level_ = 0;
    int last_blink_ = -1;
    static void Tick(lv_timer_t* timer);
    void Render();
};
