// 0x2C1E10 SplitContact (world, chain, contact): splits a contact between two sub-parts: when a free record is left (world+0x8C, 0xE0 bytes,
// used +0x90 of +0x94) the contact is copied there (keeping the record's +0xB0) and pushed on chain (+4, linked at +0xDC).
// Each point's offsets are rebuilt by 0x2ADF58 against the other side's part (zeroed when it has none), the normal impulse
// (+0x18) is halved and shared, and the second body's joint list (+0x2C when +8 bit 0x40) is moved to the copy. Then the
// contact keeps body A (+0xB4) only and the copy body B (+0xBC); without a copy the part's and island's row counts are
// given back (0x2C1BF0). Returns the copy (0 when none)
#include "decomp_d.h"
#include "upper_fpu.h" // the float helpers of the second decomp thread (0310)
// PS2RECOMP-QUIRK: float results round to nearest, as PS2Recomp's FPU macros do; the real EE FPU rounds toward
// zero (chops), so the last bit of a result can differ (see upper_fpu.h and RECOMP_QUIRKS.md).

PS2X_DECOMP(0x2C1E10, SplitContact, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    using namespace ps2x_decomp_fpu;
    const Guest g{rdram, ctx, runtime};
    const Frame frame(ctx, 0xC0);
    const uint32_t w = arg(ctx, 0), chain = arg(ctx, 1), src = arg(ctx, 2);
    const uint32_t sp = frame.at(0);
    const uint32_t islands = g.ld32(w + 0xE8);
    const uint32_t used = g.ld32(w + 0x90);
    uint32_t copy = 0;
    if (used < g.ld32(w + 0x94))
    {
        g.st32(w + 0x90, used + 1);
        copy = g.ld32(w + 0x8C) + used * 0xE0;
        const uint32_t keep = g.ld32(copy + 0xB0);
        uint64_t words[4] = {};
        for (uint32_t o = 0; o < 0xE0; o += 0x20)
        {
            for (int k = 0; k < 4; ++k)
                words[k] = g.ldu64(src + o + k * 8);
            for (int k = 0; k < 4; ++k)
                g.stu64(copy + o + k * 8, words[k]);
        }
        // the copy loop leaves its last words in a3 / t0-t2, which the first call below still sees
        setReg(ctx, 7, src + 0xE0);
        setReg64(ctx, 8, words[1]);
        setReg64(ctx, 9, words[2]);
        setReg64(ctx, 10, words[3]);
        const uint32_t head = g.ld32(chain + 4);
        g.st32(copy + 0xB0, keep);
        g.st32(copy + 0xDC, head);
        g.st32(chain + 4, copy);
    }
    else
    {
        setReg(ctx, 7, w);
        setReg(ctx, 8, used);
    }
    const uint32_t bodyB = g.ld32(src + 0xBC), bodyA = g.ld32(src + 0xB4);
    g.st32(sp, bodyA);
    const uint32_t partA = g.ld16(src + 0xB8) != 0xFFFF ? g.ld32(g.ld32(bodyA + 0x10) + g.ld16(src + 0xB8) * 0xC + 4) : 0;
    const uint32_t partB = g.ld16(src + 0xC0) != 0xFFFF ? g.ld32(g.ld32(bodyB + 0x10) + g.ld16(src + 0xC0) * 0xC + 4) : 0;
    if (g.ld32(src + 0xAC) != 0)
    {
        g.st32(sp + 4, src + 0x18);
        const auto zero3 = [&](uint32_t p) {
            g.st32(p + 0x20, 0);
            g.st32(p + 0x28, 0);
            g.st32(p + 0x24, 0);
        };
        for (uint32_t i = 0; i < g.ld32(src + 0xAC); ++i)
        {
            const uint32_t off = i * 0x28;
            if (partA != 0)
                jal(rdram, ctx, runtime, 0x2ADF58u, {partB, src + off + 0xC, src + off + 0x20});
            else
                zero3(src + off);
            if (copy == 0)
                continue;
            if (partB != 0)
                jal(rdram, ctx, runtime, 0x2ADF58u, {partA, src + off + 0xC, copy + off + 0x20});
            else
                zero3(copy + off);
            const uint32_t impulse = g.ld32(sp + 4) + off;
            const uint32_t flags = g.ld32(bodyB + 8);
            ctx->f[0] = mul_s(g.ldf(impulse), 0.5f);
            g.stf(impulse, ctx->f[0]);
            g.stf(copy + 0x18 + off, ctx->f[0]);
            for (uint32_t joint = (flags & 0x40) != 0 ? g.ld32(bodyB + 0x2C) : 0; joint != 0; joint = g.ld32(joint + 0x10))
                if (g.ld32(joint + 0xC) == src)
                {
                    g.st32(joint + 0xC, copy);
                    break;
                }
        }
    }
    g.st32(src + 0xBC, 0);
    g.st16(src + 0xC0, 0xFFFF);
    g.st32(src + 0xD4, g.ld32(islands + g.ld16(g.ld32(sp) + 0x20) * 4));
    if (copy != 0)
    {
        g.st32(copy + 0xB4, 0);
        g.st16(copy + 0xB8, 0xFFFF);
        g.st32(copy + 0xD4, g.ld32(islands + g.ld16(bodyB + 0x20) * 4));
        ret(ctx, copy);
        return;
    }
    // no copy: give the rows back to the part and the island
    const uint32_t island = g.ld32(islands + g.ld16(bodyB + 0x20) * 4);
    const uint32_t points = g.ld32(src + 0xAC);
    const uint32_t partRows = g.ld16(partB + 0x28);
    const uint32_t rows = points * 3 + 3, rounded = rows & ~3u, quads = rows >> 2;
    const uint32_t partGroups = g.ld16(partB + 0x2A);
    const uint32_t islandRows = g.ld32(island + 0x38) - quads, islandGroups = g.ld32(island + 0x44) - rounded;
    g.st16(partB + 0x2A, partGroups - rounded);
    g.st32(island + 0x38, islandRows);
    g.st16(partB + 0x28, partRows - quads);
    g.st32(island + 0x44, islandGroups);
    setReg(ctx, 8, partRows - quads); // t0, a1, a2 still hold the new counts
    jal(rdram, ctx, runtime, 0x2C1BF0u, {island, islandRows, islandGroups, island});
    ret(ctx, 0);
}
