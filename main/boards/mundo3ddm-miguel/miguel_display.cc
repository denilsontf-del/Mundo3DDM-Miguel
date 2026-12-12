#include "miguel_display.h"
#include "application.h"
#include "miguel_audio.h"
#include "miguel_lips.h"
#include <esp_random.h>
#include <cstring>

namespace {
lv_obj_t* Shape(lv_obj_t* parent, int x, int y, int w, int h,
                uint32_t rgb, int radius) {
    auto* obj = lv_obj_create(parent);
    lv_obj_remove_style_all(obj);
    lv_obj_set_size(obj, w, h);
    lv_obj_set_pos(obj, x, y);
    lv_obj_set_style_bg_color(obj, lv_color_hex(rgb), 0);
    lv_obj_set_style_bg_opa(obj, LV_OPA_COVER, 0);
    lv_obj_set_style_radius(obj, radius, 0);
    lv_obj_remove_flag(obj, LV_OBJ_FLAG_SCROLLABLE);
    lv_obj_remove_flag(obj, LV_OBJ_FLAG_CLICKABLE);
    return obj;
}
bool Visible(lv_obj_t* obj) {
    return obj && !lv_obj_has_flag(obj, LV_OBJ_FLAG_HIDDEN);
}
void Show(lv_obj_t* obj, bool show) {
    if (show) lv_obj_remove_flag(obj, LV_OBJ_FLAG_HIDDEN);
    else lv_obj_add_flag(obj, LV_OBJ_FLAG_HIDDEN);
}
bool Is(const char* value, const char* expected) {
    return value && std::strcmp(value, expected) == 0;
}
}

MiguelDisplay::~MiguelDisplay() {
    DisplayLockGuard lock(this);
    if (lock) {
        if (timer_) lv_timer_delete(timer_);
        clock_.Reset();
        portrait_.Reset();
        if (face_) lv_obj_delete(face_);
    }
}

void MiguelDisplay::SetupUI() {
    if (IsSetupUICalled()) return;
    SpiLcdDisplay::SetupUI();
    DisplayLockGuard lock(this);
    if (!lock || !display_) return;
    auto* screen = lv_display_get_screen_active(display_);
    face_ = Shape(screen, 0, 0, 240, 240, 0x080C15, 0);
    // A deliberately generic vector face with glasses, not the final portrait.
    Shape(face_, 27, 28, 186, 178, 0xC58E65, 88);
    Shape(face_, 37, 25, 166, 52, 0x241F21, 25);
    Shape(face_, 36, 76, 81, 61, 0x171A20, 16);
    Shape(face_, 123, 76, 81, 61, 0x171A20, 16);
    Shape(face_, 113, 97, 14, 7, 0x171A20, 3);
    for (int i = 0; i < 2; ++i) {
        const int x = 43 + i * 87;
        brows_[i] = Shape(face_, x + 8, 66, 57, 6, 0x352520, 3);
        eyes_[i] = Shape(face_, x, 83, 67, 47, 0xFFF9EF, 13);
        pupils_[i] = Shape(eyes_[i], 22, 8, 23, 30, 0x59351F, 12);
        Shape(pupils_[i], 7, 4, 8, 8, 0xFFFFFF, 4);
    }
    Shape(face_, 113, 131, 14, 12, 0xA66B49, 6);
    mouth_ = Shape(face_, 96, 158, 48, 6, 0x512C2C, 12);
    dot_ = Shape(face_, 61, 215, 8, 8, 0x64748B, 4);
    status_ = lv_label_create(face_);
    lv_obj_set_style_text_color(status_, lv_color_hex(0xE5E7EB), 0);
    lv_obj_set_style_text_font(status_, LV_FONT_DEFAULT, 0);
    lv_label_set_text(status_, "MIGUELITO");
    lv_obj_align(status_, LV_ALIGN_BOTTOM_MID, 5, -13);
    if (portrait_.Initialize(face_)) {
        Show(dot_, false);
        Show(status_, false);
        voice_ring_ = Shape(face_, 2, 2, 236, 236, 0x000000, 118);
        lv_obj_set_style_bg_opa(voice_ring_, LV_OPA_TRANSP, 0);
        lv_obj_set_style_border_width(voice_ring_, 3, 0);
        lv_obj_set_style_border_opa(voice_ring_, LV_OPA_COVER, 0);
        Show(voice_ring_, false);
    }
    lv_obj_add_flag(face_, LV_OBJ_FLAG_HIDDEN);
    next_blink_ = lv_tick_get() + 2000 + esp_random() % 2001;
    next_look_ = lv_tick_get() + 15000;
    clock_.Initialize(screen);
    timer_ = lv_timer_create(Tick, 40, this);
}

