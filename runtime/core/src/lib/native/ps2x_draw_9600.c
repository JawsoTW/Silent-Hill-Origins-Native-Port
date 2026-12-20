/* port 9600: see ps2x_draw_9600.h */
#include "ps2x_draw_9600.h"
#include "ps2x_mem_9700.h" /* port 9713: ps2xRamOffC9713 (the game heap lives in the memory window) */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

/* the 8 callers of RxPipelineExecute (game map, 12-12 study), by start; a call site belongs to the nearest start at or
   below it, if that is less than 0x300 bytes away (all 8 are short) */
static const struct
{
    uint32_t start;
    int kind;
} kCallers9600[] = {
    {0x247FA8u, kDraw9600Im3D},   {0x2480A8u, kDraw9600Im3D},   {0x248250u, kDraw9600Im3D},
    {0x2544B8u, kDraw9600Atomic}, {0x25C078u, kDraw9600Sector}, {0x25EDD0u, kDraw9600Object},
    {0x308990u, kDraw9600Rt2d},   {0x308BE0u, kDraw9600Rt2d},
};
static const char *const kNames9600[kDraw9600Kinds] = {"atomic", "sector", "im3d", "object", "rt2d"};

static int s_ready9600 = 0;
static int s_off9600 = 0;
static int s_keep9600[kDraw9600Kinds];
static unsigned long long s_skipped9600[kDraw9600Kinds], s_ran9600[kDraw9600Kinds], s_other9600 = 0;
static unsigned long long s_flags9600 = 0; /* geometries whose "changed since instanced" flag was cleared */
static int64_t s_lastLog9600 = 0;

static void setup9600(void)
{
    const char *off = getenv("PS2X_9600_OFF");
    const char *keep = getenv("PS2X_9600_KEEP");
    int k;
    s_off9600 = off && off[0] == '1';
    for (k = 0; k < kDraw9600Kinds; ++k)
        s_keep9600[k] = keep && strstr(keep, kNames9600[k]) != NULL;
    s_ready9600 = 1;
    if (s_off9600)
        fprintf(stderr, "[draw] port 9600: off (PS2X_9600_OFF=1): the PS2 3D pipe runs as before\n");
    else
        fprintf(stderr, "[draw] port 9600: the game's 3D goes to the PC renderer only: RenderWare's PS2 pipe (VIF/GIF "
                        "packets, DMA chains) is not run while the VU1 programs are off%s%s\n",
                keep && *keep ? "; kept: " : "", keep && *keep ? keep : "");
}

int ps2xDraw9600Kind(uint32_t sourcePc)
{
    int best = -1;
    uint32_t bestStart = 0u;
    size_t i;
    for (i = 0; i < sizeof kCallers9600 / sizeof kCallers9600[0]; ++i)
        if (kCallers9600[i].start <= sourcePc && kCallers9600[i].start >= bestStart)
        {
            bestStart = kCallers9600[i].start;
            best = kCallers9600[i].kind;
        }
    return best >= 0 && sourcePc - bestStart < 0x300u ? best : -1;
}

static uint32_t rd32_9600(const uint8_t *rdram, uint32_t a)
{
    uint32_t v;
    a = ps2xRamOffC9713(a);
    if (a + 4u > g_ps2xRamBytes9711)
        return 0u;
    memcpy(&v, rdram + a, 4);
    return v;
}

int ps2xDraw9600Skip(uint8_t *rdram, uint32_t sourcePc, uint32_t object, int vu1Off)
{
    int kind;
    if (!s_ready9600)
        setup9600();
    kind = ps2xDraw9600Kind(sourcePc);
    if (kind < 0)
    {
        ++s_other9600;
        return 0;
    }
    if (s_off9600 || !vu1Off || s_keep9600[kind])
    {
        ++s_ran9600[kind];
        return 0;
    }
    ++s_skipped9600[kind];
    /* a model's geometry: the PS2 pipe re-instances a geometry the game locked since its last draw (RpGeometryLock
       0x256620 sets lockedSinceLastInst, RpGeometry +0x0C, 16 bits) and then clears it. 0234 (the fire's live
       vertices) reads it in the atomic callback, before the pipe: cleared here as the pipe would, so a mesh the game
       moved once isn't read again every frame */
    if (kind == kDraw9600Atomic && rdram && object != 0u)
    {
        const uint32_t geo = ps2xRamOffC9713(rd32_9600(rdram, object + 0x18u));
        if (geo >= 0x1000u && geo + 0x10u <= g_ps2xRamBytes9711 && (rdram[geo + 0x0Cu] | rdram[geo + 0x0Du]) != 0u)
        {
            rdram[geo + 0x0Cu] = 0u;
            rdram[geo + 0x0Du] = 0u;
            ++s_flags9600;
        }
    }
    return 1;
}

void ps2xDraw9600Log(int64_t nowMs)
{
    char line[512];
    int n = 0, k;
    if (!s_ready9600)
        return;
    if (s_lastLog9600 == 0)
    {
        s_lastLog9600 = nowMs;
        return;
    }
    if (nowMs - s_lastLog9600 < 60000)
        return;
    s_lastLog9600 = nowMs;
    for (k = 0; k < kDraw9600Kinds && n < (int)sizeof line - 64; ++k)
        n += snprintf(line + n, sizeof line - (size_t)n, "%s%s %llu/%llu", k ? ", " : "", kNames9600[k], s_skipped9600[k],
                      s_skipped9600[k] + s_ran9600[k]);
    fprintf(stderr, "[draw] port 9600: last 60 s, PS2 pipe calls not run (of all): %s; other callers %llu; geometry flags "
                    "cleared %llu\n",
            line, s_other9600, s_flags9600);
    for (k = 0; k < kDraw9600Kinds; ++k)
        s_skipped9600[k] = s_ran9600[k] = 0;
    s_other9600 = s_flags9600 = 0;
}
