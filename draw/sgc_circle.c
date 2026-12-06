// SPDX-License-Identifier: MIT
// Copyright (c) 2025-2026 Zhijian Yan

#include "sgc_circle.h"
#include "sgc_common.h"
#include "sgc_line.h"

/**
 * +-----------> X
 * |    6 7
 * | 5       8
 * | 4       1
 * |    3 2
 * v
 * Y
 */

void sgc_draw_circle_section(sgc_display_t *disp, sgc_int_t xc, sgc_int_t yc,
                             sgc_int_t r, sgc_int_t offset_x,
                             sgc_int_t offset_y, sgc_color_t color) {
    if (r == 0)
        return;
    sgc_int_t x, y, f, ddf_x, ddf_y;
    x = 0;
    y = r;
    f = 1 - r;
    ddf_x = 1;
    ddf_y = -2 * r;
    for (;;) {
        if (f >= 0) {
            --y;
            ddf_y += 2;
            f += ddf_y;
        }
        ++x;
        ddf_x += 2;
        f += ddf_x;
        if (x > y)
            break;
        sgc_draw_point(disp, xc + y + offset_x, yc + x + offset_y, color); // 1
        sgc_draw_point(disp, xc - y, yc + x + offset_y, color);            // 4
        sgc_draw_point(disp, xc - y, yc - x, color);                       // 5
        sgc_draw_point(disp, xc + y + offset_x, yc - x, color);            // 8
        if (x == y)
            break;
        sgc_draw_point(disp, xc + x + offset_x, yc + y + offset_y, color); // 2
        sgc_draw_point(disp, xc - x, yc + y + offset_y, color);            // 3
        sgc_draw_point(disp, xc - x, yc - y, color);                       // 6
        sgc_draw_point(disp, xc + x + offset_x, yc - y, color);            // 7
    }
}

void sgc_draw_filled_circle_section(sgc_display_t *disp, sgc_int_t xc,
                                    sgc_int_t yc, sgc_int_t r,
                                    sgc_int_t offset_x, sgc_int_t offset_y,
                                    sgc_color_t color) {
    if (r == 0)
        return;
    sgc_int_t x, y, f, ddf_x, ddf_y, len;
    x = 0;
    y = r;
    f = 1 - r;
    ddf_x = 1;
    ddf_y = -2 * r;
    for (;;) {
        if (f >= 0) {
            len = x + x + offset_x + 1;
            sgc_draw_hline(disp, xc - x, yc + y + offset_y, len, color); // 3, 2
            sgc_draw_hline(disp, xc - x, yc - y, len, color);            // 6, 7
            --y;
            ddf_y += 2;
            f += ddf_y;
        }
        ++x;
        ddf_x += 2;
        f += ddf_x;
        if (x > y)
            break;
        len = y + y + offset_x + 1;
        sgc_draw_hline(disp, xc - y, yc + x + offset_y, len, color); // 4, 1
        sgc_draw_hline(disp, xc - y, yc - x, len, color);            // 5, 8
        if (x == y)
            break;
    }
}

static void sgc_draw_circle_with_offset(sgc_display_t *disp, sgc_int_t xc,
                                        sgc_int_t yc, sgc_int_t r,
                                        sgc_int_t offset, sgc_int_t is_filled,
                                        sgc_color_t color) {
    if (is_filled == 0 && r > 0) {
        if (offset == 0) {
            sgc_draw_point(disp, xc + r, yc, color); // 8, 1
            sgc_draw_point(disp, xc, yc + r, color); // 3, 2
            sgc_draw_point(disp, xc - r, yc, color); // 5, 4
            sgc_draw_point(disp, xc, yc - r, color); // 6, 7
        }
        sgc_draw_circle_section(disp, xc, yc, r, offset, offset, color);
    } else {
        if (offset == 0)
            sgc_draw_hline(disp, xc - r, yc, r + r + 1, color);
        sgc_draw_filled_circle_section(disp, xc, yc, r, offset, offset, color);
    }
}

