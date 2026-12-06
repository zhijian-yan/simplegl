// SPDX-License-Identifier: MIT
// Copyright (c) 2025-2026 Zhijian Yan

#include "sgc_pixel.h"

static inline uint8_t *sgc_get_pixel(sgc_framebuffer_t *fb, sgc_int_t x,
                                     sgc_int_t y, size_t pixel_size,
                                     sgc_int_t shift) {
    return (uint8_t *)fb->buffer +
           (x + (y >> shift) * fb->slice_width) * pixel_size;
}

void sgc_write_pixel_1bpp(sgc_framebuffer_t *fb, sgc_int_t x, sgc_int_t y,
                          sgc_color_t format_color) {
    uint8_t *pixel = sgc_get_pixel(fb, x, y, 1, 3);
    uint8_t mask = (uint8_t)(1U << (y & 7));
    switch (format_color) {
        case SGC_MONO_BLACK:
            *(uint8_t *)pixel &= ~mask;
            break;
        case SGC_MONO_WHITE:
            *(uint8_t *)pixel |= mask;
            break;
        case SGC_MONO_INVERT:
            *(uint8_t *)pixel ^= mask;
            break;
    }
}

void sgc_write_pixel_8bpp(sgc_framebuffer_t *fb, sgc_int_t x, sgc_int_t y,
                          sgc_color_t format_color) {
    uint8_t *pixel = sgc_get_pixel(fb, x, y, 1, 0);
    *(uint8_t *)pixel = (uint8_t)format_color;
}

void sgc_write_pixel_16bpp(sgc_framebuffer_t *fb, sgc_int_t x, sgc_int_t y,
                           sgc_color_t format_color) {
    uint8_t *pixel = sgc_get_pixel(fb, x, y, 2, 0);
    *(uint16_t *)pixel = (uint16_t)format_color;
}

void sgc_write_pixel_24bpp(sgc_framebuffer_t *fb, sgc_int_t x, sgc_int_t y,
                           sgc_color_t format_color) {
    uint8_t *pixel = sgc_get_pixel(fb, x, y, 3, 0);
    *(uint8_t *)pixel = (uint8_t)format_color;
    *((uint8_t *)pixel + 1) = (uint8_t)(format_color >> 8);
    *((uint8_t *)pixel + 2) = (uint8_t)(format_color >> 16);
}

void sgc_write_pixel_32bpp(sgc_framebuffer_t *fb, sgc_int_t x, sgc_int_t y,
                           sgc_color_t format_color) {
    uint8_t *pixel = sgc_get_pixel(fb, x, y, 4, 0);
    *(uint32_t *)pixel = (uint32_t)format_color;
}

void sgc_write_pixel_hline_1bpp(sgc_framebuffer_t *fb, sgc_int_t x, sgc_int_t y,
                                sgc_int_t len, sgc_color_t format_color) {
    uint8_t *pixel = sgc_get_pixel(fb, x, y, 1, 3);
    uint8_t mask = (uint8_t)(1U << (y & 7));
    for (sgc_int_t i = 0; i < len; ++i) {
        switch (format_color) {
            case SGC_MONO_BLACK:
                *(uint8_t *)pixel &= ~mask;
                break;
            case SGC_MONO_WHITE:
                *(uint8_t *)pixel |= mask;
                break;
            case SGC_MONO_INVERT:
                *(uint8_t *)pixel ^= mask;
                break;
        }
        pixel += 1;
    }
}

void sgc_write_pixel_hline_8bpp(sgc_framebuffer_t *fb, sgc_int_t x, sgc_int_t y,
                                sgc_int_t len, sgc_color_t format_color) {
    uint8_t *pixel = sgc_get_pixel(fb, x, y, 1, 0);
    for (sgc_int_t i = 0; i < len; ++i) {
        *(uint8_t *)pixel = (uint8_t)format_color;
        pixel += 1;
    }
}

void sgc_write_pixel_hline_16bpp(sgc_framebuffer_t *fb, sgc_int_t x,
                                 sgc_int_t y, sgc_int_t len,
                                 sgc_color_t format_color) {
    uint8_t *pixel = sgc_get_pixel(fb, x, y, 2, 0);
    for (sgc_int_t i = 0; i < len; ++i) {
        *(uint16_t *)pixel = (uint16_t)format_color;
        pixel += 2;
    }
}

void sgc_write_pixel_hline_24bpp(sgc_framebuffer_t *fb, sgc_int_t x,
                                 sgc_int_t y, sgc_int_t len,
                                 sgc_color_t format_color) {
    uint8_t *pixel = sgc_get_pixel(fb, x, y, 3, 0);
    for (sgc_int_t i = 0; i < len; ++i) {
        *(uint8_t *)pixel = (uint8_t)format_color;
        *((uint8_t *)pixel + 1) = (uint8_t)(format_color >> 8);
        *((uint8_t *)pixel + 2) = (uint8_t)(format_color >> 16);
        pixel += 3;
    }
}

void sgc_write_pixel_hline_32bpp(sgc_framebuffer_t *fb, sgc_int_t x,
                                 sgc_int_t y, sgc_int_t len,
                                 sgc_color_t format_color) {
    uint8_t *pixel = sgc_get_pixel(fb, x, y, 4, 0);
    for (sgc_int_t i = 0; i < len; ++i) {
        *(uint32_t *)pixel = (uint32_t)format_color;
        pixel += 4;
    }
}
