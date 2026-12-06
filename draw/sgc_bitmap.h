// SPDX-License-Identifier: MIT
// Copyright (c) 2025-2026 Zhijian Yan

#ifndef SGC_BITMAP_H
#define SGC_BITMAP_H

#include "display/sgc_display.h"

#ifdef __cplusplus
extern "C" {
#endif

void sgc_draw_bitmap_1bpp(sgc_display_t *disp, sgc_int_t x, sgc_int_t y,
                          sgc_int_t w, sgc_int_t h, const uint8_t *bitmap,
                          sgc_color_t color);
void sgc_draw_bitmap(sgc_display_t *disp, sgc_int_t x, sgc_int_t y, sgc_int_t w,
                     sgc_int_t h, const uint8_t *bitmap);

#ifdef __cplusplus
}
#endif

#endif
