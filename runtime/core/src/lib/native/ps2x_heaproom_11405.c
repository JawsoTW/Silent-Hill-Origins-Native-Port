/* port 11405: see ps2x_heaproom_11405.h */
#include "ps2x_heaproom_11405.h"
#include "ps2x_mem_9700.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define STEP11405 (1024u * 1024u) /* the window opens 1 MB at a time */

static const void *s_rdram;
static uint32_t s_base, s_ps2Bytes, s_windowEnd;
static uint32_t s_opened;  /* the heap's end as opened (guest), 0 = 11405 not in charge */
static uint32_t s_logged4; /* highest 4 MB step above the PS2's size logged so far (0 = not past it yet) */
static int s_refusals;

/* ---- the heap walk (log only): what the game heap holds each time its end reaches a new MB ---- */
static uint32_t ld32_11405(uint32_t a)
{
    uint32_t v = 0;
    if (a < 0x1000u || (uint64_t)a + 4u > g_ps2xRamBytes9711)
        return 0u;
    memcpy(&v, (const unsigned char *)s_rdram + a, 4);
    return v;
}

static uint32_t s_walkMb;  /* highest heap end (in MB) walked so far */
static int s_walks;

/* newlib's malloc (dlmalloc 2.6, 9715's av 0x6870C8): chunks lie end to end from the first sbrk (sbrk_base
   0x6874E0, rounded so that chunk + 8 is 16-byte aligned) up to the top chunk (av + 8); size at +4, low bit =
   the chunk BEFORE is in use. One line: blocks in use / free by size, the largest free block, the 8 biggest in use. */
static void walk11405(uint32_t heapEnd)
{
    static const uint32_t kClass[6] = {1024u, 16384u, 65536u, 262144u, 1048576u, 0xFFFFFFFFu};
    static const char *const kName[6] = {"<1K", "1-16K", "16-64K", "64-256K", "256K-1M", ">1M"};
    uint32_t useN[6] = {0}, useKb[6] = {0};
    uint32_t big[8] = {0}, bigAt[8] = {0};
    uint32_t p, top, usedB = 0, freeB = 0, freeN = 0, largestFree = 0, steps = 0;
    const uint32_t base = ld32_11405(0x6874E0u);
    char line[1400];
    int n, i;
    if (base == 0u || base == 0xFFFFFFFFu)
        return;
    p = base;
    if ((p + 8u) & 0xFu)
        p += 0x10u - ((p + 8u) & 0xFu);
    top = ld32_11405(0x6870C8u + 8u);
    while (p < top && steps < 4000000u)
    {
        const uint32_t sz = ld32_11405(p + 4u) & ~3u;
        uint32_t next;
        int used;
        ++steps;
        if (sz < 4u || (uint64_t)p + sz > heapEnd)
            break; /* (a walk that can't go on: stop, say where) */
        next = p + sz;
        used = (int)(ld32_11405(next + 4u) & 1u);
        if (sz < 16u)
            used = 1; /* fence words */
        if (used)
        {
            usedB += sz;
            for (i = 0; i < 6; ++i)
                if (sz < kClass[i])
                {
                    ++useN[i];
                    useKb[i] += sz;
                    break;
                }
            for (i = 0; i < 8; ++i)
                if (sz > big[i])
                {
                    memmove(&big[i + 1], &big[i], (7 - i) * sizeof big[0]);
                    memmove(&bigAt[i + 1], &bigAt[i], (7 - i) * sizeof bigAt[0]);
                    big[i] = sz;
                    bigAt[i] = p + 8u;
                    break;
                }
        }
        else
        {
            freeB += sz;
            ++freeN;
            if (sz > largestFree)
                largestFree = sz;
        }
        p = next;
    }
    n = snprintf(line, sizeof line, "[mem] port 11405: heap walk at heap end 0x%X: in use %u KB, free %u KB in %u blocks "
                 "(largest %u KB), top %u KB%s; in use by size:", heapEnd, usedB / 1024u, freeB / 1024u, freeN,
                 largestFree / 1024u, (p == top) ? (ld32_11405(top + 4u) & ~3u) / 1024u : 0u,
                 (p == top) ? "" : " (WALK STOPPED EARLY)");
    for (i = 0; i < 6 && n > 0 && n < (int)sizeof line; ++i)
        n += snprintf(line + n, sizeof line - (size_t)n, " %s %u (%u KB)", kName[i], useN[i], useKb[i] / 1024u);
    if (n > 0 && n < (int)sizeof line)
        n += snprintf(line + n, sizeof line - (size_t)n, "; biggest:");
    for (i = 0; i < 8 && big[i] && n > 0 && n < (int)sizeof line; ++i)
        n += snprintf(line + n, sizeof line - (size_t)n, " %u KB@0x%X", big[i] / 1024u, bigAt[i]);
    fprintf(stderr, "%s\n", line);
}

