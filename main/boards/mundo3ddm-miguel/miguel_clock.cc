#include "miguel_clock.h"
#include "settings.h"
#include <cmath>
#include <cstdio>

namespace {
constexpr double kPi = 3.14159265358979323846;
constexpr uint8_t kDigits[] = {0x3f,0x06,0x5b,0x4f,0x66,0x6d,0x7d,0x07,0x7f,0x6f};
void Visible(lv_obj_t* obj, bool show) {
    if (show) lv_obj_remove_flag(obj, LV_OBJ_FLAG_HIDDEN);
    else lv_obj_add_flag(obj, LV_OBJ_FLAG_HIDDEN);
}
void Color(lv_obj_t* obj, uint32_t color) {
    lv_obj_set_style_bg_color(obj, lv_color_hex(color), 0);
}
lv_obj_t* Shape(lv_obj_t* parent, int x, int y, int w, int h, uint32_t color, int radius) {
    auto* obj = lv_obj_create(parent);
    lv_obj_remove_style_all(obj);
    lv_obj_set_pos(obj, x, y);
    lv_obj_set_size(obj, w, h);
    Color(obj, color);
    lv_obj_set_style_bg_opa(obj, LV_OPA_COVER, 0);
    lv_obj_set_style_radius(obj, radius, 0);
    lv_obj_remove_flag(obj, LV_OBJ_FLAG_CLICKABLE);
    lv_obj_remove_flag(obj, LV_OBJ_FLAG_SCROLLABLE);
    return obj;
}
lv_obj_t* Label(lv_obj_t* parent, int y) {
    auto* obj = lv_label_create(parent);
    lv_obj_set_width(obj, 180);
    lv_obj_set_pos(obj, 30, y);
    lv_obj_set_style_text_align(obj, LV_TEXT_ALIGN_CENTER, 0);
    lv_obj_set_style_text_font(obj, LV_FONT_DEFAULT, 0);
    return obj;
}
}

void MiguelClock::Initialize(lv_obj_t* parent) {
    if (root_) return;
    LoadSettings();
    root_ = Shape(parent, 0, 0, 240, 240, 0x000000, 0);
    dial_ = Shape(root_, 4, 4, 232, 232, 0xFFFFFF, 116);
    for (int i = 0; i < 60; ++i) {
        const double angle = i * kPi / 30;
        const int size = i % 5 == 0 ? 7 : 3;
        const int x = 120 + int(std::lround(102 * std::sin(angle))) - size / 2;
        const int y = 120 - int(std::lround(102 * std::cos(angle))) - size / 2;
        marks_[i] = Shape(root_, x, y, size, size, 0x202020, size / 2);
    }
    for (int i = 0; i < 4; ++i) {
        const int x = 32 + i * 43 + (i >= 2 ? 11 : 0);
        const int y = 88;
        const int geometry[7][4] = {{4,0,29,6},{31,4,6,26},{31,34,6,26},
            {4,60,29,6},{0,34,6,26},{0,4,6,26},{4,30,29,6}};
        for (int j = 0; j < 7; ++j) {
            const auto& g = geometry[j];
            digit_[i][j] = Shape(root_, x+g[0], y+g[1], g[2], g[3], 0xFFFFFF, 2);
        }
    }
    colon_[0] = Shape(root_, 116, 104, 7, 7, 0xFFFFFF, 3);
    colon_[1] = Shape(root_, 116, 130, 7, 7, 0xFFFFFF, 3);
    title_ = Label(root_, 53);
    date_ = Label(root_, 174);
    BuildStyle();
    Visible(root_, false);
}

void MiguelClock::LoadSettings() {
    Settings settings("miguel_clock", false);
    night_enabled_ = settings.GetBool("night_on", true);
    const int start = settings.GetInt("night_start", 22);
    const int end = settings.GetInt("night_end", 6);
    if (start >= 0 && start < 24 && end >= 0 && end < 24 && start != end) {
        night_start_ = start;
        night_end_ = end;
    }
}

void MiguelClock::BuildStyle() {
    Color(root_, 0x03111F); Color(dial_, 0x03111F);
    lv_obj_set_style_border_width(dial_, 2, 0);
    lv_obj_set_style_border_color(dial_, lv_color_hex(0x0D84F7), 0);
    for (auto& digit : digit_) for (auto* segment : digit) Color(segment, 0x52D6FF);
    for (auto* c : colon_) Color(c, 0x0D84F7);
    lv_obj_set_style_text_color(title_, lv_color_hex(0x52D6FF), 0);
    lv_obj_set_style_text_color(date_, lv_color_hex(0xBAE6FD), 0);
}

void MiguelClock::Draw(const std::tm& local) {
    const int second_of_day = local.tm_hour*3600 + local.tm_min*60 + local.tm_sec;
    if (last_second_ == second_of_day) return;
    last_second_ = second_of_day;
    const int digits[] = {local.tm_hour/10, local.tm_hour%10, local.tm_min/10, local.tm_min%10};
    for (int i = 0; i < 4; ++i) for (int j = 0; j < 7; ++j)
        Visible(digit_[i][j], kDigits[digits[i]] & (1u << j));
    for (int i = 0; i < 60; ++i)
        Color(marks_[i], i <= local.tm_sec ? 0x20B9FF : 0x193548);
    static const char* days[] = {"DOMINGO","SEGUNDA-FEIRA","TERCA-FEIRA","QUARTA-FEIRA","QUINTA-FEIRA","SEXTA-FEIRA","SABADO"};
    lv_label_set_text(title_, days[local.tm_wday]);
    char date[24];
    std::snprintf(date, sizeof(date), "%02d/%02d/%04d", local.tm_mday, local.tm_mon+1, local.tm_year+1900);
    lv_label_set_text(date_, date);
}

bool MiguelClock::Update(uint32_t now, bool eligible) {
    if (!root_) return false;
    const std::time_t epoch = std::time(nullptr);
    std::tm local{};
    // Xiaozhi's OTA time already includes the backend-provided timezone offset.
    // Use its existing localtime convention; do not apply an extra Brazil offset.
    const bool valid = localtime_r(&epoch, &local) && local.tm_year >= 125;
    if (uint32_t(now - last_settings_read_) >= 5000) {
        LoadSettings();
        last_settings_read_ = now;
    }
    scheduled_night_ = valid && night_enabled_ && miguel_clock::Night(local.tm_hour, night_start_, night_end_);
    const bool requested = schedule_.Update(now, eligible, valid);
    const bool show = requested || (scheduled_night_ && eligible && valid);
    if (show != visible_) {
        Visible(root_, show);
        if (show) { last_second_ = -1; lv_obj_move_foreground(root_); }
        visible_ = show;
    }
    if (show) Draw(local);
    return show;
}
void MiguelClock::Reset() {
    if (root_) { lv_obj_delete(root_); root_ = nullptr; }
}
