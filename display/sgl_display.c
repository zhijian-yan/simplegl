// SPDX-License-Identifier: MIT
// Copyright (c) 2025-2026 Zhijian Yan

#include "sgl_display.h"
#include "core/sgl_core.h"
#include "draw/sgl_common.h"
#include "sgl_pixel.h"

static int sgl_set_pixel_format(sgl_display_t *disp, size_t buffer_size,
                                sgl_pixel_format_t pixel_format);

int sgl_display_init(sgl_display_t *disp, const sgl_display_config_t *config) {
    sgl_check_param(disp);
    sgl_check_param(config);
    if (!config->framebuffer || !config->buffer_size)
        return -1;
    if (!config->hor_res || !config->ver_res)
        return -1;
    if (!config->dirty_areas || !config->dirty_pending_areas ||
        !config->dirty_cap)
        return -1;
    memset(disp, 0, sizeof(sgl_display_t));
    disp->fb.buffer = config->framebuffer;
    disp->dirty.dirty_areas = config->dirty_areas;
    disp->dirty.dirty_pending_areas = config->dirty_pending_areas;
    disp->dirty.dirty_cap = config->dirty_cap;
    disp->frame_start = config->frame_start;
    disp->frame_end = config->frame_end;
    disp->user_data = config->user_data;
    disp->anim_head.next = &disp->anim_head;
    disp->anim_head.prev = &disp->anim_head;
    sgl_widget_init(&disp->root, &disp->background, 0, 0, config->hor_res,
                    config->ver_res, NULL);
    if (sgl_set_pixel_format(disp, config->buffer_size, config->pixel_format))
        return -1;
    sgl_set_invalidate_full_screen(disp, config->flag_invalidate_full_screen);
    sgl_invalidate_area(disp, 0, 0, config->hor_res - 1, config->ver_res - 1);
    return 0;
}

static int sgl_set_pixel_format(sgl_display_t *disp, size_t buffer_size,
                                sgl_pixel_format_t pixel_format) {
    size_t pixel_num;
    size_t pixel_size = 1;
    sgl_int_t pixel_shift = 0;
    switch (pixel_format) {
        case SGL_PIXEL_FORMAT_1BIT:
            pixel_size = 1;
            pixel_shift = 3;
            disp->write_pixel = sgl_write_pixel_1bpp;
            disp->write_pixel_hline = sgl_write_pixel_hline_1bpp;
            break;
        case SGL_PIXEL_FORMAT_8BIT:
            pixel_size = 1;
            pixel_shift = 0;
            disp->write_pixel = sgl_write_pixel_8bpp;
            disp->write_pixel_hline = sgl_write_pixel_hline_8bpp;
            break;
        case SGL_PIXEL_FORMAT_16BIT:
            pixel_size = 2;
            pixel_shift = 0;
            disp->write_pixel = sgl_write_pixel_16bpp;
            disp->write_pixel_hline = sgl_write_pixel_hline_16bpp;
            break;
        case SGL_PIXEL_FORMAT_24BIT:
            pixel_size = 3;
            pixel_shift = 0;
            disp->write_pixel = sgl_write_pixel_24bpp;
            disp->write_pixel_hline = sgl_write_pixel_hline_24bpp;
            break;
        case SGL_PIXEL_FORMAT_32BIT:
            pixel_size = 4;
            pixel_shift = 0;
            disp->write_pixel = sgl_write_pixel_32bpp;
            disp->write_pixel_hline = sgl_write_pixel_hline_32bpp;
            break;
        default:
            return -1;
    }
    pixel_num = buffer_size / pixel_size;
    if (pixel_num < disp->root.rect.w)
        return -1;
    disp->fb.pixel_num = pixel_num;
    disp->fb.pixel_size = pixel_size;
    disp->fb.pixel_shift = pixel_shift;
    disp->fb.buffer_size = pixel_num * pixel_size;
    return 0;
}

void sgl_clear_framebuffer(sgl_display_t *disp, uint8_t value) {
    sgl_check_param(disp);
    memset(disp->fb.buffer, value, disp->fb.buffer_size);
}

void sgl_clear_rect(sgl_display_t *disp, sgl_int_t x, sgl_int_t y, sgl_int_t w,
                    sgl_int_t h, uint8_t value) {
    sgl_check_param(disp);
    sgl_normalize_rect(&x, &y, &w, &h);
    sgl_logical_offset(x, y);
    if (sgl_clip_rect(&disp->clip_area, &x, &y, &w, &h))
        return;
    sgl_buffer_offset(x, y);
    sgl_framebuffer_t *fb = &disp->fb;
    if (fb->pixel_shift) {
        sgl_write_rect(disp, x, y, w, h, value);
    } else {
        size_t rect_width_size = w * fb->pixel_size;
        size_t slice_width_size = fb->slice_width * fb->pixel_size;
        uint8_t *src = (uint8_t *)fb->buffer;
        src += x * fb->pixel_size + y * slice_width_size;
        for (sgl_int_t i = 0; i < h; ++i) {
            memset(src, value, rect_width_size);
            src += slice_width_size;
        }
    }
}

void sgl_clear_widget(sgl_display_t *disp, const sgl_widget_t *widget,
                      uint8_t value) {
    sgl_check_param(disp);
    sgl_check_param(widget);
    sgl_clear_rect(disp, 0, 0, widget->rect.w, widget->rect.h, value);
}

void sgl_set_framebuffer(sgl_display_t *disp, void *buffer) {
    sgl_check_param(disp);
    sgl_check_param(buffer);
    disp->fb.buffer = buffer;
}

uint16_t sgl_get_frame_count(sgl_display_t *disp) {
    sgl_check_param(disp);
    return disp->frame_count;
}

void sgl_reset_frame_count(sgl_display_t *disp) {
    sgl_check_param(disp);
    disp->frame_count = 0;
}
