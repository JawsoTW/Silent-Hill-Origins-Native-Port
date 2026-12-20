/* port 9900: one list of the game functions the PC watches (plain C). See ps2x_calls_9900.h. */
#include "ps2x_calls_9900.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

uint8_t g_ps2xCallsTarget9900[(PS2X_CALLS_HI_9900 - PS2X_CALLS_LO_9900) / 32u];
uint8_t g_ps2xCallsCaller9900[(PS2X_CALLS_HI_9900 - PS2X_CALLS_LO_9900) / 32u];

/* Every address dispatchGuestBranch compares targetPc with, plus the lists it asks: ps2xPacketCall7648 (7648),
 * ps2xUi2DCallsWants (kLine kTriangle kPrimitive kIndexed), ps2xLibrwWants (kInflate, the stream reads). Sorted. */
static const uint32_t kHooked9900[] = {
    0x107A18u, 0x108A40u, 0x10ADB8u, 0x10F398u, 0x11F768u, 0x1268F8u, 0x127718u, 0x12E2A0u,
    0x1497A0u, 0x14B1E8u, 0x14B760u, 0x151940u, 0x151EC0u, 0x151F50u, 0x151F80u, 0x151FE0u,
    0x161660u, 0x165EF0u, 0x167018u, 0x1691F0u, 0x183F20u, 0x194018u, 0x194458u, 0x1957F8u,
    0x1977A8u, 0x19F330u, 0x1ADDB0u, 0x1AE9B0u, 0x1AFA18u, 0x1AFB78u, 0x1B0540u, 0x1B14E8u,
    0x1B2650u, 0x1B2808u, 0x1B3FE0u, 0x1B42C0u, 0x1B4390u, 0x1B5830u, 0x1B91B8u, 0x1B9528u,
    0x1B9658u, 0x1CF978u, 0x1D6A78u, 0x1D6B40u, 0x1D6C08u, 0x1D78B0u, 0x1E45A8u, 0x1E6450u,
    0x1E7280u, 0x1E73E8u, 0x1EFC50u, 0x1EFD78u, 0x1F0B90u, 0x1F2680u, 0x1F3040u, 0x1F3648u,
    0x1F36B8u, 0x1FC260u, 0x2042F0u, 0x2053E8u, 0x212848u, 0x215088u, 0x2157B8u, 0x215DD8u,
    0x216A80u, 0x2172B0u, 0x223658u, 0x224E68u, 0x224E88u, 0x225070u, 0x2250A8u, 0x228198u,
    0x2282C0u, 0x228388u, 0x2286C0u, 0x22ABB0u, 0x22D460u, 0x22DCD8u, 0x22DCE8u, 0x22E120u,
    0x22E3E0u, 0x22E6B8u, 0x22E958u, 0x22EF58u, 0x22F4F8u, 0x22F778u, 0x22FA28u, 0x2312A8u,
    0x231788u, 0x232240u, 0x2324A0u, 0x232918u, 0x2381E0u, 0x242A38u, 0x242C58u, 0x243B20u,
    0x2448A0u, 0x247FA8u, 0x248058u, 0x2480A8u, 0x248250u, 0x249038u, 0x24D518u, 0x24D880u,
    0x253DD8u, 0x2544B8u, 0x2557E0u, 0x2559F8u, 0x25C730u, 0x25EA78u, 0x25ECA0u, 0x26C590u,
    0x2F1AA0u, 0x2F1B48u, 0x2F1B70u, 0x316030u, 0x321CC0u, 0x327C60u,
};

/* targets watched as a whole range: the memory card library's calls (sho patch 0180's [mc2] log) */
static const struct
{
    uint32_t lo, hi;
} kHookedRanges9900[] = {
    {0x2F0900u, 0x2F1C00u},
};

/* callers holding a call site a PC fix looks for, where the callee isn't already watched: the librw capture's
 * ends (ps2xLibrwWants: kAfterClump 0x19DE68, kAfterWorld 0x19DB14, kAfterTexDict 0x19E240) and StepFrame's loop
 * (sho patch 0097's loop guard, call sites 0x1D7190-0x1D725C). Every call they make takes the full path. */
static const uint32_t kCallers9900[] = {
    0x19DAC8u, 0x19DE00u, 0x19E1F0u, 0x1D6C08u,
};

static int s_count9900[4];

static void mark9900(uint8_t *bits, uint32_t addr)
{
    if (addr < PS2X_CALLS_LO_9900 || addr >= PS2X_CALLS_HI_9900)
        return;
    const uint32_t word = (addr - PS2X_CALLS_LO_9900) >> 2;
    bits[word >> 3] = (uint8_t)(bits[word >> 3] | (1u << (word & 7u)));
}

int ps2xCalls9900Init(void)
{
    size_t i;
    memset(g_ps2xCallsTarget9900, 0, sizeof g_ps2xCallsTarget9900);
    memset(g_ps2xCallsCaller9900, 0, sizeof g_ps2xCallsCaller9900);
    memset(s_count9900, 0, sizeof s_count9900);
    for (i = 0; i < sizeof kHooked9900 / sizeof kHooked9900[0]; ++i)
    {
        mark9900(g_ps2xCallsTarget9900, kHooked9900[i]);
        ++s_count9900[0];
    }
    for (i = 0; i < sizeof kHookedRanges9900 / sizeof kHookedRanges9900[0]; ++i)
    {
        uint32_t a;
        for (a = kHookedRanges9900[i].lo; a < kHookedRanges9900[i].hi; a += 4u)
            mark9900(g_ps2xCallsTarget9900, a);
        ++s_count9900[3];
    }
    for (i = 0; i < sizeof kCallers9900 / sizeof kCallers9900[0]; ++i)
    {
        mark9900(g_ps2xCallsCaller9900, kCallers9900[i]);
        ++s_count9900[2];
    }
    {
        /* PS2X_9901_SLOW=0x123456,0x234567 ... (hex or decimal, any separators) */
        const char *e = getenv("PS2X_9901_SLOW");
        while (e && *e)
        {
            char *end = NULL;
            const unsigned long v = strtoul(e, &end, 0);
            if (end == e)
            {
                ++e;
                continue;
            }
            mark9900(g_ps2xCallsTarget9900, (uint32_t)v & ~3u);
            ++s_count9900[1];
            e = end;
        }
    }
    return s_count9900[0] + s_count9900[1];
}

int ps2xCalls9900Count(int which)
{
    return which >= 0 && which < 4 ? s_count9900[which] : 0;
}
