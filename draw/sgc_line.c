// SPDX-License-Identifier: MIT
// Copyright (c) 2025-2026 Zhijian Yan

#include "sgc_line.h"
#include "sgc_common.h"

void sgc_draw_point(sgc_display_t *disp, sgc_int_t x, sgc_int_t y,
                    sgc_color_t color) {
    sgc_check_param(disp);
    sgc_logical_offset(x, y);
    if (!sgc_area_intersects(&disp->clip_area, x, y, x, y))
        return;
    sgc_buffer_offset(x, y);
    disp->write_pixel(&disp->fb, x, y, color);
}

void sgc_draw_hline(sgc_display_t *disp, sgc_int_t x, sgc_int_t y,
                    sgc_int_t len, sgc_color_t color) {
    sgc_check_param(disp);
    sgc_logical_offset(x, y);
    if (y < disp->clip_area.top || y > disp->clip_area.bottom)
        return;
    sgc_normalize_line(&x, &len);
    if (sgc_clip_line(&x, &len, disp->clip_area.left, disp->clip_area.right))
        return;
    sgc_buffer_offset(x, y);
    sgc_write_hpixel(disp, x, y, len, color);
}

void sgc_draw_vline(sgc_display_t *disp, sgc_int_t x, sgc_int_t y,
                    sgc_int_t len, sgc_color_t color) {
    sgc_check_param(disp);
    sgc_logical_offset(x, y);
    if (x < disp->clip_area.left || x > disp->clip_area.right)
        return;
    sgc_normalize_line(&y, &len);
    if (sgc_clip_line(&y, &len, disp->clip_area.top, disp->clip_area.bottom))
        return;
    sgc_buffer_offset(x, y);
    sgc_write_vpixel(disp, x, y, len, color);
}

void sgc_draw_line(sgc_display_t *disp, sgc_int_t x0, sgc_int_t y0,
                   sgc_int_t x1, sgc_int_t y1, sgc_color_t color) {
    sgc_check_param(disp);
    sgc_int_t dx, dy, sx, sy, err;
    dx = x1 - x0;
    dy = y1 - y0;
    sx = 1, sy = 1;
    if (dx < 0) {
        dx = -dx;
        sx = -1;
    }
    if (dy < 0) {
        dy = -dy;
        sy = -1;
    }
    if (dx > dy) {
        for (err = dx >> 1; x0 != x1; x0 += sx) {
            sgc_draw_point(disp, x0, y0, color);
            err -= dy;
            if (err < 0) {
                y0 += sy;
                err += dx;
            }
        }
    } else {
        for (err = dy >> 1; y0 != y1; y0 += sy) {
            sgc_draw_point(disp, x0, y0, color);
            err -= dx;
            if (err < 0) {
                x0 += sx;
                err += dy;
            }
        }
    }
    sgc_draw_point(disp, x1, y1, color);
}
