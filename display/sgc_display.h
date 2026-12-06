// SPDX-License-Identifier: MIT
// Copyright (c) 2025-2026 Zhijian Yan

#ifndef SGC_DISPLAY_H
#define SGC_DISPLAY_H

#include "core/sgc_types.h"
#include "core/sgc_widget.h"

#ifdef __cplusplus
extern "C" {
#endif

typedef enum {
    SGC_PIXEL_FORMAT_1BIT,
    SGC_PIXEL_FORMAT_8BIT,
    SGC_PIXEL_FORMAT_16BIT,
    SGC_PIXEL_FORMAT_24BIT,
    SGC_PIXEL_FORMAT_32BIT,
} sgc_pixel_format_t;

typedef struct {
    void *framebuffer;
    size_t buffer_size;
    size_t hor_res;
    size_t ver_res;
    void *dirty_areas;
    void *dirty_pending_areas;
    uint8_t dirty_cap;
    uint8_t flag_invalidate_full_screen;
    sgc_pixel_format_t pixel_format;
    void (*frame_start)(void *user_data);
    void (*frame_end)(void *user_data);
    void *user_data;
} sgc_display_config_t;

typedef struct {
    void *buffer;
    size_t buffer_size;
    size_t slice_width;
    size_t pixel_num;
    size_t pixel_size;
    sgc_int_t pixel_shift;
} sgc_framebuffer_t;

typedef struct {
    sgc_area_t slice_area;
    sgc_rect_t slice_rect;
    sgc_int_t slice_height;
    uint8_t slice_state;
} sgc_slice_t;

typedef struct {
    sgc_area_t *dirty_areas;
    sgc_area_t *dirty_pending_areas;
    uint8_t dirty_cap;
    volatile uint8_t dirty_count;
    uint8_t pending_count;
    uint8_t state;
    volatile uint8_t flag_full;
} sgc_dirty_t;

typedef void (*sgc_write_pixel_t)(sgc_framebuffer_t *fb, sgc_int_t x,
                                  sgc_int_t y, sgc_color_t format_color);

typedef void (*sgc_write_pixel_hline_t)(sgc_framebuffer_t *fb, sgc_int_t x,
                                        sgc_int_t y, sgc_int_t len,
                                        sgc_color_t format_color);

struct sgc_display {
    sgc_framebuffer_t fb;
    sgc_slice_t slice;
    sgc_dirty_t dirty;
    sgc_int_t logical_x;
    sgc_int_t logical_y;
    sgc_int_t buffer_x;
    sgc_int_t buffer_y;
    uint16_t frame_count;
    sgc_area_t clip_area;
    sgc_area_t widget_bounds;
    sgc_widget_t root;
    sgc_widget_class_t background;
    struct sgc_list_head anim_head;
    sgc_write_pixel_t write_pixel;
    sgc_write_pixel_hline_t write_pixel_hline;
    void (*frame_start)(void *user_data);
    void (*frame_end)(void *user_data);
    void *user_data;
};

int sgc_display_init(sgc_display_t *disp, const sgc_display_config_t *config);
void sgc_clear_framebuffer(sgc_display_t *disp, uint8_t value);
void sgc_clear_rect(sgc_display_t *disp, sgc_int_t x, sgc_int_t y, sgc_int_t w,
                    sgc_int_t h, uint8_t value);
void sgc_clear_widget(sgc_display_t *disp, const sgc_widget_t *widget,
                      uint8_t value);
void sgc_set_framebuffer(sgc_display_t *disp, void *buffer);
uint16_t sgc_get_frame_count(sgc_display_t *disp);
void sgc_reset_frame_count(sgc_display_t *disp);

#ifdef __cplusplus
}
#endif

#endif
