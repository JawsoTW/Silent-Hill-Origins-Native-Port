// 0x2ACCB8 GatherBodyPairs (world, bodies, count, out, max, mask): for each body (its id at +0x20) asks 0x2B7EA0 for the ids linked to it
// (world+0x54 ring, ids into world+0x80, seen bits world+0x70, sorted when world+8 bit 0), marks the body seen, and writes a
// 0x14-byte pair (+0 world+0x50[id], +8 world+0x50[other], +4/+0xC 0x8000, +0x10 0) for every linked id not yet seen whose
// kind passes mask (mask 15 takes all; else bit 1 or 2 from world+0x64, times 4 unless world+0x5C has it). The seen bits
// (world+4 words) are cleared first. Stops at max pairs; returns the pair count (0 when mask is 0)
#include "decomp_d.h"

PS2X_DECOMP(0x2ACCB8, GatherBodyPairs, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const Frame frame(ctx, 0xB0);
    const uint32_t world = arg(ctx, 0), bodies = arg(ctx, 1), count = arg(ctx, 2), out = arg(ctx, 3);
    const uint32_t max = arg(ctx, 4), mask = arg(ctx, 5);
    if (mask == 0)
    {
        ret(ctx, 0);
        return;
    }
    if (g.ld32(world + 4) != 0)
    {
        uint32_t word = g.ld32(world + 0x70);
        for (uint32_t i = 0;;)
        {
            g.st32(word, 0);
            ++i;
            if (i >= g.ld32(world + 4))
                break;
            word += 4;
        }
    }
    uint32_t pairs = 0;
    for (uint32_t b = 0; b < count; ++b)
    {
        const uint32_t id = g.ld16(g.ld32(bodies + b * 4) + 0x20);
        const uint32_t linked = jal(rdram, ctx, runtime, 0x2B7EA0u,
            {g.ld32(world + 0x54), id, g.ld32(world + 0x80), g.ld32(world + 0x70), g.ld32(world + 8) & 1});
        const uint32_t idWord = g.ld32(world + 0x70) + (id >> 5) * 4;
        g.st32(idWord, g.ld32(idWord) | (1u << (id & 31)));
        uint32_t pair = out + pairs * 0x14;
        for (uint32_t n = 0; n < linked; ++n)
        {
            const uint32_t other = g.ld16(g.ld32(world + 0x80) + n * 2);
            const uint32_t wordOff = (other >> 5) * 4, bit = 1u << (other & 31);
            if (g.ld32(g.ld32(world + 0x70) + wordOff) & bit)
                continue;
            if (mask != 15)
            {
                const uint32_t kind = (g.ld32(g.ld32(world + 0x64) + wordOff) & bit) != 0 ? 1 : 2;
                const bool resting = (g.ld32(g.ld32(world + 0x5C) + wordOff) & bit) != 0;
                if ((mask & (resting ? kind : kind << 2)) == 0)
                    continue;
            }
            const uint32_t table = g.ld32(world + 0x50);
            g.st16(pair + 4, 0x8000);
            g.st16(pair + 0xC, 0x8000);
            const uint32_t a = g.ld32(table + id * 4);
            g.st32(pair + 0x10, 0);
            g.st32(pair + 0, a);
            g.st32(pair + 8, g.ld32(g.ld32(world + 0x50) + other * 4));
            if (++pairs == max)
            {
                ret(ctx, pairs);
                return;
            }
            pair += 0x14;
        }
    }
    ret(ctx, pairs);
}
