// SPDX-License-Identifier: MIT
// Copyright (c) 2025-2026 Zhijian Yan

#ifndef SGC_COMMON_H
#define SGC_COMMON_H

#include "display/sgc_display.h"

#ifdef __cplusplus
extern "C" {
#endif

#define sgc_logical_offset(x, y) \
    {                            \
        (x) += disp->logical_x;  \
        (y) += disp->logical_y;  \
    }

#define sgc_buffer_offset(x, y) \
    {                           \
        (x) -= disp->buffer_x;  \
        (y) -= disp->buffer_y;  \
    }

#define SGC_COORD_MAX ((sgc_int_t)1 << 29)

static inline void sgc_set_rect(sgc_rect_t *rect, sgc_int_t x, sgc_int_t y,
                                sgc_int_t w, sgc_int_t h) {
    rect->x = x;
    rect->y = y;
    rect->w = w;
    rect->h = h;
}

static inline void sgc_set_area(sgc_area_t *area, sgc_int_t left, sgc_int_t top,
                                sgc_int_t right, sgc_int_t bottom) {
    area->left = left;
    area->top = top;
    area->right = right;
    area->bottom = bottom;
}

static inline void sgc_area2rect(const sgc_area_t *area, sgc_rect_t *rect) {
    rect->x = area->left;
    rect->y = area->top;
    rect->w = area->right - area->left + 1;
    rect->h = area->bottom - area->top + 1;
}

static inline void sgc_rect2area(const sgc_rect_t *rect, sgc_area_t *area) {
    if (rect->w >= 0) {
        area->left = rect->x;
        area->right = rect->x + rect->w - 1;
    } else {
        area->left = rect->x + rect->w + 1;
        area->right = rect->x;
    }
    if (rect->h >= 0) {
        area->top = rect->y;
        area->bottom = rect->y + rect->h - 1;
    } else {
        area->top = rect->y + rect->h + 1;
        area->bottom = rect->y;
    }
}

static inline int sgc_area_intersects(const sgc_area_t *bounds, sgc_int_t left,
                                      sgc_int_t top, sgc_int_t right,
                                      sgc_int_t bottom) {
    if (left > bounds->right || top > bounds->bottom || right < bounds->left ||
        bottom < bounds->top)
        return 0;
    return 1;
}

static inline int sgc_area_contains(const sgc_area_t *bounds, sgc_int_t left,
                                    sgc_int_t top, sgc_int_t right,
                                    sgc_int_t bottom) {
    if (left > bounds->left && top > bounds->top && right < bounds->right &&
        bottom < bounds->bottom)
        return 0;
    return 1;
}

static inline void sgc_normalize_line(sgc_int_t *posi, sgc_int_t *len) {
    if (*len < 0) {
        *posi += *len + 1;
        *len = -*len;
    }
}

static inline void sgc_normalize_rect(sgc_int_t *x, sgc_int_t *y, sgc_int_t *w,
                                      sgc_int_t *h) {
    sgc_normalize_line(x, w);
    sgc_normalize_line(y, h);
}

static inline int sgc_clip_line(sgc_int_t *start, sgc_int_t *len, sgc_int_t min,
                                sgc_int_t max) {
    if (*len <= 0)
        return -1;
    if (*start > max)
        return -1;
    sgc_int_t end = *start + *len - 1;
    if (end < min)
        return -1;
    if (*start < min)
        *start = min;
    if (end > max)
        end = max;
    *len = end - *start + 1;
    return 0;
}

static inline int sgc_clip_rect(const sgc_area_t *bounds, sgc_int_t *x,
                                sgc_int_t *y, sgc_int_t *w, sgc_int_t *h) {
    if (sgc_clip_line(x, w, bounds->left, bounds->right))
        return -1;
    if (sgc_clip_line(y, h, bounds->top, bounds->bottom))
        return -1;
    return 0;
}

static inline void sgc_write_hpixel(sgc_display_t *disp, sgc_int_t x,
                                    sgc_int_t y, sgc_int_t len,
                                    sgc_color_t color) {
    disp->write_pixel_hline(&disp->fb, x, y, len, color);
}

static inline void sgc_write_vpixel(sgc_display_t *disp, sgc_int_t x,
                                    sgc_int_t y, sgc_int_t len,
                                    sgc_color_t color) {
    sgc_int_t y1 = y + len;
    sgc_write_pixel_t write_pixel = disp->write_pixel;
    sgc_framebuffer_t *fb = &disp->fb;
    for (len = (len > 0) ? 1 : -1; y != y1; y += len)
        write_pixel(fb, x, y, color);
}

static inline void sgc_write_rect(sgc_display_t *disp, sgc_int_t x, sgc_int_t y,
                                  sgc_int_t w, sgc_int_t h, sgc_color_t color) {
    sgc_framebuffer_t *fb = &disp->fb;
    if (fb->pixel_shift) {
        for (sgc_int_t i = 0; i < h; ++i)
            sgc_write_hpixel(disp, x, y + i, w, color);
        return;
    }
    sgc_write_hpixel(disp, x, y, w, color);
    uint8_t *src =
        (uint8_t *)fb->buffer +
        (x + (y >> fb->pixel_shift) * fb->slice_width) * fb->pixel_size;
    uint8_t *des = src;
    size_t line_size = w * fb->pixel_size;
    size_t line_stride = fb->slice_width * fb->pixel_size;
    for (sgc_int_t i = 1; i < h; ++i) {
        des += line_stride;
        memcpy(des, src, line_size);
    }
}

#ifdef __cplusplus
}
#endif

#endif
