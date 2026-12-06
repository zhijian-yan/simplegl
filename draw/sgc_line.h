// SPDX-License-Identifier: MIT
// Copyright (c) 2025-2026 Zhijian Yan

#ifndef SGC_LINE_H
#define SGC_LINE_H

#include "display/sgc_display.h"

#ifdef __cplusplus
extern "C" {
#endif

void sgc_draw_point(sgc_display_t *disp, sgc_int_t x, sgc_int_t y,
                    sgc_color_t color);
void sgc_draw_hline(sgc_display_t *disp, sgc_int_t x, sgc_int_t y,
                    sgc_int_t len, sgc_color_t color);
void sgc_draw_vline(sgc_display_t *disp, sgc_int_t x, sgc_int_t y,
                    sgc_int_t len, sgc_color_t color);
void sgc_draw_line(sgc_display_t *disp, sgc_int_t x0, sgc_int_t y0,
                   sgc_int_t x1, sgc_int_t y1, sgc_color_t color);

#ifdef __cplusplus
}
#endif

#endif
