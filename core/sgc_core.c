// SPDX-License-Identifier: MIT
// Copyright (c) 2025-2026 Zhijian Yan

#include "sgc_core.h"
#include "draw/sgc_common.h"
#include "sgc_animation.h"
#include "sgc_list.h"
#include "sgc_port.h"

#define SGC_STATE_SLICE_PREPARE    0
#define SGC_STATE_SLICE_RUNNING    1

#define SGC_STATE_DIRTY_IDLE       0
#define SGC_STATE_DIRTY_FLUSHING   1

#define SGC_FLAG_DIRTY_FULL        0
#define SGC_FLAG_DIRTY_FULL_SCREEN 1
#define SGC_DIRTY_FLAG_SHIFT       0
#define SGC_DIRTY_FLAG_MASK        0x03U

void sgc_animation_apply(sgc_display_t *disp, sgc_animation_t *anim,
                         uint16_t elapsed);

static inline void sgc_area_get_intersect(sgc_area_t *area, sgc_int_t left,
                                          sgc_int_t top, sgc_int_t right,
                                          sgc_int_t bottom) {
    if (area->left < left)
        area->left = left;
    if (area->top < top)
        area->top = top;
    if (area->right > right)
        area->right = right;
    if (area->bottom > bottom)
        area->bottom = bottom;
}

static inline void sgc_area_get_union(sgc_area_t *area, sgc_int_t left,
                                      sgc_int_t top, sgc_int_t right,
                                      sgc_int_t bottom) {
    if (area->left > left)
        area->left = left;
    if (area->top > top)
        area->top = top;
    if (area->right < right)
        area->right = right;
    if (area->bottom < bottom)
        area->bottom = bottom;
}

static inline int sgc_area_set_intersect(sgc_area_t *area, sgc_int_t left,
                                         sgc_int_t top, sgc_int_t right,
                                         sgc_int_t bottom) {
    if (!sgc_area_intersects(area, left, top, right, bottom))
        return 0;
    sgc_area_get_intersect(area, left, top, right, bottom);
    return 1;
}

static inline int sgc_area_set_union(sgc_area_t *area, sgc_int_t left,
                                     sgc_int_t top, sgc_int_t right,
                                     sgc_int_t bottom) {
    if (!sgc_area_intersects(area, left, top, right, bottom))
        return 0;
    sgc_area_get_union(area, left, top, right, bottom);
    return 1;
}

static void sgc_merge_dirty(sgc_dirty_t *dirty) {
    sgc_area_t *areas = dirty->dirty_pending_areas;
    uint8_t count = dirty->pending_count;
    uint8_t merged = 0;
    for (uint8_t i = 0; i < count; ++i) {
        sgc_area_t area = areas[i];
        uint8_t j = 0;
        while (j < merged) {
            if (!sgc_area_set_union(&areas[j], area.left, area.top, area.right,
                                    area.bottom)) {
                ++j;
                continue;
            }
            area = areas[j];
            --merged;
            areas[j] = areas[merged];
            j = 0;
        }
        areas[merged] = area;
        ++merged;
    }
    dirty->pending_count = merged;
}

static inline void sgc_dirty_page_align(sgc_area_t *area,
                                        sgc_int_t pixel_shift) {
    if (pixel_shift) {
        sgc_int_t mask = (1U << pixel_shift) - 1U;
        area->top &= ~mask;
        area->bottom |= mask;
    }
}

static void sgc_invalidate_root(sgc_display_t *disp) {
    sgc_rect_t *root_rect = &disp->root.rect;
    sgc_set_area(&disp->dirty.dirty_areas[0], root_rect->x, root_rect->y,
                 root_rect->x + root_rect->w - 1,
                 root_rect->y + root_rect->h - 1);
    sgc_dirty_page_align(&disp->dirty.dirty_areas[0], disp->fb.pixel_shift);
    disp->dirty.dirty_count = 1;
}

void sgc_invalidate_area(sgc_display_t *disp, sgc_int_t left, sgc_int_t top,
                         sgc_int_t right, sgc_int_t bottom) {
    sgc_check_param(disp);
    sgc_dirty_t *dirty = &disp->dirty;
    sgc_area_t area;
    sgc_rect2area(&disp->root.rect, &area);
    if (!sgc_area_set_intersect(&area, left, top, right, bottom))
        return;
    sgc_dirty_page_align(&area, disp->fb.pixel_shift);
    int lock_state = sgc_lock();
    if (dirty->dirty_count == dirty->dirty_cap)
        dirty->flag_full = 1;
    if (dirty->flag_full) {
        dirty->dirty_count = 1;
        sgc_unlock(lock_state);
        return;
    }
    sgc_set_area(&dirty->dirty_areas[dirty->dirty_count], area.left, area.top,
                 area.right, area.bottom);
    dirty->dirty_count += 1;
    sgc_unlock(lock_state);
}

int sgc_invalidate_widget(sgc_display_t *disp, sgc_widget_t *widget) {
    sgc_check_param(disp);
    if (!widget)
        return -1;
    sgc_area_t area = {0};
    if (sgc_widget_get_bounds(widget, &area))
        return -1;
    sgc_invalidate_area(disp, area.left, area.top, area.right, area.bottom);
    return 0;
}

void sgc_invalidate_display(sgc_display_t *disp) {
    sgc_check_param(disp);
    sgc_invalidate_root(disp);
}