void sgc_draw_circle(sgc_display_t *disp, sgc_int_t xc, sgc_int_t yc,
                     sgc_int_t r, sgc_int_t is_filled, sgc_color_t color) {
    sgc_check_param(disp);
    if (r < 0)
        r = -r;
    sgc_logical_offset(xc, yc);
    if (!sgc_area_intersects(&disp->clip_area, xc - r, yc - r, xc + r, yc + r))
        return;
    xc -= disp->logical_x;
    yc -= disp->logical_y;
    sgc_draw_circle_with_offset(disp, xc, yc, r, 0, is_filled, color);
}

void sgc_draw_circle_with_diameter(sgc_display_t *disp, sgc_int_t x,
                                   sgc_int_t y, sgc_int_t d,
                                   sgc_int_t is_filled, sgc_color_t color) {
    sgc_check_param(disp);
    if (d < 0)
        d = -d;
    if (d == 2) {
        sgc_draw_hline(disp, x, y, 2, color);
        sgc_draw_hline(disp, x, y + 1, 2, color);
        return;
    }
    sgc_logical_offset(x, y);
    if (!sgc_area_intersects(&disp->clip_area, x, y, x + d - 1, y + d - 1))
        return;
    x -= disp->logical_x;
    y -= disp->logical_y;
    sgc_int_t r = d >> 1;
    if (d & 0x1)
        sgc_draw_circle_with_offset(disp, x + r, y + r, r, 0, is_filled, color);
    else
        sgc_draw_circle_with_offset(disp, x + r, y + r, r, -1, is_filled,
                                    color);
}

void sgc_draw_ellipse_section(sgc_display_t *disp, sgc_int_t xc, sgc_int_t yc,
                              sgc_int_t rx, sgc_int_t ry, sgc_color_t color) {
    sgc_int_t x, y, err, rxrx2, ryry2, xchg, ychg, stopx, stopy;
    rxrx2 = (rx * rx) << 1;
    ryry2 = (ry * ry) << 1;
    x = rx;
    y = 0;
    xchg = (1 - rx - rx) * (ryry2 >> 1);
    ychg = rxrx2 >> 1;
    err = 0;
    stopx = ryry2 * rx;
    stopy = 0;
    while (1) {
        ++y;
        stopy += rxrx2;
        err += ychg;
        ychg += rxrx2;
        if (2 * err + xchg > 0) {
            --x;
            stopx -= ryry2;
            err += xchg;
            xchg += ryry2;
        }
        if (stopx <= stopy)
            break;
        sgc_draw_point(disp, xc + x, yc + y, color); // 1
        sgc_draw_point(disp, xc - x, yc + y, color); // 4
        sgc_draw_point(disp, xc - x, yc - y, color); // 5
        sgc_draw_point(disp, xc + x, yc - y, color); // 8
    }
    x = 0;
    y = ry;
    ychg = (1 - ry - ry) * (rxrx2 >> 1);
    xchg = ryry2 >> 1;
    err = 0;
    stopy = rxrx2 * ry;
    stopx = 0;
    while (1) {
        ++x;
        stopx += ryry2;
        err += xchg;
        xchg += ryry2;
        if (2 * err + ychg > 0) {
            --y;
            stopy -= rxrx2;
            err += ychg;
            ychg += rxrx2;
        }
        if (stopx >= stopy)
            break;
        sgc_draw_point(disp, xc + x, yc + y, color); // 2
        sgc_draw_point(disp, xc - x, yc + y, color); // 3
        sgc_draw_point(disp, xc - x, yc - y, color); // 6
        sgc_draw_point(disp, xc + x, yc - y, color); // 7
    }
    if (stopx == stopy) {
        sgc_draw_point(disp, xc + x, yc + y, color); // 1, 2
        sgc_draw_point(disp, xc - x, yc + y, color); // 3, 4
        sgc_draw_point(disp, xc - x, yc - y, color); // 5, 6
        sgc_draw_point(disp, xc + x, yc - y, color); // 7, 8
    }
}

