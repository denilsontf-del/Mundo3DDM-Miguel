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
    bool IsSleeping() const { return schedule_.IsSleeping(); }
    bool IsPermanent() const { return schedule_.IsPermanent(); }
    void Reset();
private:
    lv_obj_t* root_ = nullptr;
    lv_obj_t* dial_ = nullptr;
    lv_obj_t* digit_[4][7] = {};
    lv_obj_t* colon_[2] = {};
    lv_obj_t* marks_[60] = {};
    lv_obj_t* hands_[3] = {};
    lv_point_precise_t hand_points_[3][2] = {};
    lv_obj_t* hub_ = nullptr;
    lv_obj_t* date_ = nullptr;
    lv_obj_t* title_ = nullptr;
    miguel_clock::Schedule schedule_;
    miguel_clock::Style day_ = miguel_clock::Style::ClassicRed;
    miguel_clock::Style night_ = miguel_clock::Style::BlackWhite;
    int night_start_ = 21;
    int night_end_ = 6;
    int number_color_ = -1;
    int last_style_ = -1;
    int last_second_ = -1;
    bool visible_ = false;
    void LoadSettings();
    void BuildStyle(miguel_clock::Style style);
    void Draw(const std::tm& local, miguel_clock::Style style);
};
