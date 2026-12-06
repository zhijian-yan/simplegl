// SPDX-License-Identifier: MIT
// Copyright (c) 2025-2026 Zhijian Yan

#include "sgc_widget.h"
#include "draw/sgc_common.h"
#include "sgc_core.h"
#include "sgc_list.h"

#define sgc_widget_walk_to_root(widget, parent) \
    for (parent = widget->parent; parent; parent = parent->parent)

void sgc_widget_init(sgc_widget_t *widget, sgc_widget_class_t *cls, sgc_int_t x,
                     sgc_int_t y, sgc_int_t w, sgc_int_t h, void *user_data) {
    sgc_check_param(widget);
    sgc_check_param(cls);
    memset(widget, 0, sizeof(sgc_widget_t));
    sgc_init_list_head(&widget->sibling);
    sgc_init_list_head(&widget->children);
    sgc_normalize_rect(&x, &y, &w, &h);
    sgc_set_rect(&widget->rect, x, y, w, h);
    widget->cls = cls;
    widget->user_data = user_data;
}

void sgc_widget_class_config(sgc_widget_class_t *cls, sgc_widget_draw_t draw) {
    sgc_check_param(cls);
    cls->draw = draw;
}

int sgc_widget_add(sgc_widget_t *widget, sgc_widget_t *parent) {
    sgc_check_param(widget);
    sgc_check_param(parent);
    if (!sgc_list_empty(&widget->sibling) || widget == parent)
        return -1;
    widget->parent = parent;
    sgc_list_add_tail(&widget->sibling, &parent->children);
    return 0;
}

int sgc_widget_remove(sgc_widget_t *widget) {
    sgc_check_param(widget);
    if (sgc_list_empty(&widget->sibling))
        return -1;
    sgc_list_del(&widget->sibling);
    widget->parent = NULL;
    return 0;
}

void sgc_widget_get_origin_coords(sgc_widget_t *widget, sgc_int_t *ox,
                                  sgc_int_t *oy) {
    sgc_check_param(widget);
    sgc_check_param(ox);
    sgc_check_param(oy);
    sgc_widget_t *parent;
    sgc_int_t x = widget->rect.x;
    sgc_int_t y = widget->rect.y;
    sgc_widget_walk_to_root(widget, parent) {
        x += parent->rect.x;
        y += parent->rect.y;
    }
    *ox = x;
    *oy = y;
}

int sgc_widget_get_bounds(sgc_widget_t *widget, sgc_area_t *bounds) {
    sgc_check_param(widget);
    sgc_check_param(bounds);
    sgc_widget_get_origin_coords(widget, &bounds->left, &bounds->top);
    bounds->right = bounds->left + widget->rect.w - 1;
    bounds->bottom = bounds->top + widget->rect.h - 1;
    if (bounds->left > bounds->right || bounds->top > bounds->bottom)
        return -1;
    return 0;
}

void sgc_widget_set_coords(sgc_display_t *disp, sgc_widget_t *widget,
                           sgc_int_t x, sgc_int_t y) {
    sgc_check_param(disp);
    sgc_check_param(widget);
    sgc_invalidate_widget(disp, widget);
    widget->rect.x = x;
    widget->rect.y = y;
    sgc_invalidate_widget(disp, widget);
}

void sgc_widget_set_size(sgc_display_t *disp, sgc_widget_t *widget, sgc_int_t w,
                         sgc_int_t h) {
    sgc_check_param(disp);
    sgc_check_param(widget);
    sgc_invalidate_widget(disp, widget);
    if (w < 0)
        w = -w;
    if (h < 0)
        h = -h;
    widget->rect.w = w;
    widget->rect.h = h;
    sgc_invalidate_widget(disp, widget);
}

void sgc_widget_set_rect(sgc_display_t *disp, sgc_widget_t *widget, sgc_int_t x,
                         sgc_int_t y, sgc_int_t w, sgc_int_t h) {
    sgc_check_param(disp);
    sgc_check_param(widget);
    sgc_normalize_rect(&x, &y, &w, &h);
    sgc_invalidate_widget(disp, widget);
    sgc_set_rect(&widget->rect, x, y, w, h);
    sgc_invalidate_widget(disp, widget);
}
