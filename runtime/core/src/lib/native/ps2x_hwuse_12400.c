/* port 12400: who still uses the PS2's scratchpad, VU0, VU1 and 48 sound voices (log only, plain C). See the header. */
#include "ps2x_hwuse_12400.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

uint64_t g_ps2xSpr12400[PS2X_SPR12400_WAYS][16];
int g_ps2xUse12400Off;

enum
{
    kVu0Slots = 64
};
typedef struct
{
    uint32_t key; /* image << 16 | start, +1 (0 = empty) */
    uint64_t native, interp;
} Vu0Prog12400;

static Vu0Prog12400 g_vu0[kVu0Slots];
static uint64_t g_vu0Other;
static uint64_t g_vu1UnpackDone, g_vu1UnpackSkipped, g_vu1BytesDone, g_vu1BytesSkipped, g_vu1Runs;
static uint32_t g_voicesPeak, g_voicesPeakAll;

static int g_on = -1;
static time_t g_last;
static unsigned long long g_frames;

int ps2xUse12400On(void)
{
    if (g_on < 0)
    {
        const char *e = getenv("PS2X_12400_OFF");
        g_on = (e && e[0] == '1') ? 0 : 1;
        g_ps2xUse12400Off = !g_on;
    }
    return g_on;
}

static uint64_t add(uint64_t *p, uint64_t v) { return __atomic_add_fetch(p, v, __ATOMIC_RELAXED); }
static uint64_t take(uint64_t *p) { return __atomic_exchange_n(p, 0u, __ATOMIC_RELAXED); }

void ps2xUse12400Vu0(int image, uint32_t start, int native)
{
    uint32_t key, i, n;
    if (g_ps2xUse12400Off)
        return;
    key = (((uint32_t)(image + 1) & 0xFFu) << 16 | (start & 0xFFFFu)) + 1u;
    i = (key * 2654435761u) >> 26; /* 0..63 */
    for (n = 0; n < kVu0Slots; ++n, i = (i + 1u) & (kVu0Slots - 1u))
    {
        uint32_t k = __atomic_load_n(&g_vu0[i].key, __ATOMIC_RELAXED);
        if (k == 0u)
        {
            uint32_t expect = 0u;
            if (__atomic_compare_exchange_n(&g_vu0[i].key, &expect, key, 0, __ATOMIC_RELAXED, __ATOMIC_RELAXED))
                k = key;
            else
                k = expect;
        }
        if (k == key)
        {
            add(native ? &g_vu0[i].native : &g_vu0[i].interp, 1u);
            return;
        }
    }
    add(&g_vu0Other, 1u);
}

void ps2xUse12400Vu1Unpack(uint32_t bytes, int skipped)
{
    if (g_ps2xUse12400Off)
        return;
    add(skipped ? &g_vu1UnpackSkipped : &g_vu1UnpackDone, 1u);
    add(skipped ? &g_vu1BytesSkipped : &g_vu1BytesDone, bytes);
}

void ps2xUse12400Vu1Run(void)
{
    if (!g_ps2xUse12400Off)
        add(&g_vu1Runs, 1u);
}

void ps2xUse12400Voices(uint32_t held)
{
    uint32_t prev;
    if (g_ps2xUse12400Off)
        return;
    prev = __atomic_load_n(&g_voicesPeak, __ATOMIC_RELAXED);
    while (held > prev && !__atomic_compare_exchange_n(&g_voicesPeak, &prev, held, 1, __ATOMIC_RELAXED, __ATOMIC_RELAXED))
    {
    }
}

static const char *const kWay[PS2X_SPR12400_WAYS] = {"hand-written ld/st", "runtime read/write", "host pointer", "DMA out",
                                                     "DMA in", "DMA chain tags"};
static const char *const kImage[] = {"none", "A", "AR", "B"}; /* vu0native::Image + 1 */

