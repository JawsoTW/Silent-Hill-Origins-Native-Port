// 0x25D458 AddAtomicToSectors(world, atomic): ties an atomic into every world sector its bounding sphere touches.
// The sphere (0x254CF0(atomic): centre +0, radius +0xC) gives a box min = centre - r (sp+0x100), max = centre + r
// (sp+0x110). The world's BSP (root world+0x1C; plane node: axis byte offset +0 (>= 0), left +8, right +0xC, left
// value +0x10, right value +0x14; sector: +0 < 0) is walked with a stack at sp: left when min[axis] < left value,
// right when right value < max[axis] (both: right pushed). Each sector reached gets a tie from the free list chosen
// by the word 0x6B3FE8 in the engine (0x730FC8, alloc +0x118, tag 0x30507): {sector list links +0 / +4 (sector+0x38),
// atomic +8, atomic list links +0xC / +0x10 (atomic+0x64), sector +0x14}, pushed on both lists.
// 0x1B0-byte frame: the node stack at +0, the box at +0x100 / +0x110, ra at +0x120, s7..s0 at +0x130..+0x1A0.
#include "upper_fpu.h"
// PS2RECOMP-QUIRK: float results round to nearest, as PS2Recomp's FPU macros do; the real EE FPU rounds toward
// zero (chops), so the last bit of a result can differ (see upper_fpu.h and RECOMP_QUIRKS.md).