bool MiguelDisplay::SetEmotion(const char* emotion) {
    if (!emotion) return false;
    const bool native = SpiLcdDisplay::SetEmotion(emotion);
    DisplayLockGuard lock(this);
    if (!lock || !face_) return native;
    native_emotion_ = false;
    if (Is(emotion, "neutral") || Is(emotion, "robot_2")) mood_ = Mood::Neutral;
    else if (Is(emotion, "happy") || Is(emotion, "joyful") || Is(emotion, "laughing") || Is(emotion, "smile")) mood_ = Mood::Happy;
    else if (Is(emotion, "sad") || Is(emotion, "crying")) mood_ = Mood::Sad;
    else if (Is(emotion, "angry")) mood_ = Mood::Angry;
    else if (Is(emotion, "surprised")) mood_ = Mood::Surprise;
    else if (Is(emotion, "confused") || Is(emotion, "thinking")) mood_ = Mood::Confused;
    else {
        native_emotion_ = native; // preserve supported native emotions not yet mapped
        mood_ = Mood::Neutral;
        return native;
    }
    return native || (Application::GetInstance().GetDeviceState() == kDeviceStateIdle ||
        Application::GetInstance().GetDeviceState() == kDeviceStateListening ||
        Application::GetInstance().GetDeviceState() == kDeviceStateSpeaking);
}

void MiguelDisplay::SetChatMessage(const char* role, const char* content) {
    SpiLcdDisplay::SetChatMessage(role, content);
    if (Is(role, "system")) {
        DisplayLockGuard lock(this);
        if (lock) system_message_ = content ? content : "";
    }
}
void MiguelDisplay::ClearChatMessages() {
    SpiLcdDisplay::ClearChatMessages();
    DisplayLockGuard lock(this);
    if (lock) system_message_.clear();
}
void MiguelDisplay::RemoveChatMessage(const char* role, const char* content) {
    SpiLcdDisplay::RemoveChatMessage(role, content);
    if (Is(role, "system") && content) {
        DisplayLockGuard lock(this);
        if (lock && system_message_ == content) system_message_.clear();
    }
}

bool MiguelDisplay::RequestClock() {
    DisplayLockGuard lock(this);
    if (!lock || !face_) return false;
    clock_.Request(lv_tick_get());
    return true;
}

bool MiguelDisplay::SetClockOnly(bool enabled) {
    DisplayLockGuard lock(this);
    if (!lock || !face_) return false;
    clock_.SetPermanent(enabled);
    return true;
}

bool MiguelDisplay::SetSleeping(bool sleeping) {
    DisplayLockGuard lock(this);
    if (!lock || !face_) return false;
    clock_.SetSleeping(sleeping);
    return true;
}

bool MiguelDisplay::ApplyMotion(miguel_motion::Event event) {
    DisplayLockGuard lock(this);
    if (!lock || !face_) return false;
    using miguel_motion::Event;
    if (event == Event::Sleep || event == Event::Wake) {
        clock_.SetSleeping(event == Event::Sleep);
        motion_active_ = false;
        return true;
    }
    if (Application::GetInstance().GetDeviceState() != kDeviceStateIdle) return true;
    switch (event) {
        case Event::Happy: motion_mood_ = Mood::Happy; break;
        case Event::Confused: motion_mood_ = Mood::Confused; break;
        case Event::Surprise: motion_mood_ = Mood::Surprise; break;
        default: return true;
    }
    motion_active_ = true;
    motion_until_ = lv_tick_get() + 3000;
    return true;
}

bool MiguelDisplay::CanAnnounceBirthday() {
    DisplayLockGuard lock(this);
    return lock && face_ && !clock_.IsSleeping() && !clock_.IsPermanent() &&
        system_message_.empty() && !Visible(notification_label_) && !Visible(preview_image_);
}

void MiguelDisplay::Tick(lv_timer_t* timer) {
    auto* self = static_cast<MiguelDisplay*>(lv_timer_get_user_data(timer));
    self->Render(); // LVGL timer runs in the LVGL task, under its own lock.
}

