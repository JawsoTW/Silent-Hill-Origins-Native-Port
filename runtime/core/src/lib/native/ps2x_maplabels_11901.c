/* port 11901: the map screen's words drawn sharp (ps2x_maplabels_11901.h says what and why) */
#include "ps2x_maplabels_11901.h"
#include <stdlib.h>
#include <string.h>

int ps2xMapLabels11901On(void)
{
    static int v = -1;
    if (v < 0)
    {
        const char *e = getenv("PS2X_11901_OFF");
        v = (e && e[0] == '1') ? 0 : 1;
    }
    return v;
}

uint64_t ps2xMapLabelsKey11901(const uint8_t *rgba, int w, int h)
{
    uint64_t k = 0xCBF29CE484222325ull;
    const size_t n = (size_t)w * (size_t)h;
    size_t i, b;
    if (!rgba || w <= 0 || h <= 0)
        return 0;
    for (i = 0; i + 8u <= n; i += 8u)
    {
        uint64_t word = 0;
        for (b = 0; b < 8u; ++b)
            word |= (uint64_t)rgba[(i + b) * 4u + 3u] << (8u * b);
        k ^= word;
        k *= 0x100000001B3ull;
        k ^= k >> 29;
    }
    return k;
}

/* the next number on the line (skips spaces); 0 = none */
static int num11901(const char **p, const char *end, double *out)
{
    const char *s = *p;
    char buf[48];
    size_t m = 0;
    while (s < end && (*s == ' ' || *s == '\t'))
        ++s;
    while (s < end && m + 1u < sizeof buf && ((*s >= '0' && *s <= '9') || *s == '.' || *s == '-' || *s == '+' || *s == 'e'))
        buf[m++] = *s++;
    if (m == 0)
        return 0;
    buf[m] = 0;
    *out = strtod(buf, NULL);
    *p = s;
    return 1;
}

int ps2xMapLabelsParse11901(const char *text, size_t len, uint8_t *rgba, int w, int h, int *atlasW, int *atlasH,
                            Ps2xMapLabelQuad11901 *q, int maxQ)
{
    const char *p = text, *end = text + len;
    int quads = 0, sized = 0;
    if (!text)
        return -1;
    while (p < end)
    {
        const char *eol = (const char *)memchr(p, '\n', (size_t)(end - p));
        const char *le = eol ? eol : end;
        const char *s = p + 1;
        double v[8];
        int k = 0;
        if (*p == 's' && le - p > 4 && memcmp(p, "size", 4) == 0)
        {
            s = p + 4;
            for (k = 0; k < 2 && num11901(&s, le, &v[k]); ++k)
                ;
            if (k == 2 && v[0] > 0 && v[1] > 0 && v[0] <= 8192 && v[1] <= 8192)
            {
                if (atlasW)
                    *atlasW = (int)v[0];
                if (atlasH)
                    *atlasH = (int)v[1];
                sized = 1;
            }
        }
        else if (*p == 'e')
        {
            for (k = 0; k < 3 && num11901(&s, le, &v[k]); ++k)
                ;
            if (k == 3 && rgba)
            {
                const int y = (int)v[0];
                int x0 = (int)v[1], x1 = (int)v[2], x;
                if (x0 < 0)
                    x0 = 0;
                if (x1 > w)
                    x1 = w;
                if (y >= 0 && y < h)
                    for (x = x0; x < x1; ++x)
                    {
                        uint8_t *t = rgba + ((size_t)y * (size_t)w + (size_t)x) * 4u;
                        t[0] = t[1] = t[2] = 0xFF;
                        t[3] = 0;
                    }
            }
        }
        else if (*p == 'q')
        {
            for (k = 0; k < 8 && num11901(&s, le, &v[k]); ++k)
                ;
            if (k == 8)
            {
                if (q && quads < maxQ)
                {
                    Ps2xMapLabelQuad11901 *o = &q[quads];
                    o->mx0 = (float)v[0];
                    o->my0 = (float)v[1];
                    o->mx1 = (float)v[2];
                    o->my1 = (float)v[3];
                    o->ax0 = (float)v[4];
                    o->ay0 = (float)v[5];
                    o->ax1 = (float)v[6];
                    o->ay1 = (float)v[7];
                }
                ++quads;
            }
        }
        p = eol ? eol + 1 : end;
    }
    return sized ? quads : -1;
}

void ps2xMapLabelsAlpha11901(uint8_t *rgba, size_t n)
{
    size_t i;
    for (i = 0; i < n; ++i)
        rgba[i * 4u + 3u] = (uint8_t)(((unsigned)rgba[i * 4u + 3u] * 128u + 127u) / 255u);
}
