/* Screen layouts: composes the stacked DS frame (top, then bottom) into the
 * output picture, and maps output coordinates back to the touchscreen.
 * All rectangles are in 1x DS pixels. */
#ifndef DUALSEEDDS_SCREEN_LAYOUT_H
#define DUALSEEDDS_SCREEN_LAYOUT_H

#include <stdint.h>
#include <string.h>

#define SL_W 256
#define SL_H 192
#define SL_MAX_SIDE (SL_W * 3 + 90)

typedef struct { int x, y, w, h, bottom; } sl_rect_t;
typedef struct {
    int w, h;          /* picture size before rotation */
    int rotation;      /* 0, 90, 180, 270 degrees clockwise */
    int count;
    sl_rect_t r[3];
} sl_layout_t;

static void sl_add(sl_layout_t *l, int x, int y, int scale, int bottom)
{
    sl_rect_t r = { x, y, SL_W * scale, SL_H * scale, bottom };
    l->r[l->count++] = r;
}

static void sl_build(sl_layout_t *l, const char *name, int gap, int swap, int rotation)
{
    int first = swap ? 1 : 0, second = !first;

    memset(l, 0, sizeof *l);
    l->rotation = rotation;
    if (!strcmp(name, "left_right")) {
        l->w = SL_W * 2 + gap;
        l->h = SL_H;
        sl_add(l, 0, 0, 1, first);
        sl_add(l, SL_W + gap, 0, 1, second);
    } else if (!strcmp(name, "single")) {
        l->w = SL_W;
        l->h = SL_H;
        sl_add(l, 0, 0, 1, first);
    } else if (!strcmp(name, "hybrid")) {
        l->w = SL_W * 3 + gap;
        l->h = SL_H * 2;
        sl_add(l, 0, 0, 2, first);
        sl_add(l, SL_W * 2 + gap, 0, 1, 0);
        sl_add(l, SL_W * 2 + gap, SL_H, 1, 1);
    } else { /* top_bottom */
        l->w = SL_W;
        l->h = SL_H * 2 + gap;
        sl_add(l, 0, 0, 1, first);
        sl_add(l, 0, SL_H + gap, 1, second);
    }
}

static int sl_out_w(const sl_layout_t *l) { return l->rotation % 180 ? l->h : l->w; }
static int sl_out_h(const sl_layout_t *l) { return l->rotation % 180 ? l->w : l->h; }

/* Picture that needs no composing: the stacked source can be shown as is. */
static int sl_is_native(const sl_layout_t *l)
{
    return !l->rotation && l->w == SL_W && l->h == SL_H * 2 && !l->r[0].bottom;
}

/* dst must hold sl_out_w * sl_out_h * scale * scale pixels. */
static void sl_compose(const sl_layout_t *l, uint32_t *dst, const uint32_t *src,
                       unsigned scale)
{
    const int s = (int)scale;
    const int sw = SL_W * s, sh = SL_H * s;
    const int w = l->w * s, h = l->h * s;
    const int ow = sl_out_w(l) * s, oh = sl_out_h(l) * s;
    int i, x, y;

    memset(dst, 0, (size_t)ow * oh * sizeof *dst);
    for (i = 0; i < l->count; i++) {
        const sl_rect_t *r = &l->r[i];
        const uint32_t *screen = src + (size_t)r->bottom * sw * sh;
        const int rw = r->w * s, rh = r->h * s;

        for (y = 0; y < rh; y++) {
            const uint32_t *line = screen + (size_t)(y * sh / rh) * sw;
            const int py = r->y * s + y;

            if (!l->rotation && rw == sw) {
                memcpy(dst + (size_t)py * ow + r->x * s, line, (size_t)sw * sizeof *dst);
                continue;
            }
            for (x = 0; x < rw; x++) {
                const int px = r->x * s + x;
                int dx = px, dy = py;

                if (l->rotation == 90) { dx = h - 1 - py; dy = px; }
                else if (l->rotation == 180) { dx = w - 1 - px; dy = h - 1 - py; }
                else if (l->rotation == 270) { dx = py; dy = w - 1 - px; }
                dst[(size_t)dy * ow + dx] = line[x * sw / rw];
            }
        }
    }
}

/* Output pixel (1x units) to bottom-screen coordinates; 0 if not on it. */
static int sl_touch(const sl_layout_t *l, int ox, int oy, int *tx, int *ty)
{
    int x = ox, y = oy, i;

    if (l->rotation == 90) { x = oy; y = l->h - 1 - ox; }
    else if (l->rotation == 180) { x = l->w - 1 - ox; y = l->h - 1 - oy; }
    else if (l->rotation == 270) { x = l->w - 1 - oy; y = ox; }

    for (i = 0; i < l->count; i++) {
        const sl_rect_t *r = &l->r[i];
        if (r->bottom && x >= r->x && y >= r->y && x < r->x + r->w && y < r->y + r->h) {
            *tx = (x - r->x) * SL_W / r->w;
            *ty = (y - r->y) * SL_H / r->h;
            return 1;
        }
    }
    return 0;
}

#endif
