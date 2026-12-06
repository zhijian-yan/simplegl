// SPDX-License-Identifier: MIT
// Copyright (c) 2025-2026 Zhijian Yan

#include "sgc_bitmap.h"
#include "sgc_common.h"

void sgc_draw_bitmap_1bpp(sgc_display_t *disp, sgc_int_t x, sgc_int_t y,
                          sgc_int_t w, sgc_int_t h, const uint8_t *bitmap,
                          sgc_color_t color) {
    sgc_check_param(disp);
    sgc_check_param(bitmap);
    sgc_normalize_rect(&x, &y, &w, &h);
    sgc_logical_offset(x, y);
    sgc_rect_t bmp = {x, y, w, h};
    if (sgc_clip_rect(&disp->clip_area, &x, &y, &w, &h))
        return;
    sgc_int_t dx = x - bmp.x;
    sgc_int_t dy = y - bmp.y;
    sgc_buffer_offset(x, y);
    for (sgc_int_t i = 0; i < h; ++i) {
        size_t index = dx + ((dy + i) >> 3) * (size_t)bmp.w;
        sgc_int_t mask = 1U << ((dy + i) & 7);
        sgc_int_t temp = y + i;
        for (sgc_int_t j = 0; j < w; ++j) {
            if (bitmap[index + j] & mask)
                disp->write_pixel(&disp->fb, x + j, temp, color);
        }
    }
}

void sgc_draw_bitmap(sgc_display_t *disp, sgc_int_t x, sgc_int_t y, sgc_int_t w,
                     sgc_int_t h, const uint8_t *bitmap) {
    sgc_check_param(disp);
    sgc_check_param(bitmap);
    sgc_normalize_rect(&x, &y, &w, &h);
    sgc_logical_offset(x, y);
    sgc_rect_t bmp = {x, y, w, h};
    if (sgc_clip_rect(&disp->clip_area, &x, &y, &w, &h))
        return;
    sgc_framebuffer_t *fb = &disp->fb;
    size_t pixel_size = fb->pixel_size;
    size_t copy_size = w * pixel_size;
    size_t src_stride = bmp.w * pixel_size;
    size_t des_stride = fb->slice_width * pixel_size;
    const uint8_t *src =
        bitmap + ((x - bmp.x) + (y - bmp.y) * (size_t)bmp.w) * pixel_size;
    sgc_buffer_offset(x, y);
    uint8_t *des = (uint8_t *)disp->fb.buffer +
                   (x + (y >> fb->pixel_shift) * fb->slice_width) * pixel_size;
    for (sgc_int_t i = 0; i < h; ++i) {
        memcpy(des, src, copy_size);
        src += src_stride;
        des += des_stride;
    }
}
