// SPDX-License-Identifier: MIT
// Copyright (c) 2025-2026 Zhijian Yan

#ifndef SGC_RECT_H
#define SGC_RECT_H

#include "display/sgc_display.h"

#ifdef __cplusplus
extern "C" {
#endif

void sgc_draw_rect(sgc_display_t *disp, sgc_int_t x, sgc_int_t y, sgc_int_t w,
                   sgc_int_t h, int is_filled, sgc_color_t color);
void sgc_draw_round_rect(sgc_display_t *disp, sgc_int_t x, sgc_int_t y,
                         sgc_int_t w, sgc_int_t h, sgc_int_t r, int is_filled,
                         sgc_color_t color);

#ifdef __cplusplus
}
#endif

#endif
