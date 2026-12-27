/* port 10300: the intro road's fog sheets made like the town's (see ps2x_introfog_10300.h). Plain C. */
#include "ps2x_introfog_10300.h"
#include "ps2x_mem_9700.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

enum
{
    kFogList10300 = 0x338644u /* CFogConfig's list head (next at +0x44) */
};

/* the CFogConfig fields (ReadRecords_15F2E0's record types in brackets) */
enum
{
    kPoints10300 = 0x50u, /* the point array (16 bytes each), 0 = not scattered yet */
    kCount10300 = 0x54u,  /* (1) how many */
    kWidth10300 = 0x58u,  /* (2) half the box across x / z, metres */
    kHeight10300 = 0x5Cu, /* (4) the box's height */
    kAlpha10300 = 0x60u,  /* (3) a sheet's alpha (x the fade, 0..255) */
    kBand10300 = 0x64u,   /* (5) the fade-in band at the bottom and top */
    kSize10300 = 0x68u    /* (6) a sheet's half size */
};

static int g_room10300 = 0;              /* the room being drawn is the intro road */
static uint32_t g_colour10300 = 0x808080u; /* the sheets' colour there (RRGGBB) */
static int g_logs10300 = 0;

static uint32_t ld32_10300(const uint8_t *ram, uint32_t a)
{
    uint32_t v;
    memcpy(&v, ram + (ps2xRamOffC9713(a) & ~3u), 4);
    return v;
}
static float ldf_10300(const uint8_t *ram, uint32_t a)
{
    float f;
    memcpy(&f, ram + (ps2xRamOffC9713(a) & ~3u), 4);
    return f;
}
static void st32_10300(uint8_t *ram, uint32_t a, uint32_t v) { memcpy(ram + (ps2xRamOffC9713(a) & ~3u), &v, 4); }
static void stf_10300(uint8_t *ram, uint32_t a, float f) { memcpy(ram + (ps2xRamOffC9713(a) & ~3u), &f, 4); }
static int okAddr10300(uint32_t a) { return a != 0u && ps2xRamOffC9713(a) + 0xC0u <= g_ps2xRamBytes9711; }

/* port 12202: how many sheets the intro road gets (the disc's 500; PS2X_12202_OFF=1: the town's 1500, as 10300) */
static uint32_t count12202(void)
{
    static int s_n = -1;
    if (s_n < 0)
    {
        const char *e = getenv("PS2X_12202_OFF");
        s_n = (e && e[0] == '1') ? 1500 : 500;
        fprintf(stderr, "[fog] port 12202: the intro road gets %d fog sheets (PS2X_12202_OFF=1: 1500, as 10300)\n", s_n);
    }
    return (uint32_t)s_n;
}

int ps2xIntroFog10300On(void)
{
    static int s_on = -1;
    if (s_on < 0)
    {
        const char *e = getenv("PS2X_10300_OFF");
        const char *c = getenv("PS2X_10300_COLOUR");
        s_on = !(e && e[0] == '1');
        if (c && c[0])
        {
            char *end = NULL;
            const unsigned long v = strtoul(c, &end, 16);
            if (end && *end == '\0' && v <= 0xFFFFFFul)
                g_colour10300 = (uint32_t)v;
        }
        fprintf(stderr, "[fog] port 10300: the intro road's fog sheets %s (PS2X_10300_OFF=1: as the disc; "
                        "PS2X_10300_COLOUR=RRGGBB: their colour)\n",
                s_on ? "as the town's (count, box, alpha, size), in a light grey" : "as the disc - OFF");
        if (s_on)
            fprintf(stderr, "[fog] port 10300: sheet colour %06X\n", g_colour10300);
    }
    return s_on;
}

void ps2xIntroFog10300Room(const uint8_t *rdram, uint32_t zone)
{
    static uint32_t s_zone = 0u;
    if (zone == s_zone) /* (the name is read again only when the room changes) */
        return;
    s_zone = zone;
    g_room10300 = 0;
    if (!okAddr10300(zone))
        return;
    const uint32_t np = ld32_10300(rdram, zone + 0x98u); /* CZone +0x98: the room's name (as 6004 / 0218 read it) */
    if (!okAddr10300(np))
        return;
    static const char kName[] = "introroad";
    for (uint32_t i = 0; i < sizeof kName; ++i)
    {
        char c = (char)rdram[ps2xRamOffC9713(np + i)];
        if (c >= 'A' && c <= 'Z')
            c = (char)(c - 'A' + 'a');
        if (c != kName[i])
            return;
    }
    g_room10300 = 1;
}

uint32_t ps2xIntroFog10300Draw(uint8_t *rdram, uint32_t *r, uint32_t *g, uint32_t *b)
{
    if (!g_room10300 || !ps2xIntroFog10300On())
        return 0u;
    *r = (g_colour10300 >> 16) & 0xFFu;
    *g = (g_colour10300 >> 8) & 0xFFu;
    *b = g_colour10300 & 0xFFu;
    uint32_t handBack = 0u;
    uint32_t obj = ld32_10300(rdram, kFogList10300);
    for (int n = 0; obj != 0u && n < 64; ++n, obj = ld32_10300(rdram, obj + 0x44u))
    {
        if (!okAddr10300(obj))
            break;
        /* the PS2 disc's intro road values only (500 sheets, 15 m): once changed they no longer match */
        if (ld32_10300(rdram, obj + kCount10300) != 500u || ldf_10300(rdram, obj + kWidth10300) != 15.0f)
            continue;
        if (handBack != 0u) /* (one array a call: another match waits for the next frame) */
            break;
        handBack = ld32_10300(rdram, obj + kPoints10300);
        st32_10300(rdram, obj + kPoints10300, 0u); /* scattered again by ScatterPoints_15F4E0 with the new numbers */
        /* port 12202 (12-24: "That area they reduced on the ps2 for a reason", "Make it use 500 sheets then in the
         * intro"): the disc's 500 sheets, not the town's 1500 (fog sheets covered the screen 50-80 times a frame there);
         * the town's box, alpha, size and the light grey stay. PS2X_12202_OFF=1: 1500 as 10300 made it */
        st32_10300(rdram, obj + kCount10300, count12202());
        stf_10300(rdram, obj + kWidth10300, 13.0f);
        stf_10300(rdram, obj + kHeight10300, 3.0f);
        stf_10300(rdram, obj + kBand10300, 0.3f);
        stf_10300(rdram, obj + kAlpha10300, 25.0f);
        stf_10300(rdram, obj + kSize10300, 0.75f);
        if (g_logs10300++ < 8)
            fprintf(stderr, "[fog] port 10300: intro road fog object 0x%X now as the town's: %u sheets in 26 x 26 x 3 m, "
                            "alpha 25, size 0.75 (was 500 in 30 x 30 x 5.5 m, alpha 20, size 1.0), colour %06X; "
                            "old points 0x%X handed back\n",
                    obj, count12202(), g_colour10300, handBack);
    }
    return handBack;
}