static int sgc_slice(sgc_display_t *disp, sgc_area_t *dirty_area) {
    sgc_slice_t *slice = &disp->slice;
    if (slice->slice_state == SGC_STATE_SLICE_PREPARE) {
        sgc_area2rect(dirty_area, &slice->slice_rect);
        slice->slice_height = 0;
        slice->slice_state = SGC_STATE_SLICE_RUNNING;
    }
    if (slice->slice_state == SGC_STATE_SLICE_RUNNING) {
        sgc_int_t slice_w, slice_h;
        disp->buffer_x = slice->slice_rect.x;
        disp->buffer_y = slice->slice_rect.y + slice->slice_height;
        slice_w = slice->slice_rect.w;
        size_t slice_num = (disp->fb.pixel_num / slice->slice_rect.w)
                           << disp->fb.pixel_shift;
        sgc_int_t slice_need = slice->slice_rect.h - slice->slice_height;
        slice_h = (slice_need <= slice_num) ? slice_need : (sgc_int_t)slice_num;
        disp->fb.slice_width = slice_w;
        slice->slice_height += slice_h;
        sgc_set_area(&slice->slice_area, disp->buffer_x, disp->buffer_y,
                     disp->buffer_x + slice_w - 1,
                     disp->buffer_y + slice_h - 1);
        if (slice->slice_height == slice->slice_rect.h) {
            slice->slice_state = SGC_STATE_SLICE_PREPARE;
            return 1;
        }
    }
    return 0;
}

static void sgc_animation_process(sgc_display_t *disp, uint16_t elapsed) {
    struct sgc_list_head *pos;
    struct sgc_list_head *next;
    sgc_list_for_each_safe(pos, next, &disp->anim_head) {
        sgc_animation_t *anim = sgc_list_entry(pos, sgc_animation_t, node);
        sgc_animation_apply(disp, anim, elapsed);
    }
}

static void sgc_draw_process(sgc_display_t *disp, sgc_widget_t *widget,
                             sgc_int_t ox, sgc_int_t oy,
                             const sgc_area_t *parent_bounds) {
    sgc_area_t bounds = *parent_bounds;
    if (!sgc_area_set_intersect(&bounds, ox, oy, ox + widget->rect.w - 1,
                                oy + widget->rect.h - 1))
        return;
    disp->logical_x = ox;
    disp->logical_y = oy;
    disp->widget_bounds = bounds;
    disp->clip_area = bounds;
    if (widget->cls->draw)
        widget->cls->draw(disp, widget);
    sgc_widget_t *child;
    sgc_list_for_each_entry(child, sgc_widget_t, &widget->children, sibling) {
        sgc_draw_process(disp, child, ox + child->rect.x, oy + child->rect.y,
                         &bounds);
    }
}

static int sgc_draw_dirty(sgc_display_t *disp, sgc_widget_t *invalidate_widget,
                          sgc_area_t *dirty_area, sgc_area_t *flush_area) {
    int ret = sgc_slice(disp, dirty_area);
    if (flush_area)
        *flush_area = disp->slice.slice_area;
    sgc_int_t ox, oy;
    sgc_widget_get_origin_coords(invalidate_widget, &ox, &oy);
    sgc_draw_process(disp, invalidate_widget, ox, oy, &disp->slice.slice_area);
    return ret;
}

int sgc_draw(sgc_display_t *disp, sgc_area_t *flush_area, uint16_t elapsed) {
    sgc_check_param(disp);
    sgc_dirty_t *dirty = &disp->dirty;
    if (dirty->state == SGC_STATE_DIRTY_IDLE) {
        sgc_animation_process(disp, elapsed);
        if (dirty->dirty_count) {
            int lock_state = sgc_lock();
            // full refresh
            if (dirty->flag_full)
                sgc_invalidate_root(disp);
            // switch buffer
            sgc_area_t *temp = dirty->dirty_areas;
            dirty->dirty_areas = dirty->dirty_pending_areas;
            dirty->dirty_pending_areas = temp;
            dirty->pending_count = dirty->dirty_count;
            // reset dirty
            dirty->dirty_count = 0;
            dirty->flag_full = 0;
            sgc_unlock(lock_state);
            // merge dirty
            sgc_merge_dirty(dirty);
            // switch state
            dirty->state = SGC_STATE_DIRTY_FLUSHING;
            // a frame start
            if (disp->frame_start)
                disp->frame_start(disp->user_data);
        }
    }
    if (dirty->state == SGC_STATE_DIRTY_FLUSHING) {
        if (sgc_draw_dirty(
                disp, &disp->root,
                &disp->dirty.dirty_pending_areas[dirty->pending_count - 1],
                flush_area)) {
            dirty->pending_count -= 1;
        }
        // a frame end
        if (dirty->pending_count == 0) {
            disp->frame_count += 1;
            if (disp->frame_end)
                disp->frame_end(disp->user_data);
            // switch state
            dirty->state = SGC_STATE_DIRTY_IDLE;
        }
        return 1;
    }
    return 0;
}

int sgc_set_clip_area(sgc_display_t *disp, sgc_int_t left, sgc_int_t top,
                      sgc_int_t right, sgc_int_t bottom) {
    sgc_check_param(disp);
    disp->clip_area = disp->widget_bounds;
    return sgc_area_set_intersect(&disp->clip_area, left, top, right, bottom);
}

void sgc_restore_clip_area(sgc_display_t *disp) {
    sgc_check_param(disp);
    disp->clip_area = disp->widget_bounds;
}

void sgc_set_invalidate_full_screen(sgc_display_t *disp, uint8_t enable) {
    sgc_check_param(disp);
    disp->dirty.flag_full = enable;
}
