#pragma once
#include <lvgl.h>
#include <ctime>
#include "miguel_clock_policy.h"

class MiguelClock {
public:
    void Initialize(lv_obj_t* parent);
    bool Update(uint32_t now, bool eligible);
    void Request(uint32_t now) { schedule_.Request(now); }
    void SetPermanent(bool enabled) { schedule_.SetPermanent(enabled); }
    void SetSleeping(bool sleeping) { schedule_.SetSleeping(sleeping); }
    bool IsSleeping() const { return schedule_.IsSleeping() || scheduled_night_; }
    bool IsPermanent() const { return schedule_.IsPermanent(); }
    void Reset();
private:
    lv_obj_t* root_ = nullptr;
    lv_obj_t* dial_ = nullptr;
    lv_obj_t* digit_[4][7] = {};
    lv_obj_t* colon_[2] = {};
    lv_obj_t* marks_[60] = {};
    lv_obj_t* date_ = nullptr;
    lv_obj_t* title_ = nullptr;
    miguel_clock::Schedule schedule_;
    bool night_enabled_ = true;
    bool scheduled_night_ = false;
    int night_start_ = 22;
    int night_end_ = 6;
    uint32_t last_settings_read_ = 0;
    int last_second_ = -1;
    bool visible_ = false;
    void LoadSettings();
    void BuildStyle();
    void Draw(const std::tm& local);
};
