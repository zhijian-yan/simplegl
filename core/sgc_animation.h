// SPDX-License-Identifier: MIT
// Copyright (c) 2025-2026 Zhijian Yan

#ifndef SGC_ANIMATION_H
#define SGC_ANIMATION_H

#include "display/sgc_display.h"

#define SGC_ANIM_PLAY_FRAC_BITS 14

#if SGC_ANIM_PLAY_FRAC_BITS < 1 || SGC_ANIM_PLAY_FRAC_BITS > 14
#error "SGC_ANIM_PLAY_FRAC_BITS must be between 1 and 14"
#endif

#define SGC_ANIM_PLAY_SCALE (1 << SGC_ANIM_PLAY_FRAC_BITS)

#ifdef __cplusplus
extern "C" {
#endif

typedef int16_t (*sgc_animation_play_t)(uint16_t at);
typedef void (*sgc_animation_cb_t)(sgc_animation_t *anim);

struct sgc_animation {
    struct sgc_list_head node;
    sgc_animation_play_t play;
    sgc_animation_cb_t cb;
    sgc_widget_t *widget;
    sgc_int_t *var;
    sgc_int_t start;
    sgc_int_t target;
    uint16_t duration;
    uint16_t remaind;
    uint16_t delay;
    uint8_t repeat;
    uint8_t flags;
};

void sgc_animation_init(sgc_animation_t *anim, sgc_widget_t *widget,
                        sgc_int_t *var, sgc_animation_play_t play,
                        sgc_animation_cb_t cb);
void sgc_animation_play(sgc_display_t *disp, sgc_animation_t *anim,
                        uint16_t duration, uint16_t delay, sgc_int_t start,
                        sgc_int_t end, uint8_t repeat);

#ifdef __cplusplus
}
#endif

#endif