int ps2xHeapRoomOn11405(void)
{
    static int on = -1;
    if (on < 0)
    {
        const char *off = getenv("PS2X_11405_OFF");
        on = (off && off[0] && off[0] != '0') ? 0 : 1;
    }
    return on;
}

void ps2xHeapSet11405(const void *rdram, uint32_t base, uint32_t ps2Bytes, uint32_t windowEnd)
{
    if (!ps2xHeapRoomOn11405() || !rdram || windowEnd <= base + ps2Bytes)
        return;
    s_rdram = rdram;
    s_base = base;
    s_ps2Bytes = ps2Bytes;
    s_windowEnd = windowEnd;
    s_opened = base + ps2Bytes;
    fprintf(stderr, "[mem] port 11405: the game heap has no PS2 limit: it may grow to guest 0x%08X (%u MB), the window "
            "opening as it grows (now %u KB, the PS2's size)\n", windowEnd, (windowEnd - base) / (1024u * 1024u),
            ps2Bytes / 1024u);
}

uint32_t ps2xHeapLimit11405(void)
{
    return s_opened;
}

void ps2xHeapBeforeSbrk11405(uint32_t heapEnd, uint32_t increment)
{
    uint64_t want, open;
    if (s_rdram && increment != 0u && !(increment & 0x80000000u) && heapEnd > s_base + 16u * 1024u * 1024u)
    {
        const uint32_t mb = (heapEnd - s_base) / (1024u * 1024u);
        if (mb > s_walkMb && s_walks < 48)
        {
            s_walkMb = mb;
            ++s_walks;
            walk11405(heapEnd); /* (before sbrk: malloc's chunks are all whole here) */
        }
    }
    if (s_opened == 0u || increment == 0u || (increment & 0x80000000u)) /* nothing to open for a shrink */
        return;
    want = (uint64_t)heapEnd + increment;
    if (want <= s_opened)
        return;
    open = (want + STEP11405 - 1u) & ~(uint64_t)(STEP11405 - 1u);
    if (open > s_windowEnd)
        open = s_windowEnd;
    if (open <= s_opened)
        return;
    if (!ps2xMemWindowGrow9713(s_rdram, (size_t)open))
        return; /* sbrk then refuses as before; the refusal is logged */
    if (g_ps2xRamBytes9711 < (uint32_t)open)
        g_ps2xRamBytes9711 = (uint32_t)open;
    s_opened = (uint32_t)open;
}

int ps2xHeapAfterSbrk11405(uint32_t heapEnd, uint32_t increment, int refused, char *out, size_t outSize)
{
    if (s_opened == 0u || outSize == 0)
        return 0;
    if (refused)
    {
        if (s_refusals >= 20)
            return 0;
        ++s_refusals;
        snprintf(out, outSize, "[mem] port 11405: the game heap is FULL: sbrk refused %u bytes (heap end 0x%X, opened to 0x%X, "
                 "window end 0x%X)", increment, heapEnd, s_opened, s_windowEnd);
        return 1;
    }
    if (heapEnd <= s_base + s_ps2Bytes)
        return 0;
    {
        const uint32_t above = heapEnd - (s_base + s_ps2Bytes);
        const uint32_t step = above / (4u * 1024u * 1024u) + 1u;
        if (step <= s_logged4)
            return 0;
        s_logged4 = step;
        snprintf(out, outSize, "[mem] port 11405: the game heap is %u KB past the PS2's size (%u KB) (heap end 0x%X, window "
                 "opened to 0x%X)", above / 1024u, s_ps2Bytes / 1024u, heapEnd, s_opened);
        return 1;
    }
}
