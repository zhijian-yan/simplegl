// SPDX-License-Identifier: MIT
// Copyright (c) 2025-2026 Zhijian Yan

#ifndef SGC_CORE_H
#define SGC_CORE_H

#include "sgc_types.h"

#ifdef __cplusplus
extern "C" {
#endif

int sgc_draw(sgc_display_t *disp, sgc_area_t *flush_area, uint16_t elapsed);
int sgc_set_clip_area(sgc_display_t *disp, sgc_int_t left, sgc_int_t top,
                      sgc_int_t right, sgc_int_t bottom);
void sgc_restore_clip_area(sgc_display_t *disp);
void sgc_invalidate_area(sgc_display_t *disp, sgc_int_t left, sgc_int_t top,
                         sgc_int_t right, sgc_int_t bottom);
int sgc_invalidate_widget(sgc_display_t *disp, sgc_widget_t *widget);
void sgc_invalidate_display(sgc_display_t *disp);
void sgc_set_invalidate_full_screen(sgc_display_t *disp, uint8_t enable);

#ifdef __cplusplus
}
#endif

#endif
