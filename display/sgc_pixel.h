// SPDX-License-Identifier: MIT
// Copyright (c) 2025-2026 Zhijian Yan

#ifndef SGC_PIXEL_H
#define SGC_PIXEL_H

#include "sgc_display.h"

#ifdef __cplusplus
extern "C" {
#endif

void sgc_write_pixel_1bpp(sgc_framebuffer_t *fb, sgc_int_t x, sgc_int_t y,
                          sgc_color_t format_color);
void sgc_write_pixel_8bpp(sgc_framebuffer_t *fb, sgc_int_t x, sgc_int_t y,
                          sgc_color_t format_color);
void sgc_write_pixel_16bpp(sgc_framebuffer_t *fb, sgc_int_t x, sgc_int_t y,
                           sgc_color_t format_color);
void sgc_write_pixel_24bpp(sgc_framebuffer_t *fb, sgc_int_t x, sgc_int_t y,
                           sgc_color_t format_color);
void sgc_write_pixel_32bpp(sgc_framebuffer_t *fb, sgc_int_t x, sgc_int_t y,
                           sgc_color_t format_color);
void sgc_write_pixel_hline_1bpp(sgc_framebuffer_t *fb, sgc_int_t x, sgc_int_t y,
                                sgc_int_t len, sgc_color_t format_color);
void sgc_write_pixel_hline_8bpp(sgc_framebuffer_t *fb, sgc_int_t x, sgc_int_t y,
                                sgc_int_t len, sgc_color_t format_color);
void sgc_write_pixel_hline_16bpp(sgc_framebuffer_t *fb, sgc_int_t x,
                                 sgc_int_t y, sgc_int_t len,
                                 sgc_color_t format_color);
void sgc_write_pixel_hline_24bpp(sgc_framebuffer_t *fb, sgc_int_t x,
                                 sgc_int_t y, sgc_int_t len,
                                 sgc_color_t format_color);
void sgc_write_pixel_hline_32bpp(sgc_framebuffer_t *fb, sgc_int_t x,
                                 sgc_int_t y, sgc_int_t len,
                                 sgc_color_t format_color);

#ifdef __cplusplus
}
#endif

#endif