void MiguelDisplay::Render() {
    const auto state = Application::GetInstance().GetDeviceState();
    const bool idle = state == kDeviceStateIdle;
    const bool listen = state == kDeviceStateListening;
    const bool speak = state == kDeviceStateSpeaking || state == kDeviceStateNotifying || Application::GetInstance().IsLocalGreetingPlaying();
    const int visual_state = speak ? int(kDeviceStateSpeaking) : int(state);
    if (motion_active_ && (!idle || int32_t(lv_tick_get()-motion_until_) >= 0)) motion_active_ = false;
    const Mood visible_mood = motion_active_ ? motion_mood_ : mood_;
    // Keep the native screens for setup, activation, upgrades, notifications,
    // system errors and image previews. No UI changes to any other board.
    const bool avatar_allowed = (idle || listen || speak) && !native_emotion_ &&
        system_message_.empty() && !Visible(notification_label_) &&
        !Visible(low_battery_popup_) && !Visible(preview_image_);
    const bool clock_show = clock_.Update(lv_tick_get(), avatar_allowed && idle);
    const bool show = avatar_allowed && !clock_show;
    if (show != shown_) {
        shown_ = show;
        Show(face_, show);
        if (show) lv_obj_move_foreground(face_);
    }
    if (!show) {
        lip_level_ = 0;
        return;
    }
    const uint32_t level = speak ? MiguelAudioCodec::PlaybackLevel() : 0;
    // Silence and state transitions close the mouth, not a perpetual timer.
    lip_level_ = level ? miguel_lips::Smooth(lip_level_, level) : 0;
    const int pose = miguel_lips::Pose(lip_level_);
    const uint32_t now = lv_tick_get();
    if (!blinking_ && int32_t(now - next_blink_) >= 0) {
        blinking_ = true;
        blink_start_ = now;
    }
    if (blinking_ && uint32_t(now - blink_start_) >= 140) {
        blinking_ = false;
        next_blink_ = now + 2000 + esp_random() % 2001;
    }
    if (portrait_.Active()) {
        unsigned expression = 0;
        switch (visible_mood) {
            case Mood::Happy: expression = 1; break;
            case Mood::Angry: expression = 2; break;
            case Mood::Surprise: expression = 3; break;
            case Mood::Confused: expression = 4; break;
            default: break;
        }
        // Stable idle expression, with brief side glances only.
        if (!idle || expression != 0) {
            looking_ = false;
            next_look_ = now + 15000;
        } else if (!looking_ && int32_t(now - next_look_) >= 0) {
            looking_ = true;
            look_start_ = now;
            look_right_ = !look_right_;
        }
        if (looking_ && uint32_t(now - look_start_) >= 1200) {
            looking_ = false;
            next_look_ = now + 15000;
        }
        if (looking_) expression = look_right_ ? 8 : 7;
        // Existing mouth patches match the neutral and happy portraits only.
        const int mouth_pose = speak && expression <= 1 ? pose : -1;
        portrait_.Render(expression, blinking_, mouth_pose);
        if (last_state_ != visual_state) {
            Show(voice_ring_, speak || listen);
            lv_obj_set_style_border_color(voice_ring_,
                lv_color_hex(speak ? 0x22C55E : 0x38BDF8), 0);
            last_state_ = visual_state;
        }
        return;
    }
    const int mood = static_cast<int>(visible_mood);
    if (last_blink_ != int(blinking_) || last_mood_ != mood) {
        const int height = blinking_ ? 5 : visible_mood == Mood::Happy ? 33 : 47;
        for (int i = 0; i < 2; ++i) {
            lv_obj_set_height(eyes_[i], height);
            lv_obj_set_y(eyes_[i], 83 + (47 - height) / 2);
            Show(pupils_[i], !blinking_);
            lv_obj_set_y(pupils_[i], visible_mood == Mood::Happy ? 2 : 8);
            lv_obj_set_height(brows_[i], visible_mood == Mood::Angry ? 9 : 6);
            lv_obj_set_y(brows_[i], visible_mood == Mood::Surprise ? 59 : (visible_mood == Mood::Confused && i == 0 ? 61 : 66));
        }
        last_blink_ = int(blinking_);
        last_mood_ = mood;
    }
    // Generic fallback uses the same PCM envelope.
    const int mouth_height = speak && pose >= 0 ? 8 + pose * 5 :
        visible_mood == Mood::Surprise ? 24 : visible_mood == Mood::Happy ? 14 : 6;
    if (mouth_height != last_mouth_) {
        lv_obj_set_height(mouth_, mouth_height);
        lv_obj_set_y(mouth_, 164 - mouth_height / 2);
        last_mouth_ = mouth_height;
    }
    if (last_state_ != visual_state) {
        lv_label_set_text(status_, speak ? "FALANDO" : listen ? "OUVINDO" : "MIGUELITO");
        lv_obj_set_style_bg_color(dot_, lv_color_hex(speak ? 0x22C55E : listen ? 0x38BDF8 : 0x64748B), 0);
        last_state_ = visual_state;
    }
}
