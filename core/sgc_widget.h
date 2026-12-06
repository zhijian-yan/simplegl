// SPDX-License-Identifier: MIT
// Copyright (c) 2025-2026 Zhijian Yan

#ifndef SGC_WIDGET_H
#define SGC_WIDGET_H

#include "sgc_types.h"

#ifdef __cplusplus
extern "C" {
#endif

typedef void (*sgc_widget_draw_t)(sgc_display_t *disp, sgc_widget_t *widget);

typedef struct {
    sgc_widget_draw_t draw;
} sgc_widget_class_t;

struct sgc_widget {
    sgc_widget_class_t *cls;
    sgc_widget_t *parent;
    struct sgc_list_head sibling;
    struct sgc_list_head children;
    sgc_rect_t rect;
    void *user_data;
    uint16_t flags;
};

void sgc_widget_init(sgc_widget_t *widget, sgc_widget_class_t *cls, sgc_int_t x,
                     sgc_int_t y, sgc_int_t w, sgc_int_t h, void *user_data);
void sgc_widget_class_config(sgc_widget_class_t *cls, sgc_widget_draw_t draw);
int sgc_widget_add(sgc_widget_t *widget, sgc_widget_t *parent);
int sgc_widget_remove(sgc_widget_t *widget);
void sgc_widget_get_origin_coords(sgc_widget_t *widget, sgc_int_t *ox,
                                  sgc_int_t *oy);
int sgc_widget_get_bounds(sgc_widget_t *widget, sgc_area_t *bounds);
void sgc_widget_set_coords(sgc_display_t *disp, sgc_widget_t *widget,
                           sgc_int_t x, sgc_int_t y);
void sgc_widget_set_size(sgc_display_t *disp, sgc_widget_t *widget, sgc_int_t w,
                         sgc_int_t h);
void sgc_widget_set_rect(sgc_display_t *disp, sgc_widget_t *widget, sgc_int_t x,
                         sgc_int_t y, sgc_int_t w, sgc_int_t h);

#ifdef __cplusplus
}
#endif

#endif
