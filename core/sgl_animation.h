// SPDX-License-Identifier: MIT
// Copyright (c) 2025-2026 Zhijian Yan

#ifndef SGL_ANIMATION_H
#define SGL_ANIMATION_H

#include "display/sgl_display.h"

#define SGL_ANIM_PLAY_FRAC_BITS 14

#if SGL_ANIM_PLAY_FRAC_BITS < 1 || SGL_ANIM_PLAY_FRAC_BITS > 14
#error "SGL_ANIM_PLAY_FRAC_BITS must be between 1 and 14"
#endif

#define SGL_ANIM_PLAY_SCALE (1 << SGL_ANIM_PLAY_FRAC_BITS)

#ifdef __cplusplus
extern "C" {
#endif

typedef int16_t (*sgl_animation_play_t)(uint16_t at);
typedef void (*sgl_animation_cb_t)(sgl_animation_t *anim);

struct sgl_animation {
    struct sgl_list_head node;
    sgl_animation_play_t play;
    sgl_animation_cb_t cb;
    sgl_widget_t *widget;
    sgl_int_t *var;
    sgl_int_t start;
    sgl_int_t target;
    uint16_t duration;
    uint16_t remaind;
    uint16_t delay;
    uint8_t repeat;
    uint8_t flags;
};

void sgl_animation_init(sgl_animation_t *anim, sgl_widget_t *widget,
                        sgl_int_t *var, sgl_animation_play_t play,
                        sgl_animation_cb_t cb);
void sgl_animation_play(sgl_animation_t *anim, sgl_display_t *disp,
                        uint16_t duration, uint16_t delay, sgl_int_t start,
                        sgl_int_t end, uint8_t repeat);

#ifdef __cplusplus
}
#endif

#endif