PS2X_DECOMP(0x25D458, AddAtomicToSectors, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_fpu;
    const Guest g{rdram, ctx, runtime};
    constexpr uint32_t kEngine = 0x730FC8u;
    const uint32_t world = arg(ctx, 0);
    const uint64_t atomic64 = reg64(ctx, 5);
    const uint32_t atomic = static_cast<uint32_t>(atomic64);
    Frame f(ctx, 0x1B0);
    const uint32_t sp = f.at(0);
    uint64_t s[16];
    std::memcpy(s, &ctx->r[16], sizeof s);
    for (int i = 0; i < 8; ++i)
    {
        g.st64(f.at(0x1A0u - 0x10u * i), s[2 * i]);
        g.st64(f.at(0x1A8u - 0x10u * i), s[2 * i + 1]);
    }
    const uint64_t ra = reg64(ctx, 31);
    g.st64(f.at(0x120u), ra);
    setReg64(ctx, 18, atomic64);
    setReg(ctx, 19, 0);
    setReg(ctx, 23, atomic + 0x64u);
    setReg64(ctx, 4, atomic64);
    call(rdram, ctx, runtime, 0x254CF0u);
    const uint32_t sphere = reg(ctx, 2);
    const uint32_t boxMin = sp + 0x100u, boxMax = sp + 0x110u;
    // the centre, copied twice with unaligned loads (bytes)
    uint64_t xy = 0;
    for (uint32_t b = 0; b < 8; ++b)
        xy |= static_cast<uint64_t>(g.ld8(sphere + b)) << (8u * b);
    const uint32_t z = g.ld32(sphere + 8u);
    g.st64(boxMin, xy);
    g.st32(boxMin + 8u, z);
    g.st64(boxMax, xy);
    g.st32(boxMax + 8u, z);
    setReg64(ctx, 7, xy);
    setReg(ctx, 4, z);
    float fr[6];
    for (int k = 0; k < 3; ++k)
    {
        fr[k] = sub_s(g.ldf(boxMin + 4u * k), g.ldf(sphere + 0xCu));
        fr[3 + k] = add_s(g.ldf(boxMax + 4u * k), g.ldf(sphere + 0xCu));
    }
    // (the original stores each one as it goes; the radius is re-read every time)
    for (int k = 0; k < 3; ++k)
    {
        g.stf(boxMin + 4u * k, fr[k]);
        g.stf(boxMax + 4u * k, fr[3 + k]);
    }
    ctx->f[0] = g.ldf(sphere + 0xCu);
    for (int k = 1; k < 6; ++k)
        ctx->f[k] = fr[k];
    ctx->f[0] = g.ldf(sphere + 0xCu);
    setReg(ctx, 3, kEngine);
    setReg(ctx, 21, kEngine);
    setReg(ctx, 20, boxMax);
    setReg(ctx, 22, boxMin);
    uint32_t node = g.ld32(world + 0x1Cu);
    uint32_t top = sp;   // s1: the stack pointer (the slot last pushed)
    int32_t depth = 0;   // s3: entries on it, -1 when done
    do
    {
        const int32_t axis = static_cast<int32_t>(g.ld32(node));
        setReg(ctx, 5, 0x30507u);
        setReg(ctx, 4, node);
        setReg(ctx, 3, boxMin + static_cast<uint32_t>(axis));
        setReg(ctx, 2, static_cast<uint32_t>(axis));
        if (axis < 0)
        {
            // a sector: tie it
            --depth;
            const uint32_t freeList = g.ld32(g.ld32(0x6B3FE8u) + kEngine);
            setReg(ctx, 3, g.ld32(0x6B3FE8u) + kEngine);
            call(rdram, ctx, runtime, g.ld32(kEngine + 0x118u), {freeList, 0x30507u});
            const uint32_t tie = reg(ctx, 2);
            g.st32(tie + 0x14u, node);
            g.st32(tie + 8u, atomic);
            const uint32_t sectorHead = g.ld32(node + 0x38u);
            g.st32(tie + 4u, node + 0x38u);
            g.st32(tie, sectorHead);
            g.st32(g.ld32(node + 0x38u) + 4u, tie);
            g.st32(node + 0x38u, tie);
            const uint32_t atomicHead = g.ld32(atomic + 0x64u);
            g.st32(tie + 0x10u, atomic + 0x64u);
            g.st32(tie + 0xCu, atomicHead);
            const uint32_t head2 = g.ld32(atomic + 0x64u);
            g.st32(head2 + 4u, tie + 0xCu);
            g.st32(atomic + 0x64u, tie + 0xCu);
            setReg(ctx, 2, head2);
            setReg(ctx, 3, atomicHead);
            setReg(ctx, 4, sectorHead);
            setReg(ctx, 5, tie + 0xCu);
            node = g.ld32(top);
        }
        else
        {
            const float lo = g.ldf(boxMin + static_cast<uint32_t>(axis));
            const float leftValue = g.ldf(node + 0x10u);
            ctx->f[1] = lo;
            ctx->f[0] = leftValue;
            setReg(ctx, 2, boxMax + static_cast<uint32_t>(axis));
            if (lt_s(lo, leftValue))
            {
                const float rightValue = g.ldf(node + 0x14u);
                const float hi = g.ldf(boxMax + g.ld32(node));
                ctx->f[1] = rightValue;
                ctx->f[0] = hi;
                setReg(ctx, 2, boxMax + g.ld32(node));
                const uint32_t right = g.ld32(node + 0xCu);
                const uint32_t left = g.ld32(node + 8u);
                if (lt_s(rightValue, hi))
                {
                    setReg(ctx, 2, right);
                    top += 4u;
                    ++depth;
                    g.st32(top, right);
                    node = left;
                    setReg(ctx, 17, top);
                    setReg(ctx, 19, static_cast<uint32_t>(depth));
                    setReg(ctx, 16, node);
                    continue; // (the depth test below still runs: depth >= 0 here)
                }
                node = left;
            }
            else
            {
                const float hi = g.ldf(boxMax + static_cast<uint32_t>(axis));
                const float rightValue = g.ldf(node + 0x14u);
                ctx->f[1] = hi;
                ctx->f[0] = rightValue;
                if (lt_s(rightValue, hi))
                    node = g.ld32(node + 0xCu);
                else
                {
                    node = g.ld32(top);
                    --depth;
                    top -= 4u;
                }
            }
            setReg(ctx, 17, top);
            setReg(ctx, 19, static_cast<uint32_t>(depth));
            setReg(ctx, 16, node);
            continue;
        }
        top -= 4u;
        setReg(ctx, 17, top);
        setReg(ctx, 19, static_cast<uint32_t>(depth));
        setReg(ctx, 16, node);
    } while (depth >= 0);
    std::memcpy(&ctx->r[16], s, sizeof s);
    setReg64(ctx, 31, ra);
    retVoid(ctx);
}
