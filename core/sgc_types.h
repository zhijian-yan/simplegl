// SPDX-License-Identifier: MIT
// Copyright (c) 2025-2026 Zhijian Yan

#ifndef SGC_TYPES_H
#define SGC_TYPES_H

#include <assert.h>
#include <stdint.h>
#include <string.h>

#ifdef __cplusplus
extern "C" {
#endif

typedef int16_t sgc_int_t;
typedef uint32_t sgc_color_t;

#define sgc_check_param(param) assert((param) != 0)

#define sgc_flag_get(type, param, shift, flag) \
    ((param) & (type)((type)1U << ((flag) + (shift))))
#define sgc_flag_set(type, param, shift, flag) \
    ((param) |= (type)((type)1U << ((flag) + (shift))))
#define sgc_flag_reset(type, param, shift, flag) \
    ((param) &= (type) ~(type)((type)1U << ((flag) + (shift))))

typedef enum {
    SGC_MONO_BLACK = 0,
    SGC_MONO_WHITE = 1,
    SGC_MONO_INVERT = 2,
} sgc_mono_color_t;

typedef enum {
    SGC_DIR_UP = 0,
    SGC_DIR_RIGHT,
    SGC_DIR_DOWN,
    SGC_DIR_LEFT,
} sgc_dir_t;

#define SGC_DIR_DEFAULT SGC_DIR_UP

/**
 * alignment:
 *
 *     up_left           up_center           up_right
 *             +-------------+-------------+
 *             |                           |
 *             |                           |
 * left_center +        center(x,y)        + right_center
 *             |                           |
 *             |                           |
 *             +-------------+-------------+
 *   down_left          down_center          down_right
 */

typedef enum {
    SGC_ALIGN_UP_LEFT = 0,
    SGC_ALIGN_UP_RIGHT,
    SGC_ALIGN_DOWN_LEFT,
    SGC_ALIGN_DOWN_RIGHT,
    SGC_ALIGN_CENTER,
    SGC_ALIGN_UP_CENTER,
    SGC_ALIGN_DOWN_CENTER,
    SGC_ALIGN_LEFT_CENTER,
    SGC_ALIGN_RIGHT_CENTER,
} sgc_align_t;

#define SGC_ALIGN_DEFAULT SGC_ALIGN_UP_LEFT

typedef struct {
    sgc_int_t left;
    sgc_int_t top;
    sgc_int_t right;
    sgc_int_t bottom;
} sgc_area_t;

typedef struct {
    sgc_int_t x;
    sgc_int_t y;
    sgc_int_t w;
    sgc_int_t h;
} sgc_rect_t;

struct sgc_list_head {
    struct sgc_list_head *next;
    struct sgc_list_head *prev;
};

typedef struct sgc_display sgc_display_t;
typedef struct sgc_widget sgc_widget_t;
typedef struct sgc_animation sgc_animation_t;

#ifdef __cplusplus
}
#endif

#endif
