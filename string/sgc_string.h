// SPDX-License-Identifier: MIT
// Copyright (c) 2025-2026 Zhijian Yan

#ifndef SGC_STRING_H
#define SGC_STRING_H

#include "core/sgc_types.h"

#ifdef __cplusplus
extern "C" {
#endif

#define SGC_FORMAT_STRING_BUFFERSIZE (128)

static inline void sgc_align(sgc_int_t *x, sgc_int_t *y, sgc_int_t w,
                             sgc_int_t h, sgc_align_t align) {
    switch (align) {
        case SGC_ALIGN_UP_LEFT:
            break;
        case SGC_ALIGN_UP_RIGHT:
            *x -= w - 1;
            break;
        case SGC_ALIGN_DOWN_LEFT:
            *y -= h - 1;
            break;
        case SGC_ALIGN_DOWN_RIGHT:
            *x -= w - 1;
            *y -= h - 1;
            break;
        case SGC_ALIGN_CENTER:
            *x -= w / 2;
            *y -= h / 2;
            break;
        case SGC_ALIGN_UP_CENTER:
            *x -= w / 2;
            break;
        case SGC_ALIGN_DOWN_CENTER:
            *x -= w / 2;
            *y -= h - 1;
            break;
        case SGC_ALIGN_LEFT_CENTER:
            *y -= h / 2;
            break;
        case SGC_ALIGN_RIGHT_CENTER:
            *x -= w - 1;
            *y -= h / 2;
            break;
    }
}

void sgc_show_string(sgc_display_t *disp, sgc_int_t x, sgc_int_t y,
                     const char *str, sgc_int_t length, sgc_align_t align,
                     sgc_dir_t dir, sgc_color_t color);
int sgc_show_format(sgc_display_t *disp, sgc_int_t x, sgc_int_t y,
                    sgc_align_t align, sgc_dir_t dir, sgc_color_t color,
                    const char *format, ...);
void sgc_show_string_default(sgc_display_t *disp, sgc_int_t x, sgc_int_t y,
                             const char *str, sgc_int_t length,
                             sgc_color_t color);
int sgc_show_format_default(sgc_display_t *disp, sgc_int_t x, sgc_int_t y,
                            sgc_color_t color, const char *format, ...);

#ifdef __cplusplus
}
#endif

#endif