void sgc_draw_filled_ellipse_section(sgc_display_t *disp, sgc_int_t xc,
                                     sgc_int_t yc, sgc_int_t rx, sgc_int_t ry,
                                     sgc_color_t color) {
    sgc_int_t x = 0, y = ry, d1, d2;
    sgc_int_t rx_2 = rx * rx;
    sgc_int_t ry_2 = ry * ry;
    d1 = 4 * ry_2 + rx_2 * (1 - 4 * ry);
    while (2 * ry_2 * (x + 1) < rx_2 * (2 * y - 1)) {
        if (d1 <= 0) {
            d1 += 4 * ry_2 * (2 * x + 3);
            ++x;
            sgc_draw_point(disp, xc + x, yc + y, color);
            sgc_draw_point(disp, xc + x, yc - y, color);
            sgc_draw_point(disp, xc - x, yc + y, color);
            sgc_draw_point(disp, xc - x, yc - y, color);
        } else {
            d1 += 4 * (ry_2 * (2 * x + 3) + rx_2 * (-2 * y + 2));
            ++x;
            --y;
            sgc_draw_hline(disp, xc + 1, yc + y, x, color);
            sgc_draw_hline(disp, xc + 1, yc - y, x, color);
            sgc_draw_hline(disp, xc - x, yc + y, x, color);
            sgc_draw_hline(disp, xc - x, yc - y, x, color);
        }
    }
    d2 = ry_2 * (2 * x + 1) * (2 * x + 1) +
         4 * (rx_2 * (y - 1) * (y - 1) - rx_2 * ry_2);
    while (y > 0) {
        if (d2 <= 0) {
            d2 += 4 * (ry_2 * (2 * x + 2) + rx_2 * (-2 * y + 3));
            ++x;
            --y;
        } else {
            d2 += 4 * (rx_2 * (-2 * y + 3));
            --y;
        }
        sgc_draw_hline(disp, xc + 1, yc + y, x, color);
        sgc_draw_hline(disp, xc + 1, yc - y, x, color);
        sgc_draw_hline(disp, xc - x, yc + y, x, color);
        sgc_draw_hline(disp, xc - x, yc - y, x, color);
    }
}

void sgc_draw_ellipse(sgc_display_t *disp, sgc_int_t xc, sgc_int_t yc,
                      sgc_int_t rx, sgc_int_t ry, sgc_int_t is_filled,
                      sgc_color_t color) {
    sgc_check_param(disp);
    if (rx < 0)
        rx = -rx;
    if (ry < 0)
        ry = -ry;
    sgc_logical_offset(xc, yc);
    if (!sgc_area_intersects(&disp->clip_area, xc - rx, yc - ry, xc + rx,
                             yc + ry))
        return;
    xc -= disp->logical_x;
    yc -= disp->logical_y;
    if (is_filled == 0 && rx > 0 && ry > 0) {
        sgc_draw_point(disp, xc + rx, yc, color); // 1, 2
        sgc_draw_point(disp, xc, yc + ry, color); // 3, 4
        sgc_draw_point(disp, xc - rx, yc, color); // 5, 6
        sgc_draw_point(disp, xc, yc - ry, color); // 7, 8
        sgc_draw_ellipse_section(disp, xc, yc, rx, ry, color);
    } else {
        sgc_draw_point(disp, xc, yc, color);          // (xc, yc)
        sgc_draw_hline(disp, xc + 1, yc, rx, color);  // 8, 1
        sgc_draw_vline(disp, xc, yc + 1, ry, color);  // 2, 3
        sgc_draw_hline(disp, xc - 1, yc, -rx, color); // 4, 5
        sgc_draw_vline(disp, xc, yc - 1, -ry, color); // 6, 7
        sgc_draw_filled_ellipse_section(disp, xc, yc, rx, ry, color);
    }
}
