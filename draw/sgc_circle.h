// SPDX-License-Identifier: MIT
// Copyright (c) 2025-2026 Zhijian Yan

#ifndef SGC_CIRCLE_H
#define SGC_CIRCLE_H

#include "display/sgc_display.h"

#ifdef __cplusplus
extern "C" {
#endif

void sgc_draw_circle(sgc_display_t *disp, sgc_int_t xc, sgc_int_t yc,
                     sgc_int_t r, sgc_int_t is_filled, sgc_color_t color);
void sgc_draw_circle_with_diameter(sgc_display_t *disp, sgc_int_t x,
                                   sgc_int_t y, sgc_int_t d,
                                   sgc_int_t is_filled, sgc_color_t color);
void sgc_draw_ellipse(sgc_display_t *disp, sgc_int_t xc, sgc_int_t yc,
                      sgc_int_t rx, sgc_int_t ry, sgc_int_t is_filled,
                      sgc_color_t color);

#ifdef __cplusplus
}
#endif

#endif
