/* port 11740: TEXTURE FILTERING (see ps2x_aniso_11740.h). Plain C. */
#include "ps2x_aniso_11740.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

static int s_level11740 = 0;

int ps2xAniso11740Available(void)
{
#if defined(__vita__) || defined(__3DS__) || defined(_3DS)
    return 0;
#else
    static int v = -1;
    if (v < 0)
    {
        const char *e = getenv("PS2X_11740_OFF");
        v = e && e[0] == '1' ? 0 : 1;
        fprintf(stderr, "[librw] port 11740: TEXTURE FILTERING %s\n",
                v ? "available (PC SETTINGS > Graphics; PS2X_11740_OFF=1: never applied)" : "never applied (PS2X_11740_OFF=1)");
    }
    return v;
#endif
}

static const char *const kIni11740[kAniso11740Count] = {"off", "2x", "4x", "8x", "16x"};
static const char *const kMenu11740[kAniso11740Count] = {"OFF", "2X", "4X", "8X", "16X"};
static const int kMul11740[kAniso11740Count] = {1, 2, 4, 8, 16};

int ps2xAniso11740Level(void) { return s_level11740; }

void ps2xAniso11740SetLevel(int level)
{
    level = level < 0 || level >= kAniso11740Count ? 0 : level;
    if (level != s_level11740)
        fprintf(stderr, "[librw] port 11740: TEXTURE FILTERING %s\n", kMenu11740[level]);
    s_level11740 = level;
}

const char *ps2xAniso11740IniName(int level) { return kIni11740[level < 0 || level >= kAniso11740Count ? 0 : level]; }
const char *ps2xAniso11740MenuName(int level) { return kMenu11740[level < 0 || level >= kAniso11740Count ? 0 : level]; }

int ps2xAniso11740Parse(const char *t)
{
    int i, n;
    if (!t)
        return 0;
    while (*t == ' ' || *t == '\t')
        ++t;
    n = atoi(t); /* "4x", "4", "4X" -> 4; "off" -> 0 */
    for (i = 1; i < kAniso11740Count; ++i)
        if (n == kMul11740[i])
            return i;
    return 0;
}

int ps2xAniso11740For(int texAniso, int linear)
{
    int m;
    if (texAniso < 1)
        texAniso = 1;
    if (!linear || s_level11740 <= 0 || !ps2xAniso11740Available())
        return texAniso;
    m = kMul11740[s_level11740];
    return m > texAniso ? m : texAniso;
}