static void writeLines(void)
{
    char buf[1600];
    size_t used = 0;
    uint64_t total = 0;
    int w, p;
    /* scratchpad */
    for (w = 0; w < PS2X_SPR12400_WAYS; ++w)
    {
        uint64_t c[16], wayTotal = 0;
        int n;
        for (p = 0; p < 16; ++p)
        {
            c[p] = take(&g_ps2xSpr12400[w][p]);
            wayTotal += c[p];
        }
        total += wayTotal;
        if (!wayTotal)
            continue;
        n = snprintf(buf + used, sizeof buf - used, "%s%s %llu [", used ? "; " : "", kWay[w], (unsigned long long)wayTotal);
        if (n < 0 || (size_t)n >= sizeof buf - used)
            break;
        used += (size_t)n;
        for (p = 0; p < 16; ++p)
            if (c[p])
            {
                n = snprintf(buf + used, sizeof buf - used, "%s%dK:%llu", buf[used - 1] == '[' ? "" : " ", p, (unsigned long long)c[p]);
                if (n < 0 || (size_t)n >= sizeof buf - used)
                    break;
                used += (size_t)n;
            }
        if (used + 2 < sizeof buf)
        {
            buf[used++] = ']';
            buf[used] = 0;
        }
    }
    fprintf(stderr, "[mem] port 12400: last 30 s (%llu frames): scratchpad uses %llu%s%s\n", g_frames, (unsigned long long)total,
            total ? ": " : " (nothing touched it)", total ? buf : "");
    /* VU0 */
    used = 0;
    buf[0] = 0;
    total = 0;
    for (p = 0; p < kVu0Slots; ++p)
    {
        const uint32_t key = __atomic_load_n(&g_vu0[p].key, __ATOMIC_RELAXED);
        uint64_t nat, itp;
        int n, img;
        if (!key)
            continue;
        nat = take(&g_vu0[p].native);
        itp = take(&g_vu0[p].interp);
        if (!nat && !itp)
            continue;
        total += nat + itp;
        img = (int)(((key - 1u) >> 16) & 0xFFu);
        n = snprintf(buf + used, sizeof buf - used, "%s%s:0x%X x%llu%s", used ? ", " : "", img < 4 ? kImage[img] : "?",
                     (key - 1u) & 0xFFFFu, (unsigned long long)(nat + itp), itp ? " (some on the interpreter)" : "");
        if (n < 0 || (size_t)n >= sizeof buf - used)
            break;
        used += (size_t)n;
    }
    {
        const uint64_t other = take(&g_vu0Other);
        fprintf(stderr, "[mem] port 12400: VU0 programs started %llu%s%s%s\n", (unsigned long long)(total + other), total ? ": " : "",
                buf, other ? " + others" : "");
    }
    /* VU1 + sound */
    {
        const uint64_t done = take(&g_vu1UnpackDone), skipped = take(&g_vu1UnpackSkipped);
        const uint64_t bd = take(&g_vu1BytesDone), bs = take(&g_vu1BytesSkipped), runs = take(&g_vu1Runs);
        const uint32_t peak = __atomic_exchange_n(&g_voicesPeak, 0u, __ATOMIC_RELAXED);
        if (peak > g_voicesPeakAll)
            g_voicesPeakAll = peak;
        fprintf(stderr,
                "[mem] port 12400: VU1 data unpacks done %llu (%llu KB), skipped %llu (%llu KB), VU1 programs started %llu; "
                "sound voices held at most %u (since start %u) of the PS2's 48\n",
                (unsigned long long)done, (unsigned long long)(bd >> 10), (unsigned long long)skipped, (unsigned long long)(bs >> 10),
                (unsigned long long)runs, peak, g_voicesPeakAll);
    }
}

void ps2xUse12400Frame(void)
{
    const time_t t = time(NULL);
    if (!ps2xUse12400On())
        return;
    if (!g_last)
    {
        g_last = t;
        fprintf(stderr, "[mem] port 12400: counting who uses the scratchpad, VU0, VU1 and the sound voices (PS2X_12400_OFF=1: not counted)\n");
        return;
    }
    ++g_frames;
    if (t - g_last >= 30)
    {
        g_last = t;
        writeLines();
        g_frames = 0;
    }
}
