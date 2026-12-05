// SPDX-License-Identifier: MIT
// Copyright (c) 2025-2026 Zhijian Yan

#ifndef SGL_DISPLAY_H
#define SGL_DISPLAY_H

#include "core/sgl_types.h"
#include "core/sgl_widget.h"

#ifdef __cplusplus
extern "C" {
#endif

typedef enum {
    SGL_PIXEL_FORMAT_1BIT,
    SGL_PIXEL_FORMAT_8BIT,
    SGL_PIXEL_FORMAT_16BIT,
    SGL_PIXEL_FORMAT_24BIT,
    SGL_PIXEL_FORMAT_32BIT,
} sgl_pixel_format_t;

typedef struct {
    void *framebuffer;
    size_t buffer_size;
    sgl_int_t hor_res;
    sgl_int_t ver_res;
    void *dirty_areas;
    void *dirty_pending_areas;
    uint8_t dirty_cap;
    uint8_t flag_invalidate_full_screen;
    sgl_pixel_format_t pixel_format;
    void (*frame_start)(void *user_data);
    void (*frame_end)(void *user_data);
    void *user_data;
} sgl_display_config_t;

typedef struct {
    void *buffer;
    size_t buffer_size;
    size_t slice_width;
    size_t pixel_num;
    size_t pixel_size;
    sgl_int_t pixel_shift;
} sgl_framebuffer_t;

typedef struct {
    sgl_area_t slice_area;
    sgl_rect_t slice_rect;
    sgl_int_t slice_height;
    uint8_t slice_state;
} sgl_slice_t;

typedef struct {
    sgl_area_t *dirty_areas;
    sgl_area_t *dirty_pending_areas;
    uint8_t dirty_cap;
    volatile uint8_t dirty_count;
    uint8_t pending_count;
    uint8_t state;
    volatile uint8_t flag_full;
} sgl_dirty_t;

typedef void (*sgl_write_pixel_t)(sgl_framebuffer_t *fb, sgl_int_t x,
                                  sgl_int_t y, sgl_color_t format_color);

typedef void (*sgl_write_pixel_hline_t)(sgl_framebuffer_t *fb, sgl_int_t x,
                                        sgl_int_t y, sgl_int_t len,
                                        sgl_color_t format_color);

struct sgl_display {
    sgl_framebuffer_t fb;
    sgl_slice_t slice;
    sgl_dirty_t dirty;
    sgl_int_t logical_x;
    sgl_int_t logical_y;
    sgl_int_t buffer_x;
    sgl_int_t buffer_y;
    uint16_t frame_count;
    sgl_area_t clip_area;
    sgl_area_t widget_bounds;
    sgl_widget_t root;
    sgl_widget_class_t background;
    struct sgl_list_head anim_head;
    sgl_write_pixel_t write_pixel;
    sgl_write_pixel_hline_t write_pixel_hline;
    void (*frame_start)(void *user_data);
    void (*frame_end)(void *user_data);
    void *user_data;
};

int sgl_display_init(sgl_display_t *disp, const sgl_display_config_t *config);
void sgl_clear_framebuffer(sgl_display_t *disp, uint8_t value);
void sgl_clear_rect(sgl_display_t *disp, sgl_int_t x, sgl_int_t y, sgl_int_t w,
                    sgl_int_t h, uint8_t value);
void sgl_clear_widget(sgl_display_t *disp, const sgl_widget_t *widget,
                      uint8_t value);
void sgl_set_framebuffer(sgl_display_t *disp, void *buffer);
uint16_t sgl_get_frame_count(sgl_display_t *disp);
void sgl_reset_frame_count(sgl_display_t *disp);

#ifdef __cplusplus
}
#endif

#endif
