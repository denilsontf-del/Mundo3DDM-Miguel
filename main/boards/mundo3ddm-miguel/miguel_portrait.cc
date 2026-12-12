#include "miguel_portrait.h"
#include <esp_heap_caps.h>
#include <cstring>
#if __has_include("private/miguel_portrait_data.h")
#include "private/miguel_portrait_data.h"
#endif

namespace {
constexpr unsigned kWidth = 240;
constexpr unsigned kHeight = 240;
constexpr unsigned kStride = kWidth * 2;
constexpr unsigned kBytes = kStride * kHeight;
}

bool MiguelPortrait::Initialize(lv_obj_t* parent) {
#if __has_include("private/miguel_portrait_data.h")
    pack_ = &miguel_private::pack;
#else
    (void)parent;
    return false;
#endif
    if (!pack_->base.pixels || pack_->base.x || pack_->base.y ||
        pack_->base.w != kWidth || pack_->base.h != kHeight) return false;
    pixels_ = static_cast<uint8_t*>(heap_caps_malloc(kBytes, MALLOC_CAP_SPIRAM | MALLOC_CAP_8BIT));
    if (!pixels_) return false;
    Apply(pack_->base);
    descriptor_.header.magic = LV_IMAGE_HEADER_MAGIC;
    descriptor_.header.cf = LV_COLOR_FORMAT_RGB565;
    descriptor_.header.w = kWidth;
    descriptor_.header.h = kHeight;
    descriptor_.header.stride = kStride;
    descriptor_.data_size = kBytes;
    descriptor_.data = pixels_;
    image_ = lv_image_create(parent);
    if (!image_) {
        Reset();
        return false;
    }
    lv_image_set_src(image_, &descriptor_);
    lv_obj_set_pos(image_, 0, 0);
    lv_obj_remove_flag(image_, LV_OBJ_FLAG_CLICKABLE);
    lv_obj_remove_flag(image_, LV_OBJ_FLAG_SCROLLABLE);
    return true;
}

void MiguelPortrait::Apply(const MiguelPatch& p) {
    if (!p.pixels || !p.w || !p.h ||
        unsigned(p.x) + p.w > kWidth || unsigned(p.y) + p.h > kHeight) return;
    for (unsigned y = 0; y < p.h; ++y) {
        std::memcpy(pixels_ + (p.y + y) * kStride + p.x * 2,
                    p.pixels + y * p.w * 2, p.w * 2);
    }
}

void MiguelPortrait::Render(unsigned mood, bool blink, int mouth_pose) {
    if (!Active()) return;
    if (mood >= 9) mood = 0;
    if (mouth_pose < 0 || mouth_pose > 4 || mood > 1) mouth_pose = -1;
    const int key = int(mood) * 16 + (blink ? 8 : 0) + mouth_pose + 1;
    if (key == last_key_) return;
    // Always reconstruct from the same base, never overlay onto the previous expression.
    Apply(pack_->base);
    Apply(pack_->moods[mood]);
    if (blink) Apply(pack_->blinks[mood]);
    if (mouth_pose >= 0) Apply(pack_->mouths[mood][mouth_pose]);
    last_key_ = key;
    lv_obj_invalidate(image_);
}

void MiguelPortrait::Reset() {
    if (image_) {
        lv_obj_delete(image_);
        image_ = nullptr;
    }
    if (pixels_) {
        heap_caps_free(pixels_);
        pixels_ = nullptr;
    }
    pack_ = nullptr;
    last_key_ = -1;
}
