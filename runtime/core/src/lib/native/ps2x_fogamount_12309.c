/* port 12309: FOG AMOUNT (see ps2x_fogamount_12309.h). Plain C. */
#include "ps2x_fogamount_12309.h"
#include "ps2x_mem_9700.h"

#include <math.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

enum
{
    kFogList12309 = 0x338644u, /* CFogConfig's list head (next at +0x44) */
    kPoints12309 = 0x50u,      /* the point array, 0 = not scattered yet */
    kCount12309 = 0x54u,       /* how many sheets */
    kWidth12309 = 0x58u,       /* half the box across, metres */
    kAlpha12309 = 0x60u,       /* one sheet's alpha (0..255, x the fade) */
    kKept12309 = 64            /* fog objects remembered (a room has a few) */
};

typedef struct
{
    uint32_t obj;      /* the CFogConfig's address */
    uint32_t orig;     /* its count as the game made it */
    float origAlpha;   /* and its alpha */
    uint32_t set;      /* what this port last wrote */
    float setAlpha;
} FogKept12309;

static FogKept12309 g_kept12309[kKept12309];
static int g_level12309 = 0;
static int g_logs12309 = 0;

static uint32_t ld32_12309(const uint8_t *ram, uint32_t a)
{
    uint32_t v;
    memcpy(&v, ram + (ps2xRamOffC9713(a) & ~3u), 4);
    return v;
}
static float ldf_12309(const uint8_t *ram, uint32_t a)
{
    float f;
    memcpy(&f, ram + (ps2xRamOffC9713(a) & ~3u), 4);
    return f;
}
static void st32_12309(uint8_t *ram, uint32_t a, uint32_t v) { memcpy(ram + (ps2xRamOffC9713(a) & ~3u), &v, 4); }
static void stf_12309(uint8_t *ram, uint32_t a, float f) { memcpy(ram + (ps2xRamOffC9713(a) & ~3u), &f, 4); }
static int okAddr12309(uint32_t a) { return a != 0u && ps2xRamOffC9713(a) + 0xC0u <= g_ps2xRamBytes9711; }

int ps2xFogAmount12309Off(void)
{
    static int s_off = -1;
    if (s_off < 0)
    {
        const char *e = getenv("PS2X_12309_OFF");
        s_off = e && e[0] == '1';
        fprintf(stderr, "[fog] port 12309: FOG AMOUNT %s\n", s_off ? "never changes the game's fog sheets (PS2X_12309_OFF=1)"
                                                                 : "ready: ORIGINAL / MEDIUM (2/3) / LOW (1/3) of the drifting fog sheets (PS2X_12309_OFF=1: never)");
    }
    return s_off;
}
int ps2xFogAmount12309Available(void) { return 1; } /* (the game's own data only: every renderer and platform) */
int ps2xFogAmount12309Level(void) { return g_level12309; }
void ps2xFogAmount12309SetLevel(int level) { g_level12309 = level < 0 ? 0 : level > 2 ? 2 : level; }
int ps2xFogAmount12309Parse(const char *t)
{
    if (!t)
        return 0;
    if (!strcmp(t, "low"))
        return 2;
    if (!strcmp(t, "medium"))
        return 1;
    return 0;
}
const char *ps2xFogAmount12309IniName(int level) { return level == 2 ? "low" : level == 1 ? "medium" : "original"; }
const char *ps2xFogAmount12309MenuName(int level) { return level == 2 ? "LOW" : level == 1 ? "MEDIUM" : "ORIGINAL"; }

static FogKept12309 *find12309(uint32_t obj)
{
    FogKept12309 *freeSlot = NULL;
    for (int i = 0; i < kKept12309; ++i)
    {
        if (g_kept12309[i].obj == obj)
            return &g_kept12309[i];
        if (!freeSlot && g_kept12309[i].obj == 0u)
            freeSlot = &g_kept12309[i];
    }
    if (!freeSlot) /* (full: start again; the objects still in use are found again from the next frame) */
    {
        memset(g_kept12309, 0, sizeof g_kept12309);
        freeSlot = &g_kept12309[0];
    }
    freeSlot->obj = obj;
    freeSlot->orig = 0u;
    return freeSlot;
}

uint32_t ps2xFogAmount12309Step(uint8_t *rdram, int skipIntro)
{
    if (ps2xFogAmount12309Off())
        return 0u;
    static const float kShare[3] = {1.0f, 2.0f / 3.0f, 1.0f / 3.0f};
    const int level = g_level12309;
    uint32_t handBack = 0u;
    uint32_t obj = ld32_12309(rdram, kFogList12309);
    for (int n = 0; obj != 0u && n < 64; ++n, obj = ld32_12309(rdram, obj + 0x44u))
    {
        if (!okAddr12309(obj))
            break;
        const uint32_t cnt = ld32_12309(rdram, obj + kCount12309);
        const float a = ldf_12309(rdram, obj + kAlpha12309);
        if (cnt == 0u || cnt > 100000u || !(a > 0.0f && a <= 255.0f))
            continue;
        if (skipIntro && cnt == 500u && ldf_12309(rdram, obj + kWidth12309) == 15.0f) /* (port 10300's first) */
            continue;
        FogKept12309 *k = find12309(obj);
        if (k->orig == 0u || k->set != cnt || k->setAlpha != a) /* new (or the game made it again): its own numbers */
        {
            k->orig = cnt;
            k->origAlpha = a;
            k->set = cnt;
            k->setAlpha = a;
        }
        uint32_t want = k->orig;
        float wantA = k->origAlpha;
        if (level > 0)
        {
            const float share = kShare[level];
            want = (uint32_t)lrintf((float)k->orig * share);
            if (want < 1u)
                want = 1u;
            const float t = 1.0f - powf(1.0f - k->origAlpha / 255.0f, 1.0f / share);
            wantA = t * 255.0f;
            if (wantA > 255.0f)
                wantA = 255.0f;
        }
        if (want == k->set && wantA == k->setAlpha)
            continue;
        if (want != cnt)
        {
            if (handBack != 0u) /* (one array a call: the next object waits for the next frame) */
                break;
            handBack = ld32_12309(rdram, obj + kPoints12309);
            st32_12309(rdram, obj + kPoints12309, 0u); /* scattered again by ScatterPoints_15F4E0 with the new count */
            st32_12309(rdram, obj + kCount12309, want);
        }
        stf_12309(rdram, obj + kAlpha12309, wantA);
        if (g_logs12309++ < 16)
            fprintf(stderr, "[fog] port 12309: FOG AMOUNT %s: fog object 0x%X %u -> %u sheets, alpha %.1f -> %.1f (game's %u, %.1f)\n",
                    ps2xFogAmount12309MenuName(level), obj, k->set, want, k->setAlpha, wantA, k->orig, k->origAlpha);
        k->set = want;
        k->setAlpha = wantA;
    }
    return handBack;
}
