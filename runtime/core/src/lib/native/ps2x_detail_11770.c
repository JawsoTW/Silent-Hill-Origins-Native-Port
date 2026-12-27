/* port 11770: SURFACE DETAIL (see ps2x_detail_11770.h). Plain C. */
#include "ps2x_detail_11770.h"

#include <stdio.h>
#include <stdlib.h>

static int s_level11770 = 0;

int ps2xDetail11770Available(void)
{
#if defined(__vita__) || defined(__3DS__) || defined(_3DS)
    return 0;
#else
    static int v = -1;
    if (v < 0)
    {
        const char *e = getenv("PS2X_11770_OFF");
        v = e && e[0] == '1' ? 0 : 1;
        fprintf(stderr, "[librw] port 11770: SURFACE DETAIL %s\n",
                v ? "available (PC SETTINGS > Graphics; PS2X_11770_OFF=1: never applied)" : "never applied (PS2X_11770_OFF=1)");
    }
    return v;
#endif
}

static const char *const kIni11770[kDetail11770Count] = {"off", "low", "high"};
static const char *const kMenu11770[kDetail11770Count] = {"OFF", "LOW", "HIGH"};
static const float kAmount11770[kDetail11770Count] = {0.0f, 0.55f, 1.0f};

static int clampLevel11770(int level) { return level < 0 || level >= kDetail11770Count ? 0 : level; }
int ps2xDetail11770Level(void) { return s_level11770; }
const char *ps2xDetail11770IniName(int level) { return kIni11770[clampLevel11770(level)]; }
const char *ps2xDetail11770MenuName(int level) { return kMenu11770[clampLevel11770(level)]; }

void ps2xDetail11770SetLevel(int level)
{
    int was = s_level11770;
    s_level11770 = clampLevel11770(level);
    if (was != s_level11770)
        fprintf(stderr, "[librw] port 11770: SURFACE DETAIL %s\n", kMenu11770[s_level11770]);
}

float ps2xDetail11770Amount(void)
{
    if (s_level11770 == 0 || !ps2xDetail11770Available())
        return 0.0f;
    return kAmount11770[s_level11770];
}

int ps2xDetail11770Parse(const char *t)
{
    if (!t)
        return 0;
    while (*t == ' ' || *t == '\t')
        ++t;
    if (t[0] == '2' || t[0] == 'h' || t[0] == 'H')
        return kDetail11770High;
    if (t[0] == '1' || t[0] == 'l' || t[0] == 'L')
        return kDetail11770Low;
    return kDetail11770Off;
}
