/* port 11760: TEXTURE QUALITY (see ps2x_texq_11760.h). Plain C. */
#include "ps2x_texq_11760.h"

#include <math.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

static int s_level11760 = 0;
static unsigned long s_made11760 = 0; /* textures given our small copies (for the log) */

int ps2xTexQ11760Available(void)
{
#if defined(__vita__) || defined(__3DS__) || defined(_3DS)
    return 0;
#else
    static int v = -1;
    if (v < 0)
    {
        const char *e = getenv("PS2X_11760_OFF");
        v = e && e[0] == '1' ? 0 : 1;
        fprintf(stderr, "[librw] port 11760: TEXTURE QUALITY %s\n",
                v ? "available (PC SETTINGS > Graphics; PS2X_11760_OFF=1: never applied)" : "never applied (PS2X_11760_OFF=1)");
    }
    return v;
#endif
}

static const char *const kIni11760[kTexQ11760Count] = {"original", "sharp"};
static const char *const kMenu11760[kTexQ11760Count] = {"ORIGINAL", "SHARP"};

int ps2xTexQ11760Level(void) { return s_level11760; }
void ps2xTexQ11760SetLevel(int level) { s_level11760 = level < 0 || level >= kTexQ11760Count ? 0 : level; }
int ps2xTexQ11760Wanted(void) { return s_level11760 > 0 && ps2xTexQ11760Available(); }
const char *ps2xTexQ11760IniName(int level) { return kIni11760[level < 0 || level >= kTexQ11760Count ? 0 : level]; }
const char *ps2xTexQ11760MenuName(int level) { return kMenu11760[level < 0 || level >= kTexQ11760Count ? 0 : level]; }

int ps2xTexQ11760Parse(const char *t)
{
    if (!t)
        return 0;
    while (*t == ' ' || *t == '\t')
        ++t;
    if (t[0] == '1' || t[0] == 's' || t[0] == 'S')
        return kTexQ11760Sharp;
    return kTexQ11760Original;
}

/* 8-bit sRGB-ish (gamma 2.2) <-> linear, by table one way and by search-free maths the other */
static float s_lin11760[256];
static void tables11760(void)
{
    static int done = 0;
    int i;
    if (done)
        return;
    for (i = 0; i < 256; ++i)
        s_lin11760[i] = powf((float)i / 255.0f, 2.2f);
    done = 1;
}
static unsigned char enc11760(float lin)
{
    float v;
    if (lin <= 0.0f)
        return 0;
    if (lin >= 1.0f)
        return 255;
    v = powf(lin, 1.0f / 2.2f) * 255.0f + 0.5f;
    return (unsigned char)(v > 255.0f ? 255.0f : v);
}

int ps2xTexQ11760Mips(const unsigned char *rgba, int w, int h, Ps2xTexQ11760Put put, void *user)
{
    unsigned char *a, *b;
    const unsigned char *src;
    int level = 0, sw = w, sh = h;
    if (!ps2xTexQ11760Wanted() || !rgba || !put || w <= 0 || h <= 0 || (w == 1 && h == 1))
        return 0;
    tables11760();
    a = (unsigned char *)malloc((size_t)((w + 1) / 2) * (size_t)((h + 1) / 2) * 4u);
    b = (unsigned char *)malloc((size_t)((w + 3) / 4) * (size_t)((h + 3) / 4) * 4u + 4u);
    if (!a || !b)
    {
        free(a);
        free(b);
        return 0;
    }
    src = rgba;
    while (sw > 1 || sh > 1)
    {
        const int dw = sw > 1 ? sw / 2 : 1, dh = sh > 1 ? sh / 2 : 1;
        unsigned char *dst = (level & 1) ? b : a;
        int x, y;
        for (y = 0; y < dh; ++y)
            for (x = 0; x < dw; ++x)
            {
                /* the 2 x 2 (1 x 2 / 2 x 1 at a 1-wide edge) above, colour weighted by alpha in linear light */
                const int x0 = sw > 1 ? 2 * x : x, y0 = sh > 1 ? 2 * y : y;
                const int x1 = sw > 1 ? x0 + 1 : x0, y1 = sh > 1 ? y0 + 1 : y0;
                const unsigned char *p[4];
                float r = 0.0f, g = 0.0f, bl = 0.0f, al = 0.0f, wsum = 0.0f;
                int k;
                p[0] = src + ((size_t)y0 * (size_t)sw + (size_t)x0) * 4u;
                p[1] = src + ((size_t)y0 * (size_t)sw + (size_t)x1) * 4u;
                p[2] = src + ((size_t)y1 * (size_t)sw + (size_t)x0) * 4u;
                p[3] = src + ((size_t)y1 * (size_t)sw + (size_t)x1) * 4u;
                for (k = 0; k < 4; ++k)
                {
                    const float wa = (float)p[k][3] / 255.0f;
                    r += s_lin11760[p[k][0]] * wa;
                    g += s_lin11760[p[k][1]] * wa;
                    bl += s_lin11760[p[k][2]] * wa;
                    al += (float)p[k][3];
                    wsum += wa;
                }
                {
                    unsigned char *o = dst + ((size_t)y * (size_t)dw + (size_t)x) * 4u;
                    if (wsum > 1e-6f)
                    {
                        o[0] = enc11760(r / wsum);
                        o[1] = enc11760(g / wsum);
                        o[2] = enc11760(bl / wsum);
                    }
                    else /* all clear: the plain average, so filtering into it doesn't pull in black */
                    {
                        o[0] = (unsigned char)((p[0][0] + p[1][0] + p[2][0] + p[3][0] + 2) / 4);
                        o[1] = (unsigned char)((p[0][1] + p[1][1] + p[2][1] + p[3][1] + 2) / 4);
                        o[2] = (unsigned char)((p[0][2] + p[1][2] + p[2][2] + p[3][2] + 2) / 4);
                    }
                    o[3] = (unsigned char)(al / 4.0f + 0.5f);
                }
            }
        ++level;
        put(level, dw, dh, dst, user);
        src = dst;
        sw = dw;
        sh = dh;
        if (level == 1)
        {
            /* (from level 2 on the two buffers take turns; b was sized for level 2, the largest after a) */
        }
    }
    free(a);
    free(b);
    if (++s_made11760 == 1u || (s_made11760 % 500u) == 0u)
        fprintf(stderr, "[librw] port 11760: TEXTURE QUALITY SHARP: %lu texture(s) given their small copies here\n", s_made11760);
    return level;
}
