/* port 11004: the stale texture check (see ps2x_texcheck_11004.h). Plain C. */
#include "ps2x_texcheck_11004.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

int ps2xTexCheck11004On(void)
{
    static int s_on = -1;
    if (s_on < 0)
    {
        const char *on = getenv("PS2X_11004_ON"), *off = getenv("PS2X_11004_OFF");
        s_on = (on && on[0] == '1' && !(off && off[0] == '1')) ? 1 : 0;
        fprintf(stderr, "[tex] port 11004: stale texture check %s\n",
                s_on ? "on (each drawn texture's GPU copy compared with the game's current picture)"
                     : "off (PS2X_11004_ON=1 for it; autotest.bat turns it on)");
    }
    return s_on;
}

int ps2xTexCheck11004PerFrame(void)
{
    static int s_n = 0;
    if (s_n == 0)
    {
        const char *e = getenv("PS2X_11004_PER_FRAME");
        int n = e ? atoi(e) : 2;
        if (n < 1)
            n = 1;
        if (n > 16)
            n = 16;
        s_n = n;
    }
    return s_n;
}

size_t ps2xTexCheck11004Diff(const uint8_t *gpu, size_t gpuStride, const uint8_t *src, int w, int h, int rgbOnly)
{
    size_t diff = 0;
    const size_t bytes = rgbOnly ? 3u : 4u;
    for (int y = 0; y < h; ++y)
    {
        /* the GPU copy holds the picture bottom row first (makeRaster: librw samples (u, 1 - v)) */
        const uint8_t *g = gpu + (size_t)y * gpuStride;
        const uint8_t *s = src + (size_t)(h - 1 - y) * (size_t)w * 4u;
        if (!rgbOnly && memcmp(g, s, (size_t)w * 4u) == 0)
            continue;
        for (int x = 0; x < w; ++x)
            if (memcmp(g + x * 4, s + x * 4, bytes) != 0)
                ++diff;
    }
    return diff;
}

/* what was already reported this run: a small open-addressing set of name+how hashes */
#define SEEN_11004 512
static uint64_t g_seen11004[SEEN_11004];
static int g_lines11004 = 0;
static int g_checked11004 = 0, g_stale11004 = 0, g_skipped11004 = 0;
static int64_t g_lastMs11004 = 0;

static uint64_t hash11004(const char *a, const char *b)
{
    uint64_t h = 1469598103934665603ull;
    for (const char *p = a; p && *p; ++p)
        h = (h ^ (uint8_t)*p) * 1099511628211ull;
    h = (h ^ 0xFFu) * 1099511628211ull;
    for (const char *p = b; p && *p; ++p)
        h = (h ^ (uint8_t)*p) * 1099511628211ull;
    return h ? h : 1u;
}

void ps2xTexCheck11004Report(const char *name, const char *how, const char *room, size_t diff, size_t total)
{
    const uint64_t h = hash11004(name, how);
    size_t i = (size_t)(h % SEEN_11004);
    for (int n = 0; n < SEEN_11004; ++n, i = (i + 1u) % SEEN_11004)
    {
        if (g_seen11004[i] == h)
            return; /* already said */
        if (g_seen11004[i] == 0u)
        {
            g_seen11004[i] = h;
            break;
        }
    }
    if (g_lines11004 >= 64)
        return;
    ++g_lines11004;
    fprintf(stderr, "[tex] port 11004: STALE texture %s in room %s: the %s differs from the game's current picture in %zu of %zu texels%s\n",
            name && *name ? name : "(no name)", room && *room ? room : "(unknown)", how ? how : "copy", diff, total,
            g_lines11004 == 64 ? " (64 lines: no more this run)" : "");
}

void ps2xTexCheck11004Count(int checked, int stale, int skipped)
{
    g_checked11004 += checked;
    g_stale11004 += stale;
    g_skipped11004 += skipped;
}

void ps2xTexCheck11004Tick(int64_t nowMs)
{
    if (g_lastMs11004 == 0)
    {
        g_lastMs11004 = nowMs;
        return;
    }
    if (nowMs - g_lastMs11004 < 10000) /* (port 11013: every 10 s, so a short test spot logs its room too) */
        return;
    g_lastMs11004 = nowMs;
    fprintf(stderr, "[tex] port 11004: last 10 s: %d drawn textures checked, %d stale, %d skipped (other size on the GPU / no picture)\n",
            g_checked11004, g_stale11004, g_skipped11004);
    g_checked11004 = g_stale11004 = g_skipped11004 = 0;
}
