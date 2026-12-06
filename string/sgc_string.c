// SPDX-License-Identifier: MIT
// Copyright (c) 2025-2026 Zhijian Yan

#include "sgc_string.h"
#include "draw/sgc_bitmap.h"
#include "sgc_builtin_font.h"
#include <stdarg.h>
#include <stdio.h>

void sgc_show_string(sgc_display_t *disp, sgc_int_t x, sgc_int_t y,
                     const char *str, sgc_int_t length, sgc_align_t align,
                     sgc_dir_t dir, sgc_color_t color) {
    sgc_check_param(disp);
    sgc_int_t i;
    sgc_int_t fontwidth = 8;
    sgc_int_t fontheight = 16;
    sgc_int_t fontsize = (fontheight + 7) / 8 * fontwidth;
    switch (dir) {
        case SGC_DIR_UP:
            sgc_align(&x, &y, fontwidth * length, fontheight, align);
            for (i = 0; i < length; ++i)
                sgc_draw_bitmap_1bpp(
                    disp, x + i * fontwidth, y, fontwidth, fontheight,
                    &sgc_builtin_fixedsys_8x16[(str[i] - ' ') * fontsize],
                    color);
            break;
        case SGC_DIR_RIGHT:
            sgc_align(&x, &y, fontheight, fontwidth * length, align);
            for (i = 0; i < length; ++i)
                sgc_draw_bitmap_1bpp(
                    disp, x, y + i * fontwidth, fontwidth, fontheight,
                    &sgc_builtin_fixedsys_8x16[(str[i] - ' ') * fontsize],
                    color);
            break;
        case SGC_DIR_LEFT:
            sgc_align(&x, &y, fontheight, fontwidth * length, align);
            y += (length - 1) * fontwidth;
            for (i = 0; i < length; ++i)
                sgc_draw_bitmap_1bpp(
                    disp, x, y - i * fontwidth, fontwidth, fontheight,
                    &sgc_builtin_fixedsys_8x16[(str[i] - ' ') * fontsize],
                    color);
            break;
        case SGC_DIR_DOWN:
            sgc_align(&x, &y, fontwidth * length, fontheight, align);
            x += (length - 1) * fontwidth;
            for (i = 0; i < length; ++i)
                sgc_draw_bitmap_1bpp(
                    disp, x - i * fontwidth, y, fontwidth, fontheight,
                    &sgc_builtin_fixedsys_8x16[(str[i] - ' ') * fontsize],
                    color);
            break;
    }
}

int sgc_show_format(sgc_display_t *disp, sgc_int_t x, sgc_int_t y,
                    sgc_align_t align, sgc_dir_t dir, sgc_color_t color,
                    const char *format, ...) {
    char buffer[SGC_FORMAT_STRING_BUFFERSIZE];
    va_list args;
    va_start(args, format);
    int length = vsnprintf(buffer, SGC_FORMAT_STRING_BUFFERSIZE, format, args);
    va_end(args);
    sgc_show_string(disp, x, y, buffer, length, align, dir, color);
    return length;
}

void sgc_show_string_default(sgc_display_t *disp, sgc_int_t x, sgc_int_t y,
                             const char *str, sgc_int_t length,
                             sgc_color_t color) {
    sgc_show_string(disp, x, y, str, length, SGC_ALIGN_DEFAULT, SGC_DIR_DEFAULT,
                    color);
}

int sgc_show_format_default(sgc_display_t *disp, sgc_int_t x, sgc_int_t y,
                            sgc_color_t color, const char *format, ...) {
    char buffer[SGC_FORMAT_STRING_BUFFERSIZE];
    va_list args;
    va_start(args, format);
    int length = vsnprintf(buffer, SGC_FORMAT_STRING_BUFFERSIZE, format, args);
    va_end(args);
    sgc_show_string(disp, x, y, buffer, length, SGC_ALIGN_DEFAULT,
                    SGC_DIR_DEFAULT, color);
    return length;
}
