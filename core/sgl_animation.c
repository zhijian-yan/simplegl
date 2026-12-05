// SPDX-License-Identifier: MIT
// Copyright (c) 2025-2026 Zhijian Yan

#include "sgl_animation.h"
#include "sgl_core.h"
#include "sgl_list.h"

#include <stdbool.h>

#define SGL_ANIM_FLAG_SHIFT 0

#define sgl_animation_flag_get(param, flag) \
    sgl_flag_get(uint8_t, param, SGL_ANIM_FLAG_SHIFT, flag)
#define sgl_animation_flag_set(param, flag) \
    sgl_flag_set(uint8_t, param, SGL_ANIM_FLAG_SHIFT, flag)
#define sgl_animation_flag_reset(param, flag) \
    sgl_flag_reset(uint8_t, param, SGL_ANIM_FLAG_SHIFT, flag)

void sgl_animation_init(sgl_animation_t *anim, sgl_widget_t *widget,
                        sgl_int_t *var, sgl_animation_play_t play,
                        sgl_animation_cb_t cb) {
    sgl_check_param(anim);
    sgl_check_param(var);
    sgl_check_param(play);
    memset(anim, 0, sizeof(sgl_animation_t));
    sgl_init_list_head(&anim->node);
    anim->widget = widget;
    anim->var = var;
    anim->play = play;
    anim->cb = cb;
}

void sgl_animation_play(sgl_display_t *disp, sgl_animation_t *anim,
                        uint16_t duration, uint16_t delay, sgl_int_t start,
                        sgl_int_t end, uint8_t repeat) {
    sgl_check_param(disp);
    sgl_check_param(anim);
    anim->duration = duration;
    anim->remaind = duration;
    anim->delay = delay;
    anim->start = start;
    anim->target = end - start;
    anim->repeat = repeat;
    if (sgl_list_empty(&anim->node))
        sgl_list_add_tail(&anim->node, &disp->anim_head);
}

static int sgl_animation_end(sgl_animation_t *anim) {
    if (anim->repeat) {
        --anim->repeat;
        anim->remaind = anim->duration;
    } else {
        sgl_list_del(&anim->node);
        if (anim->cb)
            anim->cb(anim);
        return 1;
    }
    return 0;
}

static int sgl_animation_at(sgl_animation_t *anim, uint16_t *at,
                            uint16_t elapsed) {
    if (anim->delay) {
        if (anim->delay >= elapsed) {
            anim->delay -= elapsed;
            return 0;
        } else {
            elapsed -= anim->delay;
            anim->delay = 0;
        }
    }
    uint16_t duration = anim->duration;
    uint16_t remaind = anim->remaind;
    if (remaind > elapsed) {
        remaind -= elapsed;
        anim->remaind = remaind;
    } else {
        remaind = 0;
        if (sgl_animation_end(anim))
            return 1;
    }
    if (duration == 0)
        return 1;
    *at = (uint16_t)((((uint32_t)(duration - remaind) << 16) - 1) / duration);
    return 0;
}

void sgl_animation_apply(sgl_display_t *disp, sgl_animation_t *anim,
                         uint16_t elapsed) {
    if (elapsed == 0)
        return;
    sgl_int_t pos;
    uint16_t at = 0;
    if (sgl_animation_at(anim, &at, elapsed))
        pos = anim->start + anim->target;
    else
        pos = anim->start + ((anim->target * (int32_t)anim->play(at)) >>
                             SGL_ANIM_PLAY_FRAC_BITS);
    if (*anim->var != pos) {
        sgl_invalidate_widget(disp, anim->widget);
        *anim->var = pos;
        sgl_invalidate_widget(disp, anim->widget);
    }
}
