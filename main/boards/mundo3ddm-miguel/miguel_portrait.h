#pragma once
#include <lvgl.h>
#include <cstdint>

// RGB565 little-endian rectangles, pre-scaled to the 240x240 screen.
struct MiguelPatch {
    uint16_t x, y, w, h;
    const uint8_t* pixels;
};
struct MiguelPortraitPack {
    MiguelPatch base;
    MiguelPatch moods[9]; // normal, happy, angry, surprise, confused, asleep, wink, left, right
    MiguelPatch blinks[9];
    MiguelPatch mouths[2][5]; // neutral/happy, five poses
};
class MiguelPortrait {
public:
    bool Initialize(lv_obj_t* parent);
    bool Active() const { return image_ != nullptr; }
    void Render(unsigned mood, bool blink, int mouth_pose);
    void Reset(); // call under LVGL lock, before deleting parent
private:
    const MiguelPortraitPack* pack_ = nullptr;
    uint8_t* pixels_ = nullptr;
    lv_obj_t* image_ = nullptr;
    lv_image_dsc_t descriptor_{};
    int last_key_ = -1;
    void Apply(const MiguelPatch& patch);
};
