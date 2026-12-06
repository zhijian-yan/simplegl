// SPDX-License-Identifier: MIT
// Copyright (c) 2025-2026 Zhijian Yan

#include "sgc_rect.h"
#include "sgc_common.h"
#include "sgc_line.h"

void sgc_draw_circle_section(sgc_display_t *disp, sgc_int_t xc, sgc_int_t yc,
                             sgc_int_t r, sgc_int_t offset_x,
                             sgc_int_t offset_y, sgc_color_t color);
void sgc_draw_filled_circle_section(sgc_display_t *disp, sgc_int_t xc,
                                    sgc_int_t yc, sgc_int_t r,
                                    sgc_int_t offset_x, sgc_int_t offset_y,
                                    sgc_color_t color);

void sgc_draw_rect(sgc_display_t *disp, sgc_int_t x, sgc_int_t y, sgc_int_t w,
                   sgc_int_t h, int is_filled, sgc_color_t color) {
    sgc_check_param(disp);
    sgc_normalize_rect(&x, &y, &w, &h);
    if (is_filled != 0 || h < 2 || w < 2) {
        sgc_logical_offset(x, y);
        if (sgc_clip_rect(&disp->clip_area, &x, &y, &w, &h))
            return;
        sgc_buffer_offset(x, y);
        sgc_write_rect(disp, x, y, w, h, color);
    } else {
        sgc_draw_hline(disp, x, y, w - 1, color);
        sgc_draw_vline(disp, x, y + 1, h - 1, color);
        sgc_draw_vline(disp, x + w - 1, y, h - 1, color);
        sgc_draw_hline(disp, x + 1, y + h - 1, w - 1, color);
    }
}

void sgc_draw_round_rect(sgc_display_t *disp, sgc_int_t x, sgc_int_t y,
                         sgc_int_t w, sgc_int_t h, sgc_int_t r, int is_filled,
                         sgc_color_t color) {
    sgc_check_param(disp);
    sgc_normalize_rect(&x, &y, &w, &h);
    if (r == 0 || w <= 2 || h <= 2) {
        sgc_draw_rect(disp, x, y, w, h, is_filled, color);
        return;
    }
    sgc_int_t iw = w >> 1;
    sgc_int_t ih = h >> 1;
    if (r < 0)
        r = -r;
    if (r > iw)
        r = iw;
    if (r > ih)
        r = ih;
    iw = w - (r << 1);
    ih = h - (r << 1);
    if (is_filled != 0) {
        sgc_draw_rect(disp, x, y + r, w, ih, 1, color);
        sgc_draw_filled_circle_section(disp, x + r, y + r, r, iw - 1, ih - 1,
                                       color);
    } else {
        sgc_draw_hline(disp, x + r, y, iw, color);
        sgc_draw_hline(disp, x + r, y + h - 1, iw, color);
        sgc_draw_vline(disp, x, y + r, ih, color);
        sgc_draw_vline(disp, x + w - 1, y + r, ih, color);
        sgc_draw_circle_section(disp, x + r, y + r, r, iw - 1, ih - 1, color);
    }
}
