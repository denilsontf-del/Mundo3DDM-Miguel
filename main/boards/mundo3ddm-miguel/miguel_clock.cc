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
bool Analog(miguel_clock::Style style) {
    return style == miguel_clock::Style::ClassicRed || style == miguel_clock::Style::BlackWhite;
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
    for (int i = 0; i < 3; ++i) {
        hands_[i] = lv_line_create(root_);
        lv_obj_set_pos(hands_[i], 0, 0);
        lv_obj_set_style_line_width(hands_[i], i == 0 ? 7 : i == 1 ? 4 : 2, 0);
        lv_obj_set_style_line_rounded(hands_[i], true, 0);
        hand_points_[i][0] = {120,120};
        hand_points_[i][1] = {120,120};
        lv_line_set_points(hands_[i], hand_points_[i], 2);
    }
    hub_ = Shape(root_, 115, 115, 10, 10, 0xD62432, 5);
    title_ = Label(root_, 53);
    date_ = Label(root_, 174);
    Visible(root_, false);
}

void MiguelClock::LoadSettings() {
    const auto old_day=day_, old_night=night_;
    const int old_start=night_start_, old_end=night_end_, old_color=number_color_;
    Settings settings("miguel_clock", false);
    day_ = miguel_clock::ValidStyle(settings.GetInt("day", 0), miguel_clock::Style::ClassicRed);
    night_ = miguel_clock::ValidStyle(settings.GetInt("night", 3), miguel_clock::Style::BlackWhite);
    const int start = settings.GetInt("night_start", 21);
    const int end = settings.GetInt("night_end", 6);
    if (start >= 0 && start < 24 && end >= 0 && end < 24 && start != end) {
        night_start_ = start; night_end_ = end;
    }
    number_color_ = settings.GetInt("number_color", -1);
    if(old_day!=day_ || old_night!=night_ || old_start!=night_start_ || old_end!=night_end_ || old_color!=number_color_) last_style_=-1;
}

void MiguelClock::BuildStyle(miguel_clock::Style style) {
    const bool analog = Analog(style);
    const bool classic = style == miguel_clock::Style::ClassicRed;
    const bool neon = style == miguel_clock::Style::NeonBlue;
    const bool sport = style == miguel_clock::Style::SportRed;
    const uint32_t bg = classic ? 0xF7F7F4 : neon ? 0x03111F : 0x090909;
    const uint32_t fg = classic ? 0x171717 : neon ? 0x52D6FF : 0xF4F4F4;
    const uint32_t accent = neon ? 0x0D84F7 : 0xE52938;
    const uint32_t digits = number_color_ >= 0 && number_color_ <= 0xFFFFFF
        ? uint32_t(number_color_) : fg;
    Color(root_, bg); Color(dial_, bg);
    lv_obj_set_style_border_width(dial_, classic ? 3 : 2, 0);
    lv_obj_set_style_border_color(dial_, lv_color_hex(style == miguel_clock::Style::BlackWhite ? 0xEEEEEE : accent), 0);
    for (int i = 0; i < 60; ++i) {
        Color(marks_[i], i % 5 == 0 ? (analog ? digits : accent) : (analog ? fg : 0x263540));
        Visible(marks_[i], analog || neon || (sport && i % 5 == 0));
    }
    for (int i = 0; i < 4; ++i) for (int j = 0; j < 7; ++j) {
        Color(digit_[i][j], digits);
        Visible(digit_[i][j], !analog);
    }
    for (auto* c : colon_) { Color(c, accent); Visible(c, !analog); }
    for (int i = 0; i < 3; ++i) {
        lv_obj_set_style_line_color(hands_[i], lv_color_hex(i == 2 || classic ? accent : fg), 0);
        Visible(hands_[i], analog);
    }
    Color(hub_, accent); Visible(hub_, analog);
    lv_obj_set_style_text_color(title_, lv_color_hex(accent), 0);
    lv_obj_set_style_text_color(date_, lv_color_hex(fg), 0);
    // Style names are not displayed on the actual watch face.
    lv_label_set_text(title_, sport ? "24 H" : "");
    Visible(title_, sport);
    Visible(date_, true);
    last_style_ = int(style);
    last_second_ = -1;
}

void MiguelClock::Draw(const std::tm& local, miguel_clock::Style style) {
    if (last_style_ != int(style)) BuildStyle(style);
    const int second_of_day = local.tm_hour*3600 + local.tm_min*60 + local.tm_sec;
    if (last_second_ == second_of_day) return;
    last_second_ = second_of_day;
    if (Analog(style)) {
        const double turns[3] = {(local.tm_hour%12 + local.tm_min/60.0)/12.0,
            (local.tm_min + local.tm_sec/60.0)/60.0, local.tm_sec/60.0};
        const int lengths[] = {55, 79, 89};
        for (int i = 0; i < 3; ++i) {
            const double a = turns[i] * 2 * kPi;
            hand_points_[i][1].x = 120 + std::lround(lengths[i]*std::sin(a));
            hand_points_[i][1].y = 120 - std::lround(lengths[i]*std::cos(a));
            lv_line_set_points(hands_[i], hand_points_[i], 2);
            lv_obj_invalidate(hands_[i]);
        }
    } else {
        const int digits[] = {local.tm_hour/10, local.tm_hour%10, local.tm_min/10, local.tm_min%10};
        for (int i = 0; i < 4; ++i) for (int j = 0; j < 7; ++j)
            Visible(digit_[i][j], kDigits[digits[i]] & (1u << j));
        if (style == miguel_clock::Style::NeonBlue) {
            for (int i = 0; i < 60; ++i)
                Color(marks_[i], i <= local.tm_sec ? 0x20B9FF : 0x193548);
        }
    }
    static const char* days[] = {"DOM","SEG","TER","QUA","QUI","SEX","SAB"};
    char date[32];
    std::snprintf(date, sizeof(date), "%s  %02d/%02d", days[local.tm_wday], local.tm_mday, local.tm_mon+1);
    lv_label_set_text(date_, date);
}

bool MiguelClock::Update(uint32_t now, bool eligible) {
    if (!root_) return false;
    const std::time_t epoch = std::time(nullptr);
    std::tm local{};
    // Xiaozhi's OTA time already includes the backend-provided timezone offset.
    // Use its existing localtime convention; do not apply an extra Brazil offset.
    const bool valid = localtime_r(&epoch, &local) && local.tm_year >= 125;
    const bool show = schedule_.Update(now, eligible, valid);
    if (show != visible_) {
        Visible(root_, show);
        if (show) { LoadSettings(); lv_obj_move_foreground(root_); }
        visible_ = show;
    }
    if (show) Draw(local, miguel_clock::Night(local.tm_hour, night_start_, night_end_) ? night_ : day_);
    return show;
}
void MiguelClock::Reset() {
    if (root_) { lv_obj_delete(root_); root_ = nullptr; }
}
