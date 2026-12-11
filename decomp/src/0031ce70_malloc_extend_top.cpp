// 0x31CE70 malloc_extend_top (reent, nb) (newlib mallocr.c): grows the top chunk (av +8, av = 0x6870C8) by sbrk (_sbrk_r 0x31F6D8): size
// nb + top_pad (0x6874D8, 64-bit) + 16, rounded to a page once sbrk_base (0x6874E0) is known; fails quietly on -1 or a
// foreign break below the old top; sbrked_mem (0x6874F8) grows; memory right after the old top just makes it bigger; else
// the first break becomes sbrk_base (or the gap is counted), the new top is aligned (a second sbrk for the correction:
// -1 returned when it fails) and the old top, fenced with two 5 words, is freed (_free_r 0x31D808) when big enough (an
// old top under 16 bytes leaves the new one with size 1); the max_sbrked_mem / max_total_mem marks (0x6874E8 / 0x6874F0,
// 64-bit) follow; the answer register is left as the game leaves it (0, 0x680000, 1, -1 or whether the last mark grew)
#include "decomp_d.h"

PS2X_DECOMP(0x31CE70, malloc_extend_top, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const Frame frame(ctx, 0xA0);
    const uint32_t reent = arg(ctx, 0), nb = arg(ctx, 1);
    const uint32_t av = 0x6870C8u, topPad = 0x6874D8u, sbrkBase = 0x6874E0u, maxSbrked = 0x6874E8u, maxTotal = 0x6874F0u;
    const uint32_t sbrked = 0x6874F8u;
    const uint32_t oldTop = g.ld32(av + 8);
    const uint32_t oldTopSize = g.ld32(oldTop + 4) & ~3u;
    const uint32_t oldEnd = oldTop + oldTopSize;
    uint32_t sbrkSize = static_cast<uint32_t>(static_cast<uint64_t>(nb) + g.ld64(topPad) + 0x10);
    if (g.ld32(sbrkBase) != 0xFFFFFFFFu)
        sbrkSize = (sbrkSize + 0xFFF) & ~0xFFFu;
    jal(rdram, ctx, runtime, 0x31F6D8u, {reent, sbrkSize});
    const uint64_t brk = reg64(ctx, 2);
    if (brk == ~0ull)
    {
        ret(ctx, 0);
        return;
    }
    if (brk < sext(oldEnd) && oldTop != av)
    {
        ret(ctx, 0x680000u); // someone else's break below our top (v0 is left from the game's delay slot: lui v0, 0x68)
        return;
    }
    const uint32_t mem = g.ld32(sbrked) + sbrkSize;
    g.st32(sbrked, mem);
    if (brk == sext(oldEnd))
        g.st32(g.ld32(av + 8) + 4, (sbrkSize + oldTopSize) | 1);
    else
    {
        if (g.ld32(sbrkBase) == 0xFFFFFFFFu)
            g.st32(sbrkBase, static_cast<uint32_t>(brk));
        else
            g.st32(sbrked, mem + (static_cast<uint32_t>(brk) - oldEnd));
        uint32_t top = static_cast<uint32_t>(brk), correction = 0;
        const uint32_t misalign = (top + 8) & 0xF;
        if (misalign != 0)
        {
            correction = 0x10 - misalign;
            top += correction;
        }
        correction += 0x1000 - ((top + sbrkSize) & 0xFFF);
        jal(rdram, ctx, runtime, 0x31F6D8u, {reent, correction});
        const uint64_t end = reg64(ctx, 2);
        if (end == ~0ull)
        {
            ret(ctx, 0xFFFFFFFFu);
            return;
        }
        const uint32_t topSize = static_cast<uint32_t>(end) - top + correction;
        g.st32(sbrked, g.ld32(sbrked) + correction);
        g.st32(av + 8, top);
        g.st32(top + 4, topSize | 1);
        if (oldTop != av)
        {
            if (oldTopSize < 0x10)
            {
                g.st32(g.ld32(av + 8) + 4, 1);
                ret(ctx, 1);
                return;
            }
            const uint32_t keep = (oldTopSize - 0xC) & ~0xFu;
            g.st32(oldTop + 4, (g.ld32(oldTop + 4) & 1) | keep);
            g.st32(oldTop + keep + 8, 5);
            g.st32(oldTop + keep + 4, 5);
            if (keep >= 0x10)
                jal(rdram, ctx, runtime, 0x31D808u, {reent, oldTop + 8});
        }
    }
    const uint64_t now = sext(g.ld32(sbrked));
    if (g.ld64(maxSbrked) < now)
        g.st64(maxSbrked, now);
    const uint64_t total = sext(g.ld32(sbrked));
    const bool grew = g.ld64(maxTotal) < total;
    if (grew)
        g.st64(maxTotal, total);
    ret(ctx, grew ? 1u : 0u);
}
