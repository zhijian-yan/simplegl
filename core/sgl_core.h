// SPDX-License-Identifier: MIT
// Copyright (c) 2025-2026 Zhijian Yan

#ifndef SGL_CORE_H
#define SGL_CORE_H

#include "display/sgl_display.h"

#ifdef __cplusplus
extern "C" {
#endif

int sgl_draw(sgl_display_t *disp, sgl_area_t *flush_area, uint16_t elapsed);
int sgl_set_clip_area(sgl_display_t *disp, sgl_int_t left, sgl_int_t top,
                      sgl_int_t right, sgl_int_t bottom);
void sgl_restore_clip_area(sgl_display_t *disp);
void sgl_invalidate_area(sgl_display_t *disp, sgl_int_t left, sgl_int_t top,
                         sgl_int_t right, sgl_int_t bottom);
int sgl_invalidate_widget(sgl_display_t *disp, sgl_widget_t *widget);
void sgl_invalidate_display(sgl_display_t *disp);
void sgl_set_invalidate_full_screen(sgl_display_t *disp, uint8_t enable);

#ifdef __cplusplus
}
#endif

#endif
